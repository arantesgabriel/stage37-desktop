#pragma once
namespace design {
const Colour bg{0xff18151a},panel{0xff231f25},face{0xff1e191f},line{0xff503d4b},ink{0xfff2f1f3},muted{0xffb4b4bb},
 plum{0xff1c0113},fire{0xfff03c02},red{0xffff9678},gold{0xffffae91},accent[]{gold,gold,gold,gold};
Font font(float size,bool bold=false){
 static auto normal=Typeface::createSystemTypefaceFor(BinaryData::ChakraPetchRegular_ttf,BinaryData::ChakraPetchRegular_ttfSize);
 static auto medium=Typeface::createSystemTypefaceFor(BinaryData::ChakraPetchMedium_ttf,BinaryData::ChakraPetchMedium_ttfSize);
 static auto strong=Typeface::createSystemTypefaceFor(BinaryData::ChakraPetchSemiBold_ttf,BinaryData::ChakraPetchSemiBold_ttfSize);
 return Font(FontOptions(bold?strong:size>=13?medium:normal)).withHeight(size*1.25f);
}
String display(int n){
 auto words=StringArray::fromTokens(String::fromUTF8(sounds[n].name)," ","");
 for(auto& word:words)if(word!="DX"&&word!="FM"&&word!="B3")word=word.substring(0,1)+word.substring(1).toLowerCase();
 return words.joinIntoString(" ");
}
void label(Graphics& g,String t,Rectangle<int> b,float size,Colour c=ink,bool bold=false,int align=Justification::centredLeft){
 g.setColour(c);g.setFont(font(size,bold));g.drawFittedText(t,b,align,1,.78f);
}
void box(Graphics& g,Rectangle<int> b,Colour fill,Colour border=line,float radius=7){
 auto r=b.toFloat().reduced(.5f);g.setColour(fill);g.fillRoundedRectangle(r,radius);
 g.setColour(border);g.drawRoundedRectangle(r,radius,1);
}
struct Look:LookAndFeel_V4{
 Look(){
  setDefaultSansSerifTypeface(font(13).getTypefacePtr());
  setColour(ComboBox::textColourId,ink);
  setColour(TextEditor::backgroundColourId,bg);setColour(TextEditor::outlineColourId,Colours::transparentBlack);
  setColour(TextEditor::focusedOutlineColourId,Colours::transparentBlack);
  setColour(PopupMenu::backgroundColourId,panel);
  setColour(Slider::textBoxOutlineColourId,Colours::transparentBlack);
  setColour(Slider::textBoxTextColourId,ink);
  setColour(ScrollBar::thumbColourId,line);
 }
 void drawComboBox(Graphics& g,int w,int h,bool,int,int,int,int,ComboBox& b)override{
  box(g,b.getLocalBounds(),h>36?Colour(0xff151216):panel,b.hasKeyboardFocus(true)?fire:line);
  if(h>36)label(g,"Performance",{11,2,w-30,17},12,muted);
  g.setColour(muted);g.drawLine(w-22,h/2-2,w-18,h/2+2,1.2f);g.drawLine(w-18,h/2+2,w-14,h/2-2,1.2f);
 }
 void positionComboBoxText(ComboBox& b,Label& l)override{
  bool tall=b.getHeight()>36;l.setBounds(tall?9:7,tall?16:0,b.getWidth()-33,tall?26:b.getHeight());
  l.setFont(font(tall?18:12,tall));
 }
 void drawButtonBackground(Graphics& g,Button& b,const Colour&,bool hover,bool down)override{
  auto t=b.getButtonText();bool on=b.getToggleState(),power=t=="Ligado"||t=="Desligado";
  if(t.startsWith("Layer")||t.length()==1){
   if(hover||down||b.hasKeyboardFocus(true))box(g,b.getLocalBounds(),line);
   return;
  }
  bool panic=t=="Panic";
  box(g,b.getLocalBounds(),down||hover?line:power&&on?Colour(0xff41131c):panic||on?Colour(0xff34161e):face,
    b.hasKeyboardFocus(true)?red:power&&on?Colour(0xffa30006):panic?Colour(0xff824049):line,t=="Favoritos"?6:15);
 }
 void drawButtonText(Graphics& g,TextButton& b,bool,bool)override{
  auto t=b.getButtonText();float x=b.getWidth()*.5f,y=b.getHeight()*.5f;
  auto stroke=[&](float a,float d,float c,float e){g.drawLine(x+a,y+d,x+c,y+e,1.35f);};
  g.setColour(Colour(0xffdfd3dc));
  if(t=="Salvar"){
   Path p;p.startNewSubPath(x-6,y-6);p.lineTo(x+3,y-6);p.lineTo(x+6,y-3);p.lineTo(x+6,y+6);p.lineTo(x-6,y+6);p.closeSubPath();g.strokePath(p,PathStrokeType(1.2f));
   g.drawRect(x-3,y+1,6.f,5.f,1.f);g.drawRect(x-3,y-6,5.f,4.f,1.f);
  }else if(t=="Ajustes"){
   for(int i=-1;i<=1;i++){stroke(-6,i*4,6,i*4);stroke(i==0?3:-2,i*4-2,i==0?3:-2,i*4+2);}
  }else if(t=="Ligado"||t=="Desligado"){
   g.setColour(b.getToggleState()?red:Colour(0xffad9fa9));Path p;p.addCentredArc(x,y,5.5f,5.5f,0,.55f,5.73f,true);g.strokePath(p,PathStrokeType(1.5f));stroke(0,-7,0,0);
  }else if(t==CharPointer_UTF8("★")||t==CharPointer_UTF8("☆")){
   Path p;p.addStar({x,y},5,3.8f,8.f);if(t==CharPointer_UTF8("★")){g.setColour(gold);g.fillPath(p);}else g.strokePath(p,PathStrokeType(1));
  }else if(t==CharPointer_UTF8("‹")||t==CharPointer_UTF8("›")){
   int d=t==CharPointer_UTF8("‹")?-1:1;stroke(-2*d,-4,2*d,0);stroke(2*d,0,-2*d,4);
  }else if(t.startsWith("Layer")){
   label(g,t,{1,0,53,b.getHeight()},14,ink,true);if(b.getToggleState()){g.setColour(Colour(0xffff733f));g.fillEllipse(58.f,y-2.5f,5.f,5.f);}
  }else{
   bool midi=t=="MIDI Learn";auto r=b.getLocalBounds().reduced(3,0);
   if(t=="Panic"){g.setColour(red);g.drawRect(13.f,y-3,6.f,6.f,1.25f);r.removeFromLeft(11);}
   if(midi&&b.getWidth()>95){g.drawEllipse(12.f,y-6,12.f,12.f,1.f);for(int i=0;i<3;i++)g.fillEllipse(14.f+i*3,y-2+(i==1?-2:0),2.f,2.f);r.removeFromLeft(19);}
   label(g,t,r,t=="Favoritos"||b.getWidth()<88?12:13,t=="Panic"?red:b.getToggleState()?gold:ink,t.length()>1,Justification::centred);
  }
 }
 Slider::SliderLayout getSliderLayout(Slider& s)override{
  Slider::SliderLayout l;auto r=s.getLocalBounds();
  if(s.getSliderStyle()==Slider::IncDecButtons){l.sliderBounds=r;l.textBoxBounds=r.withSizeKeepingCentre(25,24);}
  else if(s.isHorizontal()){l.textBoxBounds=r.removeFromRight(59);l.sliderBounds=r.withTrimmedRight(4);}
  else if(s.isVertical()){l.textBoxBounds=r.removeFromBottom(23);l.sliderBounds=r;}
  else{l.sliderBounds=r;l.textBoxBounds=r.withSizeKeepingCentre(32,17);}
  return l;
 }
 Label* createSliderTextBox(Slider& s)override{
  auto* l=LookAndFeel_V4::createSliderTextBox(s);bool knob=s.getSliderStyle()==Slider::RotaryHorizontalVerticalDrag;
  l->setFont(font(knob?10.5f:s.isHorizontal()?16:12,true));l->setBorderSize(BorderSize<int>(0));
  return l;
 }
 void drawRotarySlider(Graphics& g,int x,int y,int w,int h,float pos,float a,float b,Slider& s)override{
  float cx=x+w*.5f,cy=y+h*.5f,r=std::min(22.f,std::min(w,h)*.5f-2);
  auto arc=[&](float end,Colour c){Path p;p.addCentredArc(cx,cy,r,r,0,a,end,true);g.setColour(c);g.strokePath(p,PathStrokeType(2));};
  arc(b,line);arc(a+pos*(b-a),s.findColour(Slider::rotarySliderFillColourId));
  r-=5;g.setColour(Colours::black.withAlpha(.45f));g.fillEllipse(cx-r,cy-r+2,2*r,2*r);
  g.setColour(Colour(0xff2a242b));g.fillEllipse(cx-r,cy-r,2*r,2*r);
  g.setColour(s.isMouseOverOrDragging()?red:Colour(0xff62555f));g.drawEllipse(cx-r,cy-r,2*r,2*r,1);
 }
 int getSliderThumbRadius(Slider&)override{return 5;}
 void drawLinearSlider(Graphics& g,int x,int y,int w,int h,float pos,float,float,Slider::SliderStyle,Slider& s)override{
  float cx=x+w*.5f,cy=y+h*.5f;
  if(s.isVertical()){
   g.setColour(line);for(int j=0;j<5;j++)g.fillRect(cx+8,y+j*h*.25f,4.f,1.f);
   g.fillRoundedRectangle(cx-2,y,4,h,2);g.setColour(bg);g.fillRect(cx-1,y+1.f,2.f,h-2.f);
   g.setColour(s.findColour(Slider::rotarySliderFillColourId));g.fillRect(cx-1,pos,2.f,y+h-pos);
   g.setColour(ink);g.fillRoundedRectangle(cx-10,pos-4,20,8,1);g.setColour(line);g.fillRect(cx-8,pos,16.f,1.f);
  }else{
   g.setColour(line);g.fillRect(float(x),cy-1,w*1.f,3.f);g.setColour(ink);g.fillRect(float(x),cy-1,pos-x,3.f);g.fillRoundedRectangle(pos-3,cy-7,6,14,1);
  }
 }
};
}
using namespace design;
