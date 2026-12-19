import csv, json
from pathlib import Path
import numpy as np
reports=[]
for f in Path("docs/audio").glob("*-ref.wav"):
 def metrics(p):
  a=np.fromfile(p,dtype='<f4',offset=44).reshape(-1,2).astype(float)
  mono=np.mean(a,axis=1)
  # fundamental candidate via normalized autocorrelation during sustain
  z=mono[11025:33075].copy()
  z-=z.mean()
  ac=np.fft.irfft(abs(np.fft.rfft(z,65536))**2)[:900]
  ac/=max(ac[0],1e-20)
  peaks=np.flatnonzero((ac[1:-1]>ac[2:]) & (ac[1:-1]>=ac[:-2]))+1
  peaks=peaks[(peaks>35)&(ac[peaks]>.65)]
  lag=next((k for k in peaks if ac[k]>=ac[peaks].max()*.93),None)
  hz=round(44100/lag,2) if lag else None
  spectrum=abs(np.fft.rfft(a*np.hanning(len(a))[:,None],axis=0))
  env=np.sqrt(np.mean(a[:110250].reshape(-1,441,2)**2,axis=(1,2)))
  return hz,spectrum,env
 hz,s,e=metrics(f)
 h,t,d=metrics(Path(str(f).replace('-ref','-port')))
 reports.append(dict(index=int(f.name.split('-')[0]),ref_candidate_Hz=hz,port_candidate_Hz=h,
  spectrum_relative_L2=float(np.linalg.norm(s-t)/np.linalg.norm(s)),max_rms_error_10ms=float(max(abs(e-d))),
  peak_ref_ms=int(np.argmax(e)*10),peak_port_ms=int(np.argmax(d)*10)))
assert len(reports)==7
Path('docs/spectrum.json').write_text(json.dumps(sorted(reports,key=lambda r:r['index']),indent=2))
with open('docs/comparison.csv') as f:comp=list(csv.DictReader(f))
with open('docs/notes.csv') as f:notes=list(csv.DictReader(f))
assert len(comp)==168 and all(r['fail']=='0' for r in comp)
with open('docs/PRESET_INVENTORY.csv',encoding='utf8') as f:rows=list(csv.DictReader(f))
for i,r in enumerate(rows):
 tested=[x for x in notes if int(x['id'])==i]
 assert len(tested)==24 and min(float(x['peak']) for x in tested)>1e-8
 r['check']='PLB1 + JS/port + 24/24'
with open('docs/PRESET_INVENTORY.csv','w',newline='',encoding='utf8') as f:
 w=csv.DictWriter(f,fieldnames=rows[0].keys());w.writeheader();w.writerows(rows)
print('Max error',max(float(r['maxError']) for r in comp),'peak range',min(float(x['peak']) for x in notes),max(float(x['peak']) for x in notes))
