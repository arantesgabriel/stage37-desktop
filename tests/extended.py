exec(open('tests/host.py',encoding='utf8').read())
print("Extension: CC123, layer B, release, Leslie, mute, stealing")
def diff(label,u,v):
 d=rms(u-v)
 print(label,float(d))
 assert d>1e-6
p=load()
seq=[on(),off(.15)]
p.a_release=0;u=run(p,seq)
p.a_release=100;diff("release",u,run(p,seq))
preset(p,25);p.a_efeito=0
p.a_leslie=False;u=run(p,[on()],dur=3)
p.a_leslie=True;diff("leslie",u,run(p,[on()],dur=3))
p=load()
p.b_ativo=True
u=run(p,[on()])
p.a_ativo=False
v=run(p,[on()])
diff('layer A+B vs B',u,v)
p.b_oitava=1
diff('B octave',v,run(p,[on()]))
p.b_ativo=False
assert rms(run(p,[on()]))==0
p=load()
preset(p,22)
for sustain in [0,127]:
 x=run(p,[on(),cc(64,sustain,.05),cc(123,0,.1),cc(64,0,1.7)],dur=2)
 print('CC123 sustain',sustain,'tail',rms(x[:,44100:70000]))
 if sustain==0:base=x
 else:assert rms(x[:,44100:70000])>rms(base[:,44100:70000])
for i in [0,2,6,22,25,31,165]:
 preset(p,i)
 x=run(p,[on(n,100,(n-24)*.001) for n in range(24,100)]+[cc(120,0,.5)])
 assert rms(x[:,:20000])>0 and rms(x[:,25000:])==0
 print(i,'76 notes peak',abs(x).max())
print("HOST EXTENDED PASS")
