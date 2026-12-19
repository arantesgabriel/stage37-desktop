#pragma once
#include "dsp.h"
#include "sounds.h"
#include "BinaryData.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
#include <cstring>
#include <stdexcept>

struct Layer {
 int preset,enabled,volume,octave,tone,reverb,effect,release,fast;
 bool operator==(const Layer&) const = default;
};

// Each embedded module owns its stack, globals, tables and sample data.
class Module {
 w2c_dsp m{};
 unsigned bank=0, end=0;
 std::vector<unsigned char> initial;
 float* out[2]{};
public:
 Module(){
  static const bool ready=[](){wasm_rt_init();return true;}();
  (void)ready;
  wasm2c_dsp_instantiate(&m);
  w2c_dsp_w_init(&m);
  bank=w2c_dsp_w_bank(&m);end=bank+w2c_dsp_w_bank_max(&m);
  if(BinaryData::pool_binSize>int(end-bank)) throw std::runtime_error("PLB1");
  auto d=m.w2c_memory.data;
  std::memcpy(d+bank,BinaryData::pool_bin,BinaryData::pool_binSize);
  if(w2c_dsp_w_load(&m))throw std::runtime_error("PLB1");
  initial.assign(d,d+bank);
  initial.insert(initial.end(),d+end,d+m.w2c_memory.size);
  for(int c=0;c<2;c++)out[c]=reinterpret_cast<float*>(d+w2c_dsp_w_out(&m,c));
 }
 ~Module(){wasm2c_dsp_free(&m);}
 Module(const Module&)=delete;
 void clear(){
  auto d=m.w2c_memory.data;
  std::memcpy(d,initial.data(),bank);
  std::memcpy(d+end,initial.data()+bank,initial.size()-bank);
 }
 void configure(int p,Layer a,bool replace){
  if(replace){
   std::memcpy(m.w2c_memory.data+bank+16+48*p,sounds[a.preset].slot,48);
   w2c_dsp_w_part(&m,p,a.enabled?p:255);
  }
  w2c_dsp_w_oct(&m,p,12*a.octave);
  w2c_dsp_w_level(&m,p,a.volume*a.volume*.0001f);
  w2c_dsp_w_tone(&m,p,a.tone/100.f);
  w2c_dsp_w_reverb2(&m,p,a.reverb/100.f);
  w2c_dsp_w_fx(&m,p,a.effect/100.f);
  if(a.enabled&&sounds[a.preset].type==0)w2c_dsp_w_release(&m,a.release/100.f);
  if(a.enabled&&sounds[a.preset].type==4)w2c_dsp_w_leslie(&m,a.fast);
 }
 void event(int status,int a,int b){
  switch(status){
   case 0x90:if(b){w2c_dsp_w_on(&m,a,b);break;} [[fallthrough]];
   case 0x80:w2c_dsp_w_off(&m,a);break;
   case 0xe0:w2c_dsp_w_bend(&m,((a+b*128)-8192)/4096.f);break;
   case 0xb0:
    if(a==64)w2c_dsp_w_sus(&m,b>=64);
    if(a==1)w2c_dsp_w_mod(&m,b/127.f);
    if(a==123)for(int k=0;k<128;k++)w2c_dsp_w_off(&m,k);
  }
 }
 void render(){w2c_dsp_block(&m,w2c_dsp_w_out(&m,0),w2c_dsp_w_out(&m,1));}
 float value(int c,int i)const{return out[c][i];}
};

// Streaming polyphase Blackman-windowed sinc. Source cursor never advances
// past the event being processed except for the fixed DSP quantum.
struct Engine {
 Module main, extra;
 Layer previous[2]{};
 bool started=false,separate=false;
 static constexpr int taps=48,phases=512;
 float table[phases][taps]{}, ring[2][64]{},last[2]{},tail[2]{};
 int cursor=32,write=0,fade=0;
 double pos=0,step=1;
 int mod=0,bend=8192,sustain=0;
 int prepare(double rate){
  step=44100./rate;
  const double scale=std::min(1.,1./step);
  for(int p=0;p<phases;p++){
   double sum=0;
   for(int k=0;k<taps;k++){
    double x=k-taps/2+p/double(phases),a=x*3.141592653589793;
    double win=.42+.5*cos(a/24)+.08*cos(a/12);
    sum+=table[p][k]=float(win*(a==0?scale:sin(a*scale)/a));
   }
   for(auto& v:table[p])v/=float(sum);
  }
  panic();
  // The upstream look-ahead limiter emits dl[] one quantum later.
  return int(std::round((step==1?32:56)/step));
 }
 void resetAudio(){
  cursor=32;write=0;pos=0;
  std::memset(ring,0,sizeof ring);
  main.clear();if(separate)extra.clear();
 }
 void panic(){
  resetAudio();started=false;separate=false;fade=0;
  mod=sustain=0;bend=8192;last[0]=last[1]=0;
 }
 void set(Layer a,Layer b){
  if(started&&a==previous[0]&&b==previous[1])return;
  bool replace=!started||a.enabled!=previous[0].enabled||b.enabled!=previous[1].enabled||
               a.preset!=previous[0].preset||b.preset!=previous[1].preset;
  if(replace){
   int t=sounds[a.preset].type;
   separate=a.enabled&&b.enabled&&t==sounds[b.preset].type&&(t==0||t==2||t==4);
   if(started){
    fade=128;std::copy_n(last,2,tail);
    resetAudio();
   }else if(separate)extra.clear();
  }
  main.configure(0,a,replace);
  (separate?extra:main).configure(1,b,replace);
  if(replace){
   midi(0xb0,64,sustain);midi(0xb0,1,mod);midi(0xe0,bend%128,bend/128);
  }
  previous[0]=a;previous[1]=b;started=true;
 }
 void midi(int s,int a,int b){
  if(s==0xb0&&a==64)sustain=b;
  if(s==0xb0&&a==1)mod=b;
  if(s==0xe0)bend=a+b*128;
  main.event(s,a,b);if(separate)extra.event(s,a,b);
 }
 void sample(float& left,float& right){
  while(pos>=0){
   if(cursor==32){main.render();if(separate)extra.render();cursor=0;}
   write=(write+1)&63;
   for(int c=0;c<2;c++)ring[c][write]=main.value(c,cursor)+(separate?extra.value(c,cursor):0);
   ++cursor;pos-=1;
  }
  int phase=std::clamp(int((pos+1)*phases),0,phases-1);
  for(int c=0;c<2;c++){
   float y=0;
   if(step==1)y=ring[c][write];
   else for(int k=0;k<taps;k++)y+=ring[c][(write-k)&63]*table[phase][k];
   if(fade)y+=(tail[c]-y)*(fade/128.f);
   // Original palco.c safety curve, only for the sum of independent modules.
   if(separate&&std::abs(y)>.86f){
    float d=std::abs(y)-.86f;
    y=std::copysign(.86f+.12f*d/(.12f+d),y);
   }
   last[c]=y;
  }
  left=last[0];right=last[1];pos+=step;if(fade)--fade;
 }
};
