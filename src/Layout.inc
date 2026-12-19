 void resized()override{
  int w=getWidth(),h=getHeight(),left=jlimit(202,260,int(w*.212)),end=w-18;
  int group=int(w*.397),cmd=int(w*.724),start=w<1000?157:168;
  performance.setBounds(start,13,group-start-72,44);save.setBounds(group-61,19,42,32);
  int m=group+16,st=group+(cmd-group)*55/100;
  sliders[Master].setBounds(m,32,st-m-8,26);
  int span=end-cmd-16,gap=w<1000?8:12,sz=w<1000?36:42,mw=(span-sz-gap*2)/2;
  learn.setBounds(cmd+16,19,mw,32);config.setBounds(learn.getRight()+gap,19,sz,32);
  panic.setBounds(config.getRight()+gap,19,mw,32);
  library={17,85,left,h-145};
  search.setBounds(56,137,left-56,25);cat.setBounds(30,174,left-121,30);fav.setBounds(left-83,174,87,30);
  list.setBounds(26,214,left-18,((h-279)/44)*44);
  int width=(w-left-65)/2;
  for(int i=0;i<4;i++){
   int x=33+left+(i%2)*(width+14),k=i*Stride;
   int ph=(h-159)/2,y=85+(i/2)*(ph+14);
   panels[i]={x,y,width,ph};
   focus[i].setBounds(x+13,y+12,66,28);power[i].setBounds(x+width-57,y+13,42,27);
   star[i].setBounds(x+width-96,y+12,34,29);
   sliders[k+Octave].setBounds(x+130,y+14,68,26);
   int dh=ph<245?55:66;
   back[i].setBounds(x+width-81,y+53,29,dh);next[i].setBounds(x+width-52,y+53,29,dh);
   int cy=y+53+dh+37;
   for(int j=0;j<5;j++){
    int cx=x+46+j*(width-92)/4;
    auto& s=sliders[k+(j?Tone+j-1:Volume)];
    s.setBounds(cx-27,cy,54,j?54:std::min(92,y+ph-cy-5));
    if(j==4)leslie[i].setBounds(cx-29,cy+10,58,31);
   }
  }
 }
 void paint(Graphics& g)override{
  int w=getWidth(),h=getHeight(),group=int(w*.397),cmd=int(w*.724),st=group+(cmd-group)*55/100;
  g.fillAll(bg);g.setColour(line);
  g.drawHorizontalLine(69,0,w);g.drawHorizontalLine(h-40,0,w);
  for(int x:{group,cmd})g.drawVerticalLine(x,14,55);
  Path steps;steps.startNewSubPath(18,42);steps.lineTo(24,42);steps.lineTo(24,37);steps.lineTo(30,37);steps.lineTo(30,32);steps.lineTo(38,32);
  g.setColour(fire);g.strokePath(steps,PathStrokeType(2));
  label(g,"Stage37",{43,12,performance.getX()-48,44},27,ink,true);
  label(g,"MASTER",{group+18,12,93,22},14,muted,true);
  label(g,String::fromUTF8("SAÍDA"),{st,12,90,22},14,muted,true);
  int len=cmd-st-25,num=len/5;
  for(int c=0;c<2;c++){
   label(g,c?"R":"L",{st,33+c*11,13,12},10,muted,true);
   for(int j=0;j<num;j++){
    g.setColour(meter[c]*num>j?(j==num-1?red:j>num*.8?Colour(0xffcbb865):Colour(0xffabc1ae)):Colour(0xff343338));
    g.fillRect(st+15+j*5,36+c*11,3,7);
   }
  }
  box(g,library,panel,line,13);
  label(g,"Biblioteca",{31,94,129,31},16,ink,true);
  label(g,String(getNumRows()),{library.getRight()-61,94,41,31},12,muted,false,Justification::centredRight);
  box(g,{30,133,library.getWidth()-26,33},bg,search.hasKeyboardFocus(true)?fire:line);
  g.setColour(muted);g.drawEllipse(42.f,145.f,9.f,9.f,1.2f);g.drawLine(50,153,54,157,1.3f);
  for(int i=0;i<4;i++){
   auto area=panels[i];int x=area.getX(),width=area.getWidth(),k=i*Stride,y=area.getY();
   int n=p.val(k);auto& s=sounds[n];bool selected=active==i;
   box(g,area,panel,selected?Colour(0xff94616c):line,13);
   if(selected){g.setColour(fire);g.fillRoundedRectangle(x,y+area.getHeight()*.25f,3,area.getHeight()*.54f,1.5f);}
   label(g,"OITAVA",{x+87,y+13,42,27},10,muted);
   box(g,sliders[k+Octave].getBounds(),face,line,13);
   int dh=area.getHeight()<245?55:66;
   box(g,{x+13,y+53,width-26,dh},plum,line,10);
   box(g,{x+22,y+62,50,dh-18},selected?Colour(0xff3b1225):Colour(0xff291522),plum,7);
   label(g,String(n+1).paddedLeft('0',3),{x+22,y+53,50,dh},16,selected?gold:Colour(0xffd0bbc8),true,Justification::centred);
   label(g,String::fromUTF8(s.cat),{x+83,y+58,width-175,18},12,muted);
   label(g,display(n),{x+83,y+73,width-175,dh-26},23,ink,true);
   g.setColour(line);g.drawVerticalLine(x+width-84,y+65,y+41+dh);
   auto centered=[&](String text,int id){
    int cx=sliders[k+id].getBounds().getCentreX(),cw=(width-92)/4;
    label(g,text.toUpperCase(),{cx-cw/2,y+dh+66,cw,21},12,muted,false,Justification::centred);
   };
   centered("Volume",Volume);centered("Cutoff",Tone);centered("Reverb",Rev);
   if(s.fx)centered(String::fromUTF8(effects[s.fx]),Effect);
   if(s.type==0)centered("Release",Release);
   if(s.type==4)centered(String::fromUTF8("Rotação"),Release);
  }
  int y=h-37;
  g.setColour(midi?fire:Colour(0xffafc1b6));g.fillEllipse(21.f,y+14.f,6.f,6.f);
  label(g,"MIDI "+(p.val(Channel)?"Canal "+String(p.val(Channel)):String("Omni"))+(midi?"  ativo":""),{34,y,120,34},12,muted);
  int target=p.learn.load(),wait=p.waiting.load();String info=target>=0?String(target>=Count?"Toque uma nota / ":"Mova um CC / ")+p.controls[target%Count]->getName(32):wait>=0?"Pickup / "+p.controls[wait]->getName(30)+" "+String(p.val(wait)):tick?message:String::fromUTF8("Biblioteca → Layer ")+String::charToString("ABCD"[active]);
  label(g,info,{156,y,w-557,34},13,gold);
  label(g,(standalone?output.substring(0,28):String("VST3"))+String::fromUTF8("   ·   ")+String(p.rate.load()/1000.,p.rate.load()%1000?1:0)+String::fromUTF8(" kHz   ·   ")+String(p.frames.load())+" frames",{w-397,y,368,34},12,muted,false,Justification::centredRight);
 }
};
