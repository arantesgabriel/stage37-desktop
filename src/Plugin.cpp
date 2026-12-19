#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_audio_plugin_client/Standalone/juce_StandaloneFilterWindow.h>
#include "Engine.h"
using namespace juce;

enum { Preset,Power,Volume,Octave,Tone,Rev,Effect,Release,Fast,Stride,Master=36,Channel,Count };
static const char* names[]={"Timbre","Ativo","Volume","Oitava","Cutoff","Reverb","Efeito","Release","Leslie"};
static const char* ids[]={"sound","on","level","oct","tone","rev","fx","release","fast"};
static const char* effects[]={"Sem efeito","Chorus","Tremolo","Leslie","Estéreo","Ambiência","Shimmer"};
static File home(){return File::getSpecialLocation(File::userApplicationDataDirectory).getChildFile("Stage37 Desktop");}
static bool learnable(int i){return i==Master||(i<Master&&i%Stride!=Preset);}
static bool toggleTarget(int i){return i<Master&&(i%Stride==Power||i%Stride==Fast);}
static String binding(int v){return v<0?"Livre":v>=128?"Nota "+String(v-128):"CC "+String(v);}

class Stage final: public AudioProcessor {
public:
 Engine engine,second;
 struct Pickup{int key=-1,previous=-1,written=-999;bool linked=false;};
 Pickup pickup[Count]{};
 std::atomic<int> waiting{-1};
 std::atomic<bool> rearm{false};
 bool cd=false;
 AudioParameterInt* controls[Count]{};
 std::atomic<int> mapping[Count]{}, learn{-1},activity{0},frames{0},rate{0};
 std::atomic<float> peak[2]{};
 std::atomic<bool> stop{false};
 float gain=1;
 int channel=0;
 Stage():AudioProcessor(BusesProperties().withOutput("Stereo",AudioChannelSet::stereo(),true)){
  if(wrapperType==wrapperType_Standalone)
   LocalisedStrings::setCurrentMappings(new LocalisedStrings(String::fromUTF8(R"pt(language: Português
countries: BR
"none" = "nenhum"
"Audio/MIDI Settings" = "Áudio e MIDI"
"Audio/MIDI Settings..." = "Áudio e MIDI..."
"Active output channels:" = "Canais de saída:"
"Active MIDI inputs:" = "Entradas MIDI:"
"No MIDI inputs available" = "Sem entradas MIDI"
"Control Panel" = "Painel do driver"
"Reset Device" = "Reabrir"
"Sample rate:" = "Taxa:"
"Audio buffer size:" = "Buffer:"
"Audio device type:" = "Driver:"
"Device:" = "Dispositivo:"
"Output:" = "Saída:"
"Input:" = "Entrada:"
"Save current state..." = "Salvar estado..."
"Load a saved state..." = "Abrir estado..."
"Reset to default state" = "Restaurar padrões"
"Save current state" = "Salvar estado"
"Load a saved state" = "Abrir estado"
"Error when trying to open audio device!" = "Erro ao abrir o dispositivo de áudio"
)pt"),false));
  for(int i=0;i<Count;i++){
   int j=i%Stride;
   String part=String::charToString("ABCD"[std::min(i/Stride,3)]);
   int defaults[]={i<Stride?0:22,i<Stride?1:0,i<Stride?85:60,0,50,30,i<Stride?50:45,25,0};
   int high[]={167,1,100,2,100,100,100,100,1};
   if(i>=18&&i<Master){defaults[0]=i<27?24:2;defaults[2]=45;defaults[6]=i<27?45:35;}
   String key=i==Channel?"channel":i==Master?"master":part+"."+ids[j];
   String title=i==Channel?"Canal MIDI":i==Master?"Master":part+" "+names[j];
   auto attrs=AudioParameterIntAttributes();
   if(i<Master&&j==Preset)attrs=attrs.withStringFromValueFunction([](int v,int){return String::fromUTF8(sounds[jlimit(0,167,v)].name);});
   addParameter(controls[i]=new AudioParameterInt(ParameterID{key,1},title,i<Master&&j==Octave?-2:0,
    i==Channel?16:i==Master?100:high[j],i==Channel?0:i==Master?100:defaults[j],attrs));
   mapping[i]=-1;
  }
 }
 int val(int i)const{return controls[i]->get();}
 void change(int i,int v){
  auto p=controls[i];p->beginChangeGesture();*p=v;p->endChangeGesture();
 }
 void select(int layer,int n){
  int k=layer*Stride;auto s=sounds[n];
  change(k+Tone,s.tone);change(k+Rev,s.rev);change(k+Effect,s.amount);change(k+Release,25);change(k+Fast,0);change(k,n);
 }
 Layer layer(int k)const{return {val(k),val(k+1),val(k+2),val(k+3),val(k+4),val(k+5),val(k+6),val(k+7),val(k+8)};}
 const String getName()const override{return "Stage37 Desktop";}
 bool acceptsMidi()const override{return true;}
 bool producesMidi()const override{return false;}
 bool isMidiEffect()const override{return false;}
 bool hasEditor()const override{return true;}
 AudioProcessorEditor* createEditor()override;
 double getTailLengthSeconds()const override{return 10;}
 int getNumPrograms()override{return 1;}
 int getCurrentProgram()override{return 0;}
 void setCurrentProgram(int)override{}
 const String getProgramName(int)override{return "Stage37";}
 void changeProgramName(int,const String&)override{}
 bool isBusesLayoutSupported(const BusesLayout& b)const override{return b.getMainOutputChannelSet()==AudioChannelSet::stereo()&&b.getMainInputChannelSet().isDisabled();}
 void prepareToPlay(double sr,int n)override{
  rate=int(sr);frames=n;gain=val(Master)/100.f;second.prepare(sr>0?sr:44100);setLatencySamples(engine.prepare(sr>0?sr:44100));
 }
 void releaseResources()override{engine.panic();second.panic();}
 void reset()override{stop=true;}
 void sync(){engine.set(layer(0),layer(Stride));second.set(layer(18),layer(27));cd=val(19)||val(28)||second.fade>0;}
 void event(const uint8* data,int size){
  if(size<3||data[0]>=240)return;
  int s=data[0]&240,a=data[1]&127,b=data[2]&127;
  if(channel&&channel!=(data[0]&15)+1)return;
  ++activity;
  if(s==176&&a==120){engine.panic();second.panic();sync();return;}
  bool note=s==144&&b!=0;
  if(note||(s==176&&a!=1&&a!=64&&a<120)){
   int key=note?128+a:a;
   int target=learn.load();
   if(target>=0&&note==(target>=Count)&&learn.compare_exchange_strong(target,-1)){
    target%=Count;
    for(auto& m:mapping)if(m==key)m=-1;
    mapping[target]=key;pickup[target]={};waiting=-1;
    if(note)return;
   }
   for(int i=0;i<Count;i++)if(mapping[i]==key){
    auto& t=pickup[i];int current=val(i);
    if(t.key!=key||(t.linked&&current!=t.written))t={};
    t.key=key;
    auto* param=static_cast<AudioProcessorParameter*>(controls[i]);
    int goal=roundToInt(param->getValue()*127);
    if(!toggleTarget(i)&&!t.linked){
     bool crossed=t.previous>=0&&(t.previous-goal)*(b-goal)<=0;
     t.previous=b;
     if(!crossed&&std::abs(b-goal)>1){waiting=i;return;}
     t.linked=true;b=goal;
    }
    waiting=-1;
    param->setValue(note?float(!current):b/127.f);t.written=val(i);sync();return;
   }
  }
  engine.midi(s,a,b);second.midi(s,a,b);
 }
 void processBlock(AudioBuffer<float>& out,MidiBuffer& events)override{
  ScopedNoDenormals no;
  if(rearm.exchange(false)||channel!=val(Channel)){for(auto& t:pickup)t={};waiting=-1;}
  if(stop.exchange(false)||channel!=val(Channel)){channel=val(Channel);engine.panic();second.panic();}
  sync();
  auto it=events.begin();
  float pk[2]{};
  for(int i=0;i<out.getNumSamples();i++){
   while(it!=events.end()&&(*it).samplePosition<=i){auto e=*it;event(e.data,e.numBytes);++it;}
   float v[2];engine.sample(v[0],v[1]);if(cd){float l,r;second.sample(l,r);v[0]+=l;v[1]+=r;}gain+=.005f*(val(Master)*.01f-gain);
   for(int c=0;c<2;c++){
    float x=v[c]*gain;if(cd&&std::abs(x)>.86f){float d=std::abs(x)-.86f;x=std::copysign(.86f+.12f*d/(.12f+d),x);}pk[c]=std::max(pk[c],std::abs(x));
    if(c<out.getNumChannels())out.setSample(c,i,std::clamp(x,-1.f,1.f));
   }
  }
  for(;it!=events.end();++it){auto e=*it;event(e.data,e.numBytes);}
  for(int c=0;c<2;c++)if(pk[c]>peak[c])peak[c]=pk[c];
  events.clear();
 }
 void getStateInformation(MemoryBlock& dest)override{
  XmlElement x("Stage37");x.setAttribute("version",2);
  for(int i=0;i<Count;i++){
   auto id=controls[i]->paramID;
   x.setAttribute(id,val(i));x.setAttribute(id+"_cc",mapping[i].load());
  }
  copyXmlToBinary(x,dest);
 }
 bool restore(const void* data,int bytes,bool performance){
  auto x=getXmlFromBinary(data,bytes);
  if(!x||!x->hasTagName("Stage37")||(x->getIntAttribute("version")!=1&&x->getIntAttribute("version")!=2))return false;
  int v[Count],cc[Count];bool used[256]{};
  for(int i=0;i<Count;i++){
   auto id=controls[i]->paramID;
   if(x->getIntAttribute("version")==1&&i>=18&&i<Master){
    v[i]=roundToInt(controls[i]->convertFrom0to1(static_cast<AudioProcessorParameter*>(controls[i])->getDefaultValue()));cc[i]=-1;continue;
   }
   if(!x->getStringAttribute(id).containsOnly("-0123456789"))return false;
   v[i]=x->getIntAttribute(id,-999);cc[i]=x->getIntAttribute(id+"_cc",-1);
   if(!controls[i]->getRange().contains(v[i])&&v[i]!=controls[i]->getRange().getEnd())return false;
   if(cc[i]!=-1){
    if(cc[i]<0||cc[i]>=256||(cc[i]>=120&&(cc[i]<128||!toggleTarget(i)))||cc[i]==1||cc[i]==64||!learnable(i)||used[cc[i]])return false;
    used[cc[i]]=true;
   }
  }
  for(int i=0;i<Count;i++){
   mapping[i]=cc[i];
   if(performance){change(i,v[i]);}
   else *controls[i]=v[i];
  }
  learn=-1;rearm=true;stop=true;return true;
 }
 void setStateInformation(const void* d,int n)override{restore(d,n,false);}
};
#include "Editor.h"
AudioProcessorEditor* Stage::createEditor(){return new Editor(*this);}
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Stage;}
