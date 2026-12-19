#include "../src/Plugin.cpp"
#include <chrono>
#include <iostream>
#include <fstream>
#define CHECK(e) do { if(!(e)){std::cerr<<"failed line "<<__LINE__<<" "<<#e<<std::endl;return 1;} }while(0)
#include "device.h"
#define NOMINMAX
#include <windows.h>
int main(int argc,char**){
 ScopedJuceInitialiser_GUI init;
 if(argc>1)return deviceTest();
 auto processor=std::make_unique<Stage>();
 auto& s=*processor;
 AudioBuffer<float> buf(2,512);
 MidiBuffer midi;midi.ensureSize(32768);
 auto block=[&](int n){
  buf.setSize(2,n,false,false,true);s.processBlock(buf,midi);
  float peak=0;
  for(int c=0;c<2;c++)for(int j=0;j<n;j++){
   float x=buf.getSample(c,j);if(!std::isfinite(x))throw std::runtime_error("nonfinite");
   peak=std::max(peak,std::abs(x));
  }
  return peak;
 };
 auto on=[&](int note,int vel,int pos=0){midi.addEvent(MidiMessage::noteOn(1,note,(uint8)vel),pos);};
 auto cc=[&](int id,int value,int pos=0){midi.addEvent(MidiMessage::controllerEvent(1,id,value),pos);};
 auto off=[&](int note,int pos=0){midi.addEvent(MidiMessage::noteOff(1,note),pos);};
 {
  s.prepareToPlay(48000,256);
  std::unique_ptr<AudioProcessorEditor> ui(s.createEditor());
  ui->addToDesktop(ComponentPeer::windowIsTemporary);
  ui->setVisible(true);
  auto* peer=ui->getPeer();
  auto click=[&](int x,int y){
   for(int m:{0,int(ModifierKeys::rightButtonModifier),0})
    peer->handleMouseEvent(Desktop::getInstance().getMainMouseSource().getType(),{float(x),float(y)},ModifierKeys(m),0,0,Time::currentTimeMillis());
   return PopupMenu::dismissAllActiveMenus();
  };
  auto pump=[](){MSG m;while(PeekMessage(&m,nullptr,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessage(&m);}};
  auto left=[&](int x,int y,int dy=0){
   auto send=[&](int off,int mods){peer->handleMouseEvent(Desktop::getInstance().getMainMouseSource().getType(),{float(x),float(y+off)},ModifierKeys(mods),0,0,Time::currentTimeMillis());};
   send(0,0);send(0,ModifierKeys::leftButtonModifier);
   if(dy){pump();send(dy,ModifierKeys::leftButtonModifier);pump();}
   send(dy,0);pump();
  };
  ui->toFront(true);pump();Thread::sleep(150);pump();
  CHECK(click(395,267));pump();CHECK(click(642,111));pump();CHECK(s.val(Tone)==50&&s.val(Power)==1);
  std::cout<<"Right click knob and power OK"<<std::endl;
  MemoryBlock original;s.getStateInformation(original);
  for(int width:{1120,900}){
   int height=width==1120?720:600;
   ui->setSize(width,height);pump();Thread::sleep(60);pump();
   int lib=jlimit(202,260,int(width*.212)),pw=(width-lib-65)/2,ph=(height-159)/2;
   for(int i=0;i<4;i++){
    int k=i*Stride,x=33+lib+(i%2)*(pw+14),y=85+(i/2)*(ph+14);
    left(x+40,y+25);
    for(auto* c:ui->getChildren())if(auto* list=dynamic_cast<ListBox*>(c))list->scrollToEnsureRowIsOnscreen(0);
    left(64,214+44*i+22);
    CHECK(s.val(k)==i);
    left(x+pw-37,y+76);CHECK(s.val(k)==i+1);
    left(x+pw-65,y+76);CHECK(s.val(k)==i);
    int prev=s.val(k+Power);left(x+pw-35,y+25);CHECK(s.val(k+Power)!=prev);
    left(x+186,y+26);CHECK(s.val(k+Octave)==1);
    left(x+141,y+26);CHECK(s.val(k+Octave)==0);
    int cy=y+53+(ph<245?55:66)+37;
    int old=s.val(k+Volume);
    left(x+46,cy+10,21);CHECK(s.val(k+Volume)!=old);
    for(int j:{1,2,3,4}){
     if(j==4&&i>1)continue;
     int idx=k+Tone+j-1;old=s.val(idx);
     left(x+46+j*(pw-92)/4,cy+27,-23);if(s.val(idx)==old)std::cerr<<"width "<<width<<" layer "<<i<<" knob "<<j<<std::endl;CHECK(s.val(idx)!=old);
    }
   }
   s.stop=false;left(width-49,34);CHECK(s.stop.exchange(false));
   left(int(width*.724)+40,35);CHECK(PopupMenu::dismissAllActiveMenus());pump();
   auto name="StageTest-"+Uuid().toString();
   auto saved=home().getChildFile("Performances").getChildFile(name+".stage37");
   CHECK(!saved.exists());
   for(auto* c:ui->getChildren())if(auto* combo=dynamic_cast<ComboBox*>(c);combo&&combo->isTextEditable())combo->setText(name,dontSendNotification);
   s.mapping[Volume]=71;left(int(width*.397)-40,35);
   MemoryBlock data;CHECK(saved.loadFileAsData(data));CHECK(saved.deleteFile());
   s.mapping[Volume]=-1;CHECK(s.restore(data.getData(),int(data.getSize()),true)&&s.mapping[Volume]==71);
   CHECK(s.restore(original.getData(),int(original.getSize()),false));Thread::sleep(60);pump();
   std::cout<<"UI "<<width<<" all layers, library, arrows, power, octave, volume, knob drags, MIDI Learn menu, save + restore CC, Panic OK"<<std::endl;
  }
  ui->setVisible(false);ui->removeFromDesktop();
  for(int scale:{100,125,150}){
   ui->setSize(900,600);
   auto image=ui->createComponentSnapshot(ui->getLocalBounds(),true,scale/100.f);
   auto f=File::getCurrentWorkingDirectory().getChildFile("docs/scale-"+String(scale)+".png");
   FileOutputStream stream(f);stream.setPosition(0);stream.truncate();
   CHECK(PNGImageFormat().writeImageToStream(image,stream));
  }
 }
 if(getenv("STAGE_UI_ONLY"))return 0;
 std::ofstream results("docs/notes.csv");
 results<<"id,part,note,velocity,peak\n";
 s.prepareToPlay(44100,512);
 int failures=0;
 for(int i=0;i<168;i++)for(int part:{0,1}){
  s.change(Power,1-part);s.change(Stride+Power,part);s.select(part,i);
  for(int note:{36,60,84})for(int vel:{32,64,96,127}){
   s.stop=true;on(note,vel);
   float peak=0;
   for(int j=0;j<65;j++)peak=std::max(peak,block(512));
   off(note);block(512);
   results<<i<<","<<part<<","<<note<<","<<vel<<","<<peak<<"\n";
   if(peak<=1e-8)failures++;
  }
 }
 results.close();std::cout<<"4032 cases, silent "<<failures<<std::endl;
 s.change(Power,1);s.change(Stride+Power,1);
 for(int n:{0,2,6,22,25,31,165}){
  s.select(0,n);s.select(1,n);s.stop=true;on(60,100);on(67,96);
  float peak=0;for(int i=0;i<64;i++)peak=std::max(peak,block(512));
  CHECK(peak>1e-8);std::cout<<"double "<<n<<" peak "<<peak<<std::endl;
 }
 s.select(0,0);s.select(1,22);
 for(int rate:{44100,48000,88200,96000})for(int size:{7,31,127,128,256,511,512}){
  s.prepareToPlay(rate,size);block(0);on(60,96,size-1);
  block(size);for(int j=0;j<size-1;j++)CHECK(buf.getSample(0,j)==0);
  float peak=0;
  for(int i=0;i<8192;i+=size)peak=std::max(peak,block(size));
  CHECK(peak>1e-5);cc(64,127);off(60);on(60,64,1);off(60,2);cc(123,0,3);block(size);
  cc(64,0);cc(120,0,1);block(size);CHECK(block(size)==0);
  s.releaseResources();
 }
 std::cout<<"28 rate/buffer pairs and panic OK"<<std::endl;
 s.prepareToPlay(48000,256);
 s.learn=Volume;cc(19,10);block(256);CHECK(s.val(Volume)==85);cc(19,108);block(256);cc(19,64);block(256);CHECK(s.val(Volume)==50);
 s.learn=Master;cc(19,127);block(256);CHECK(s.mapping[Volume]==-1&&s.mapping[Master]==19);
 MemoryBlock state;s.getStateInformation(state);s.select(0,42);s.mapping[Master]=-1;
 CHECK(!s.restore(state.getData(),4,false)&&s.val(Preset)==42);
 CHECK(s.restore(state.getData(),int(state.getSize()),false)&&s.val(Preset)==0&&s.mapping[Master]==19);
 cc(19,64);block(256);CHECK(s.val(Master)==100);cc(19,127);block(256);cc(19,64);block(256);CHECK(s.val(Master)==50);s.change(Master,100);
 MemoryBlock perf;s.getStateInformation(perf);s.select(0,4);s.select(1,25);s.change(Master,4);s.mapping[Master]=20;
 CHECK(s.restore(perf.getData(),int(perf.getSize()),true)&&s.val(Preset)==0&&s.val(Stride)==22&&s.val(Master)==100&&s.mapping[Master]==19);
 s.learn=Count+19;on(21,100);block(256);CHECK(s.mapping[19]==149&&!s.val(19));
 off(21);on(21,100,1);block(256);CHECK(s.val(19));
 s.change(28,1);s.select(2,24);s.select(3,2);
 s.learn=27+Tone;cc(70,10);block(256);CHECK(s.val(27+Tone)==50);
 MemoryBlock four;s.getStateInformation(four);s.mapping[19]=-1;s.mapping[27+Tone]=-1;s.select(3,4);
 CHECK(s.restore(four.getData(),int(four.getSize()),true)&&s.val(27)==2&&s.mapping[19]==149&&s.mapping[27+Tone]==70);
 cc(70,99);block(256);CHECK(s.val(27+Tone)==50);cc(70,64);block(256);cc(70,127);block(256);CHECK(s.val(27+Tone)==100);
 auto old=AudioProcessor::getXmlFromBinary(state.getData(),int(state.getSize()));old->setAttribute("version",1);
 MemoryBlock legacy;AudioProcessor::copyXmlToBinary(*old,legacy);
 CHECK(s.restore(legacy.getData(),int(legacy.getSize()),true)&&!s.val(19)&&!s.val(28)&&s.mapping[Master]==19);
 s.change(19,1);s.change(28,1);
 std::cout<<"v1 migration, 4 layers, note learn, CC preset and pickup OK"<<std::endl;
 s.change(Channel,2);on(60,96);CHECK(block(256)==0);s.change(Channel,0);
 for(int i=0;i<500;i++){on(i%88+20,99,i/2);off(i%88+20,i/2);}
 block(256);s.stop=true;CHECK(block(256)==0);
 std::cout<<"MIDI learn, channel, dense, state OK"<<std::endl;
 using Clock=std::chrono::steady_clock;
 for(auto& a:s.peak)a=0;
 double sum=0,maxTime=0;int over=0;float peak=0;auto start=Clock::now();
 const int presets[]={0,2,6,22,25,31,165};
 for(int j=0;j<112500;j++){
  if(j%3750==0)s.select(0,presets[j/3750%7]);
  if(j%90==0){cc(64,127);for(int k=0;k<7;k++)on(42+j/90%12+k*4,92+k*4,k);}
  if(j%90==55)cc(123,0);
  if(j%90==72)cc(64,0);
  if(j%30==0){cc(1,j%128);midi.addEvent(MidiMessage::pitchWheel(1,7000+j%2500),17);s.change(Rev,20+j%73);s.change(Tone,30+j%60);}
  auto t=Clock::now();
  buf.setSize(2,256,false,false,true);s.processBlock(buf,midi);
  double us=std::chrono::duration<double,std::micro>(Clock::now()-t).count();
  sum+=us;maxTime=std::max(maxTime,us);over+=us>256e6/48000;
  for(auto& a:s.peak)peak=std::max(peak,a.exchange(0));
  for(int c=0;c<2;c++)for(int i=0;i<256;i++)CHECK(std::isfinite(buf.getSample(c,i)));
 }
 std::cout<<"600s @48000/256 peak before safety clamp "<<peak<<", mean us "<<sum/112500<<", worst us "<<maxTime<<", over budget "<<over<<", processing seconds "<<sum/1e6<<", wall seconds "<<std::chrono::duration<double>(Clock::now()-start).count()<<std::endl;
 CHECK(peak<1);CHECK(!failures);
}
