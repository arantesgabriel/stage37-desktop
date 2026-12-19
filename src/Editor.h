#pragma once
#include "Design.h"


template<class Control> struct MidiControl:Control{
 bool popup=false;
 void mouseDown(const MouseEvent& e)override{
  popup=e.mods.isPopupMenu();
  if(!popup)Control::mouseDown(e);
 }
 void mouseDrag(const MouseEvent& e)override{if(!popup)Control::mouseDrag(e);}
 void mouseUp(const MouseEvent& e)override{if(!popup)Control::mouseUp(e);popup=false;}
};
struct StageSlider:MidiControl<Slider>{
 void mouseUp(const MouseEvent& e)override{
  bool edit=!popup&&getSliderStyle()==RotaryHorizontalVerticalDrag&&e.mouseWasClicked()&&e.getNumberOfClicks()==1&&getLocalBounds().withSizeKeepingCentre(32,17).contains(e.getPosition());
  MidiControl<Slider>::mouseUp(e);if(edit)showTextBox();
 }
 void resized()override{
  Slider::resized();
  if(getSliderStyle()==RotaryHorizontalVerticalDrag)
   for(auto* child:getChildren())if(auto* l=dynamic_cast<Label*>(child))l->setInterceptsMouseClicks(false,true);
  if(getSliderStyle()==IncDecButtons)for(auto* child:getChildren()){
   if(auto* b=dynamic_cast<Button*>(child))b->setBounds(b->getButtonText()=="+"?44:0,0,24,26);
   if(auto* l=dynamic_cast<Label*>(child))l->setBounds(24,0,20,26);
  }
 }
};
class Editor final:public AudioProcessorEditor,private Timer,private ListBoxModel{
 Stage& p;
 Look look;
 TooltipWindow tips{this,550};
 MidiControl<TextButton> focus[4],power[4],star[4],back[4],next[4],leslie[4],fav,save,config,panic,learn;
 ComboBox cat,performance;
 TextEditor search;
 ListBox list;
 StageSlider sliders[Count];
 StringArray categories,favourites;
 std::vector<int> results;
 int active=0,midi=0,tick=0;
 float meter[2]{};
 String output;
 int deviceTick=0;
 String message;
 Rectangle<int> panels[4],library;
 bool standalone;
 File saves=home().getChildFile("Performances"),stars=home().getChildFile("favoritos.txt");
 void button(TextButton& b,String txt,Colour c,std::function<void()> fn){
  addAndMakeVisible(b);b.setButtonText(txt);b.setTitle(txt);b.setTooltip(txt);b.onClick=fn;
  for(int id:{TextButton::textColourOnId,TextButton::textColourOffId})b.setColour(id,c);
 }
 void status(String s){message=s;tick=100;}
 void setupSlider(int i,Slider::SliderStyle style,Colour c){
  auto& s=sliders[i];addAndMakeVisible(s);
  auto range=p.controls[i]->getRange();
  s.setRange(range.getStart(),range.getEnd(),1);
  s.setSliderStyle(style);
  s.setPopupMenuEnabled(false);s.setTitle(p.controls[i]->getName(50));
  if(style==Slider::IncDecButtons)s.setTextBoxStyle(Slider::TextBoxRight,false,28,25);
  s.setRotaryParameters(3.87f,8.70f,true);
  if(style!=Slider::IncDecButtons)s.setTextBoxStyle(style==Slider::LinearHorizontal?Slider::TextBoxRight:Slider::TextBoxBelow,false,52,25);
  if(i%Stride!=Octave)s.setTextValueSuffix("%");
  s.setColour(Slider::rotarySliderFillColourId,c);
  s.setDoubleClickReturnValue(true,p.controls[i]->convertFrom0to1(static_cast<AudioProcessorParameter*>(p.controls[i])->getDefaultValue()));
  s.setTooltip(p.controls[i]->getName(40)+String::fromUTF8(" • Duplo clique para restaurar"));
  s.onDragStart=[this,i]{p.controls[i]->beginChangeGesture();};
  s.onDragEnd=[this,i]{*p.controls[i]=roundToInt(sliders[i].getValue());p.controls[i]->endChangeGesture();};
  s.onValueChange=[this,i]{*p.controls[i]=roundToInt(sliders[i].getValue());};
 }
 void refresh(){
  results.clear();
  auto q=search.getText().trim();
  for(int i=0;i<168;i++){
   auto& s=sounds[i];
   if(cat.getSelectedId()>1&&cat.getText()!=String::fromUTF8(s.cat))continue;
   if(fav.getToggleState()&&!favourites.contains(String(i)))continue;
   if((String::fromUTF8(s.name)+" "+String::fromUTF8(s.cat)).containsIgnoreCase(q))results.push_back(i);
  }
  list.updateContent();list.deselectAllRows();
  auto it=std::find(results.begin(),results.end(),p.val(active*Stride));
  if(it!=results.end())list.scrollToEnsureRowIsOnscreen(int(it-results.begin()));
  repaint();
 }
 void choose(int a,int delta){
  active=a;
  if(results.empty()){status("Filtro sem resultados");return;}
  auto n=int(results.size());auto it=std::find(results.begin(),results.end(),p.val(a*Stride));
  int i=it==results.end()?(delta>0?0:n-1):(int(it-results.begin())+n+delta)%n;
  p.select(a,results[i]);refresh();timerCallback();
 }
 int getNumRows()override{return int(results.size());}
 void paintListBoxItem(int row,Graphics& g,int w,int h,bool selected)override{
  if(!isPositiveAndBelow(row,getNumRows()))return;
  int i=results[row];auto& s=sounds[i];bool current=p.val(active*Stride)==i;
  if(current||selected)box(g,{1,1,w-2,h-2},current?Colour(0xff371526):face,current?Colour(0xffc21a01):line);
  else{g.setColour(face);g.drawHorizontalLine(h-1,9,w-9);}
  label(g,display(i),{11,3,w-37,22},14,ink,current);
  if(current){g.setColour(fire);g.fillRect(1,5,3,h-10);}
  label(g,String::fromUTF8(s.cat)+"  /  "+String(i+1).paddedLeft('0',3),{11,23,w-18,18},11,muted);
  if(favourites.contains(String(i)))label(g,CharPointer_UTF8("★"),{w-25,0,22,h},17,gold);
 }
 void listBoxItemClicked(int row,const MouseEvent&)override{if(isPositiveAndBelow(row,getNumRows())){p.select(active,results[row]);timerCallback();list.repaint();}}
 void returnKeyPressed(int row)override{if(isPositiveAndBelow(row,getNumRows())){p.select(active,results[row]);timerCallback();}}
 void loadNames(String title){
  performance.clear(dontSendNotification);
  auto files=saves.findChildFiles(File::findFiles,false,"*.stage37");files.sort();
  for(auto& file:files)performance.addItem(file.getFileNameWithoutExtension(),performance.getNumItems()+1);
  performance.setText(title,dontSendNotification);
 }
 void storePerformance(){
  auto name=File::createLegalFileName(performance.getText().trim()).substring(0,70);
  if(name.isEmpty()){status("Digite um nome para salvar");return;}
  MemoryBlock b;p.getStateInformation(b);
  auto file=saves.getChildFile(name+".stage37");
  if(file.existsAsFile()&&!file.copyFileTo(file.withFileExtension(".bak"))){status("Erro ao criar backup");return;}
  if(!file.replaceWithData(b.getData(),b.getSize())){status("Erro ao salvar");return;}
  loadNames(name);status("Performance salva");
 }
 void options(bool mapping){
  PopupMenu m;PopupMenu channels;
  if(mapping){
   m.addSectionHeader(String::fromUTF8("Mova um controle após selecionar"));
   for(int i=0;i<Count;i++)if(learnable(i)){
    int cc=p.mapping[i];
    m.addItem(1+i,p.controls[i]->getName(40)+"   "+binding(cc));
    if(cc>=0)m.addItem(101+i,"Remover "+binding(cc));
   }
   m.addItem(200,"Cancelar Learn");
  }else{
   for(int i=0;i<=16;i++)channels.addItem(300+i,i?String(i):"Omni",true,i==p.val(Channel));
   m.addSubMenu("Canal MIDI",channels);
   if(standalone){m.addItem(400,String::fromUTF8("Áudio e entradas MIDI"));m.addItem(401,"Reabrir dispositivo");}
  }
  m.showMenuAsync(PopupMenu::Options().withTargetComponent(mapping?&learn:&config),[self=SafePointer<Editor>(this)](int r){
   if(!self||!r)return;
   auto& stage=self->p;
   if(r<100)stage.learn=r-1;
   else if(r<200){stage.mapping[r-101]=-1;stage.waiting=-1;stage.rearm=true;}
   else if(r==200)stage.learn=-1;
   else if(r<400)stage.change(Channel,r-300);
   else if(auto* h=StandalonePluginHolder::getInstance()){
    if(r==400)h->showAudioSettingsDialog();
    else{stage.stop=true;h->deviceManager.closeAudioDevice();h->deviceManager.restartLastAudioDevice();}
   }
  });
 }
 void timerCallback()override{
  if(p.activity.exchange(0))midi=6;else if(midi)--midi;
  if(tick)--tick;
  if(standalone&&deviceTick++%25==0)
   if(auto* holder=StandalonePluginHolder::getInstance()){
    auto* d=holder->deviceManager.getCurrentAudioDevice();
    if(auto* top=getTopLevelComponent())
     for(auto* child:top->getChildren())
      if(auto* b=dynamic_cast<TextButton*>(child);b&&b->getButtonText()=="Options")b->setButtonText(String::fromUTF8("Opções"));
    output=d?d->getName():String::fromUTF8("Sem dispositivo");
   }
  for(int i=0;i<4;i++){
   if(i<2)meter[i]=std::max(meter[i]*.84f,p.peak[i].exchange(0));
   int k=i*Stride;
   auto& s=sounds[p.val(k)];
   focus[i].setToggleState(active==i,dontSendNotification);
   bool on=p.val(k+Power);
   power[i].setToggleState(on,dontSendNotification);
   power[i].setButtonText(on?"Ligado":"Desligado");
   auto name=focus[i].getButtonText()+" "+power[i].getButtonText();
   power[i].setTitle(name);power[i].setName(name);power[i].setTooltip(name);
   for(int j:{Volume,Tone,Rev,Effect,Release}){
    auto& sld=sliders[k+j];
    auto colour=on&&active==i&&(j==Volume||j==Tone)?(j==Volume?gold:fire):Colour(0xff9b939b);
    if(sld.findColour(Slider::rotarySliderFillColourId)!=colour)sld.setColour(Slider::rotarySliderFillColourId,colour);
   }
   star[i].setButtonText(favourites.contains(String(p.val(k)))?CharPointer_UTF8("★"):CharPointer_UTF8("☆"));
   sliders[k+Effect].setVisible(s.fx!=0);
   sliders[k+Release].setVisible(s.type==0);
   leslie[i].setVisible(s.type==4);
   leslie[i].setButtonText(p.val(k+Fast)?String::fromUTF8("Rápida"):"Lenta");
   sliders[k+Tone].setDoubleClickReturnValue(true,s.tone);
   sliders[k+Rev].setDoubleClickReturnValue(true,s.rev);
   sliders[k+Effect].setDoubleClickReturnValue(true,s.amount);
  }
  for(int i=0;i<=Master;i++)if(sliders[i].isVisible()&&!sliders[i].isMouseButtonDown())sliders[i].setValue(p.val(i),dontSendNotification);
  learn.setToggleState(p.learn>=0,dontSendNotification);
  repaint();
 }
public:
 Editor(Stage& stage):AudioProcessorEditor(stage),p(stage),standalone(stage.wrapperType==AudioProcessor::wrapperType_Standalone){
  setLookAndFeel(&look);
  saves.createDirectory();
  favourites=StringArray::fromLines(stars.loadFileAsString());
  addAndMakeVisible(search);search.setTextToShowWhenEmpty(String::fromUTF8("Buscar timbre…"),muted);search.setFont(font(12));search.setIndents(2,4);search.setTitle("Buscar timbre");
  search.onTextChange=[this]{refresh();};
  search.onReturnKey=[this]{returnKeyPressed(0);};
  addAndMakeVisible(cat);
  categories.add("Todos");
  for(auto& s:sounds)categories.addIfNotAlreadyThere(String::fromUTF8(s.cat));
  cat.addItemList(categories,1);cat.setSelectedId(1,dontSendNotification);cat.onChange=[this]{refresh();};
  button(fav,"Favoritos",gold,[this]{refresh();});fav.setClickingTogglesState(true);
  list.setModel(this);addAndMakeVisible(list);list.setColour(ListBox::backgroundColourId,panel);list.setRowHeight(44);list.setWantsKeyboardFocus(true);
  addAndMakeVisible(performance);performance.setEditableText(true);performance.setTitle("Performance");loadNames("Inicial");
  performance.setTooltip("Digite o nome e clique em Salvar ou abra a lista para carregar");
  performance.onChange=[this]{
   if(performance.getSelectedId()==0)return;
   MemoryBlock b;
   auto file=saves.getChildFile(File::createLegalFileName(performance.getText())+".stage37");
   if(file.loadFileAsData(b)&&p.restore(b.getData(),int(b.getSize()),true)){refresh();status("Performance carregada");}
   else status(String::fromUTF8("Arquivo inválido • estado preservado"));
  };
  button(save,"Salvar",ink,[this]{storePerformance();});
  button(panic,"Panic",red,[this]{p.stop=true;status("Panic acionado");});
  button(config,"Ajustes",ink,[this]{options(false);});
  button(learn,"MIDI Learn",gold,[this]{if(p.learn>=0)p.learn=-1;else options(true);});
  learn.setTooltip(String::fromUTF8("Escolha um destino e mova um CC livre. Um CC em uso será transferido."));
  setupSlider(Master,Slider::LinearHorizontal,accent[1]);
  for(int i=0;i<4;i++){
   int k=i*Stride;auto c=accent[i];
   button(focus[i],"Layer "+String::charToString("ABCD"[i]),c,[this,i]{active=i;refresh();});
   focus[i].setTooltip("Direcionar a biblioteca para este layer");
   button(power[i],"",c,[this,k]{p.change(k+Power,!p.val(k+Power));timerCallback();});
   button(star[i],"",gold,[this,k]{
    auto key=String(p.val(k));
    if(favourites.contains(key))favourites.removeString(key);else favourites.add(key);
    if(!stars.replaceWithText(favourites.joinIntoString("\n")))status("Erro ao gravar favoritos");
    refresh();
   });
   star[i].setTooltip("Favoritar ou remover este timbre");
   button(back[i],String::fromUTF8("‹"),ink,[this,i]{choose(i,-1);});button(next[i],String::fromUTF8("›"),ink,[this,i]{choose(i,1);});
   button(leslie[i],"",c,[this,k]{p.change(k+Fast,!p.val(k+Fast));});
   for(int j:{Tone,Rev,Effect,Release})setupSlider(k+j,Slider::RotaryHorizontalVerticalDrag,c);
   setupSlider(k+Volume,Slider::LinearVertical,c);
   setupSlider(k+Octave,Slider::IncDecButtons,c);
  }
  addMouseListener(this,true);
  setResizable(true,true);setResizeLimits(900,600,1680,1080);setSize(1120,720);
  setWantsKeyboardFocus(true);refresh();timerCallback();startTimerHz(25);
 }
 ~Editor()override{stopTimer();list.setModel(nullptr);setLookAndFeel(nullptr);}
 bool keyPressed(const KeyPress& key)override{
  if(key==KeyPress::escapeKey){p.stop=true;p.learn=-1;return true;}
  if(key.getModifiers().isCtrlDown()&&key.getKeyCode()=='F'){search.grabKeyboardFocus();return true;}
  return false;
 }
 void mouseDown(const MouseEvent& e)override{
  if(!e.mods.isPopupMenu())return;
  for(int i=0;i<=Master;i++)if(learnable(i)){
   Component* component=&sliders[i];
   if(i%Stride==Power)component=&power[i/Stride];
   if(i%Stride==Fast)component=&leslie[i/Stride];
   if(e.originalComponent!=component&&!component->isParentOf(e.originalComponent))continue;
   PopupMenu menu;
   menu.addSectionHeader(p.controls[i]->getName(40)+"   /   "+binding(p.mapping[i]));
   menu.addItem(1,"Learn MIDI CC");
   if(toggleTarget(i))menu.addItem(2,"Learn MIDI Note");
   menu.addItem(3,"Remover mapeamento",p.mapping[i]>=0);
   menu.addItem(4,String::fromUTF8("Restaurar valor padrão"));
   menu.showMenuAsync(PopupMenu::Options().withTargetComponent(component),[self=SafePointer<Editor>(this),i](int r){
    if(!self||!r)return;
    auto& stage=self->p;
    stage.learn=-1;stage.waiting=-1;
    if(r==1||r==2)stage.learn=i+(r==2?Count:0);
    if(r==3){stage.mapping[i]=-1;stage.rearm=true;}
    if(r==4){
     auto* c=static_cast<AudioProcessorParameter*>(stage.controls[i]);
     stage.change(i,roundToInt(stage.controls[i]->convertFrom0to1(c->getDefaultValue())));
    }
   });
   return;
  }
 }
 #include "Layout.inc"
