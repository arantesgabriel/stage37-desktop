from pathlib import Path
import sys, numpy as np, pedalboard as pb
path=Path(sys.argv[1]).resolve()/'Stage37 Desktop.vst3/Contents/x86_64-win/Stage37 Desktop.vst3'
def load():
 return pb.load_plugin(str(path))
a,b=load(),load()
assert a.is_instrument and b.is_instrument
print(pb.__version__,list(a.parameters))
def midi(t,*args):return bytes(args),t
def on(n=60,v=96,t=0):return midi(t,144,n,v)
def cc(n,v,t):return midi(t,176,n,v)
def off(t):return midi(t,128,60,0)
def run(p,seq,rate=44100,dur=1,buf=127):
 x=p(seq,dur,rate,buffer_size=buf)
 assert np.isfinite(x).all() and x.shape[0]==2
 return x
def rms(x):return np.sqrt(np.mean(x*x))
def preset(p,n):p.parameters['a_timbre'].raw_value=n/167.
preset(b,25)
print('instances',a.a_timbre,b.a_timbre)
x=run(a,[on()]);y=run(b,[on()])
print('RMS',rms(x),rms(y),'diff',rms(x-y))
assert rms(x-y)>.001
assert rms(run(a,[]))==0
b.master=31
assert a.master==100
saved=b.raw_state
c=load();c.raw_state=saved
print('restored',c.master,c.a_timbre)
assert c.master==b.master and c.a_timbre==b.a_timbre
for rate in (44100,48000,96000):
 for frames in (17,128,256,511,512):
  z=run(a,[on(t=.05),off(.25)],rate,.5,frames)
  assert rms(z[:,:int(.05*rate)])==0 and rms(z)>.001
print('15 formats passed, timestamp at 50ms')
preset(a,22)
base=run(a,[on(),off(.1)],dur=2)
pedal=run(a,[on(),cc(64,127,.05),off(.1),cc(64,0,1.7)],dur=2)
print('sustain tail',rms(base[:,44100:]),rms(pedal[:,44100:]))
assert rms(pedal[:,44100:])>rms(base[:,44100:])
for key,seq in [('bend',[midi(.1,224,127,127)]),('mod',[cc(1,110,.1)]),('panic',[cc(120,0,.3)])]:
 baseline=run(a,[on()])
 z=run(a,[on()]+seq)
 print(key,'difference',rms(baseline-z),'tail',rms(z[:,22050:]))
 if key=='panic':assert rms(z[:,22050:])==0
 if key=='bend':assert rms(baseline-z)>1e-4
for attr in ('a_cutoff','a_reverb','a_efeito','a_volume','master'):
 setattr(a,attr,0);u=run(a,[on()])
 setattr(a,attr,100);v=run(a,[on()])
 print(attr,rms(u-v))
 assert rms(u-v)>1e-5
print('VST3 PASS')
