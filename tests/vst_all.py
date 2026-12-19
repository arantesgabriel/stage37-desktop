from pathlib import Path
import pedalboard, numpy as np, sys, csv
module=Path(sys.argv[1]).resolve()/'Stage37 Desktop.vst3/Contents/x86_64-win/Stage37 Desktop.vst3'
p=pedalboard.load_plugin(str(module))
p.a_efeito=50
worst=0
with open('docs/vst_ab.csv','w',newline='') as f:
 out=csv.writer(f)
 out.writerow(('index','peak','max_error','rms_error'))
 for i in range(168):
  p.parameters['a_timbre'].raw_value=i/167
  x=p([(bytes([144,60,96]),0.),(bytes([128,60,0]),66176/44100)],2.5,44100,buffer_size=128,reset=True)
  ref=np.fromfile('generated/ref'+str(i)+'.bin',dtype='<f4').reshape(-1,2).T[:,:x.shape[1]]
  e=np.max(abs(x-ref))
  assert np.isfinite(x).all()
  worst=max(e,worst)
  out.writerow((i,np.max(abs(x)),e,np.sqrt(np.mean((x-ref)**2))))
  if e>1e-6: print(i,p.a_timbre,e)
print('max',worst)
assert worst<=1e-6
