#include "dsp.h"
#include <stdio.h>
#include <math.h>
#include <string.h>
int main(int argc,char** argv){
 wasm_rt_init();
 w2c_dsp m={0};
 wasm2c_dsp_instantiate(&m);
 w2c_dsp_w_init(&m);
 unsigned char* data=m.w2c_memory.data;
 FILE* f=fopen(argc>1?argv[1]:"generated/piano.plb","rb");
 if(!f)return 1;
 size_t size=fread(data+w2c_dsp_w_bank(&m),1,w2c_dsp_w_bank_max(&m),f);
 fclose(f);
 if(size<400||w2c_dsp_w_load(&m))return 2;
 int p=argc>2?atoi(argv[2]):0;
 w2c_dsp_w_part(&m,p,0);
 w2c_dsp_w_reverb(&m,.30f);
 w2c_dsp_w_level(&m,p,.7225f);
 w2c_dsp_w_on(&m,60,96);
 f=fopen("generated/native.f32","wb");
 double peak=0;
 for(int b=0;b<862;b++){
  if(b==517)w2c_dsp_w_off(&m,60);
  unsigned l=w2c_dsp_w_out(&m,0),r=w2c_dsp_w_out(&m,1);
  for(int k=0;k<4;k++){
   w2c_dsp_block(&m,l,r);
   for(int i=0;i<32;i++){
    float v[2];memcpy(v,data+l+i*4,4);memcpy(v+1,data+r+i*4,4);
    if(!isfinite(v[0])||!isfinite(v[1]))return 3;
    peak=fmax(peak,fmax(fabs(v[0]),fabs(v[1])));
    fwrite(v,4,2,f);
   }
  }
 }
 fclose(f);wasm2c_dsp_free(&m);
 printf("peak %.9g\n",peak);
 return peak<=1e-8;
}
