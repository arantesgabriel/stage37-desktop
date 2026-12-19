const sounds=require('../catalog.cjs')
for(const [i,s] of sounds.entries()){
 const [l,r]=Motor.offline(Banco.buildBank([s]),[[0,'part',0,0],[0,'reverb',.3],[0,'level',0,.7225],[0,'on',60,96],[1500,'off',60]],2.5)
 const stereo=new Float32Array(l.length*2)
 for(let k=0;k<l.length;k++){stereo[k*2]=l[k];stereo[k*2+1]=r[k]}
 require('fs').writeFileSync('generated/ref'+i+'.bin',Buffer.from(stereo.buffer))
}
