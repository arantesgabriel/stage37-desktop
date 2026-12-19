const sounds=require('../catalog.cjs'), fs=require('fs'), run=require('child_process').execFileSync
const exe=process.argv[2]||'generated/render.exe'
fs.mkdirSync('docs/audio',{recursive:true})
let rows=['index,type,peakRef,peakPort,rmsRef,rmsPort,maxError,envelopeError,fail']
for(let [i,s] of sounds.entries()){
 const bank=Banco.buildBank([s])
 const [l,r]=Motor.offline(bank,[[0,'part',0,0],[0,'reverb',.3],[0,'level',0,.7225],[0,'on',60,96],[1500,'off',60]],2.5)
 fs.writeFileSync('generated/test.plb',bank)
 run(exe,['generated/test.plb'])
 const a=new Float32Array(l.length*2),b=new Float32Array(fs.readFileSync('generated/native.f32').buffer)
 let err=0,env=0,p=0,q=0,u=0,v=0,x=0,y=0
 for(let k=0;k<a.length;k++){
  let t=a[k]=(k%2?r:l)[k>>1],z=b[k]
  err=Math.max(err,Math.abs(t-z));p=Math.max(p,Math.abs(t));q=Math.max(q,Math.abs(z));u+=t*t;v+=z*z;x+=t*t;y+=z*z
  if(k%882===881){env=Math.max(env,Math.abs(Math.sqrt(x/882)-Math.sqrt(y/882)));x=y=0}
 }
 rows.push([i,s.type,p,q,Math.sqrt(u/a.length),Math.sqrt(v/a.length),err,env,+( !(err<=1e-6 && p>1e-8 && q>1e-8))].join(','))
 if([0,2,6,22,25,31,165].includes(i)){
  for(let [label,data] of [['ref',a],['port',b]]){
   let h=Buffer.alloc(44);h.write('RIFF');h.writeUInt32LE(data.byteLength+36,4);h.write('WAVEfmt ',8);h.writeUInt32LE(16,16);h.writeUInt16LE(3,20);h.writeUInt16LE(2,22);h.writeUInt32LE(44100,24);h.writeUInt32LE(352800,28);h.writeUInt16LE(8,32);h.writeUInt16LE(32,34);h.write('data',36);h.writeUInt32LE(data.byteLength,40)
   fs.writeFileSync('docs/audio/'+i+'-'+label+'.wav',Buffer.concat([h,Buffer.from(data.buffer)]))
  }
 }
}
fs.writeFileSync('docs/comparison.csv',rows.join('\n'))
const fails=rows.filter(r=>r.endsWith(',1'))
console.log(rows.length-1,'renders, failures',fails.length,fails.slice(0,2))
if(fails.length)process.exit(1)
