from pathlib import Path
import pedalboard, numpy as np, sys
module=Path(sys.argv[1]).resolve()/'Stage37 Desktop.vst3/Contents/x86_64-win/Stage37 Desktop.vst3'
for i in (0,2,6,22,25,31,165):
 p=pedalboard.load_plugin(str(module))
 p.parameters['a_timbre'].raw_value=i/167
 p.a_efeito=50
 x=p([(bytes([144,60,96]),0.),(bytes([128,60,0]),66176/44100)],2.5,44100,buffer_size=128)
 ref=np.fromfile('docs/audio/'+str(i)+'-ref.wav',dtype='<f4',offset=44).reshape(-1,2).T[:,:x.shape[1]]
 print(i,p.a_timbre,'error',np.max(abs(x-ref)),'RMS delta',np.sqrt(np.mean((x-ref)**2)),flush=True)
 del p
