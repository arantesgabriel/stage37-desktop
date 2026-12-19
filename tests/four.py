from pathlib import Path
import pedalboard as pb,numpy as np,sys
path=Path(sys.argv[1]).resolve()/'Stage37 Desktop.vst3/Contents/x86_64-win/Stage37 Desktop.vst3'
a=pb.load_plugin(str(path))
def render(p):
 x=p([(bytes([144,60,96]),0.),(bytes([128,60,0]),.6)],1.,48000,buffer_size=127)
 assert np.isfinite(x).all()
 return x
def mask(m):
 for i,l in enumerate('abcd'):setattr(a,l+'_ativo',bool(m&(1<<i)))
mask(15)
full=render(a)
for i in range(4):
 mask(1<<i);single=render(a);mask(15^(1<<i));delta=np.max(abs(full-render(a)))
 print('layer','ABCD'[i],np.max(abs(single)),delta)
 assert np.max(abs(single))>0 and delta>1e-5
mask(15)
a.c_volume=24;a.d_cutoff=63
b=pb.load_plugin(str(path));b.raw_state=a.raw_state
assert b.c_volume==24 and b.d_cutoff==63 and b.d_ativo and b.c_ativo
print('4 layers restore passed')
