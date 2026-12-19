const fs=require('fs'), assert=require('assert'), exec=require('child_process').execFileSync
global.window=global
for(const f of ['piano','piano_leve','extras','fmini','motor_wasm','motor','banco'])require('./upstream/docs/'+f)
const b64=x=>Buffer.from(x,'base64'), sha=x=>require('crypto').createHash('sha256').update(x).digest('hex')
const sounds=Banco.library(b64(PIANO_B64),PALCO_FMINI,b64(PIANO_LEVE_B64))
for(const e of PALCO_EXTRAS)sounds.push({...e,id:e.name,type:5,data:b64(e.b64)})
const counts=Array(7).fill(0), banks=[], entries=[]
let size=400
fs.mkdirSync('docs',{recursive:true})
fs.mkdirSync('generated',{recursive:true})
const write=(f,data)=>fs.writeFileSync('generated/'+f,data)
for(const [i,s] of sounds.entries()){
 counts[s.type]++
 const bank=Buffer.from(Banco.buildBank([s])), u=n=>bank.readUInt32LE(n)
 assert(u(0)===0x31424c50 && u(4)===bank.length && u(8)===1 && u(56)===400 && u(60)===s.data.length && bank[52]===s.type)
 assert(bank.subarray(400,400+u(60)).equals(Buffer.from(s.data)))
 const fixed=[0,156,16,16,20,0,52][s.type]
 if(fixed)assert.equal(u(60),fixed)
 if(s.type===0){
  assert.equal(16+32*u(400)+36*u(404)+u(408),u(60))
  for(let z=416,j=0;j<u(400);j++,z+=32){
   assert(u(z+4)+bank.readUInt16LE(z+2)<=u(404))
   assert(u(z+8)+2*Math.ceil(u(z+12)/2)<=u(408))
  }
 }
 if(s.type===5){
  for(let z=432,j=0;j<u(400);j++,z+=u(424)||32){
   const len=u(z+8), bytes=[Math.ceil(len/2),len*2,Math.ceil(len/32)*33][bank[z+2]]
   assert(len && u(z+4)>=32+u(400)*(u(424)||32) && u(z+4)+bytes<=u(60))
   assert(u(z+4)<u(60) && (u(z+12)===0xffffffff||u(z+12)<u(z+8)))
  }
 }
 const slot=Buffer.from(bank.subarray(16,64))
 slot.writeUInt32LE(size,40)
 entries.push('{'+[JSON.stringify(s.name),JSON.stringify(s.cat),s.type,s.fx,s.tone??50,s.rev??30,[50,45,35,0,50,60,60][s.fx],'{'+[...slot]+'}']+'}')
 banks.push(bank.subarray(400));size+=bank.length-400
 s.hash=sha(bank)
 if(!i)write('piano.plb',bank)
}
assert.equal(sha(b64(PALCO_WASM_B64)),'2fa992ec604bd62e4448be1a45639e105f72dca39ce2efba6bd50160d1ae64ae')
assert.deepEqual(sounds.map(s=>s.hash),require('./bank-lock.json'))
console.log(counts,size)
assert.deepEqual(counts,[2,16,4,3,6,3,134])
assert(size<=3<<20)
const head=Buffer.from(Banco.buildBank([]));head.writeUInt32LE(size,4)
if(require.main===module){
write('pool.bin',Buffer.concat([head,...banks]))
write('sounds.h','struct Sound {const char *name,*cat; int type,fx,tone,rev,amount; unsigned char slot[48];};\ninline constexpr Sound sounds[]={\n'+entries.join(',\n')+'\n};')
fs.writeFileSync('docs/PRESET_INVENTORY.csv','index,id,name,category,type,source,sha256_plb,check\n'+sounds.map((s,i)=>[i,s.id,s.name,s.cat,s.type,['piano'+(i?'_leve':''),'banco','banco','banco','banco','extras','fmini'][s.type]+'.js',s.hash,'PLB1'].map(x=>JSON.stringify(x)).join(',')).join('\n'))
 const tool=(name,...args)=>exec('deps/wabt-1.0.42/bin/'+name+'.exe',args)
 write('p.wasm',b64(PALCO_WASM_B64))
 tool('wasm2wat','generated/p.wasm','-o','generated/p.wat')
 const wat=fs.readFileSync('generated/p.wat','utf8')
 assert(wat.includes('(func (;7;) (type 2)\n    i32.const 4449472\n    i32.const 4449984\n    call 51'))
 write('patch.wat',wat.replace('(export "w_render"', '(export "block" (func 51))\n  (export "w_render"'))
 tool('wat2wasm','generated/patch.wat','-o','generated/dsp.wasm')
 tool('wasm2c','generated/dsp.wasm','-o','generated/dsp.c')
}
module.exports=sounds
