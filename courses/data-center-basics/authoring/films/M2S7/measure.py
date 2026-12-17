"""Build the picture cues from measured English audio and the retained phrase timing."""
from pathlib import Path
import wave,hashlib,json
import numpy as np
here=Path(__file__).resolve().parent
src=here.parents[2]/'audio/module2'
wav=next(src.glob('slide_07*.wav'))
script=wav.with_suffix('.txt')
with wave.open(str(wav)) as a:
    assert a.getnchannels()==1 and a.getsampwidth()==2
    rate=a.getframerate()
    duration=a.getnframes()/rate
    x=np.frombuffer(a.readframes(a.getnframes()),dtype='<i2').astype(float)
n=rate//100
e=20*np.log10((np.mean(x[:len(x)//n*n].reshape(-1,n)**2,1)**.5+1e-9)/32768)
y=np.diff(np.r_[False,e<-48,False].astype(int))
p,q=np.where(y>0)[0],np.where(y<0)[0]
pauses=[(round(float(j*n/rate),2),round(float(k*n/rate),2)) for j,k in zip(p,q) if k-j>=12]
old=json.loads((here/'prior-timeline.json').read_text())
edit=json.loads((here/'edit.json').read_text())
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
assert sha(wav)==edit['audio_sha256'] and sha(script)==edit['script_sha256']
assert edit['source_audio_sha256']==old['audio_sha256'] and abs(duration-edit['duration_seconds'])<1e-6
beats={k:v for k,v in old['beats'].items() if v['start']<57.8}
words=edit['words']
for label,a,b in [('acfeed',0,7),('cord',8,14),('inputAC',15,18),('psu',19,24),('inside',25,31),('convertAC',32,35),('outputDC',36,37),('electronics',38,49)]:
    beats[label]={'phrase':' '.join(x['text']for x in words[a:b+1]),'start':words[a]['start'],'end':words[b]['end'],'source':'Leo native recording, word timing offset by the sample-accurate edit point.'}
for k in ['both','checks','hold']:
    o=old['beats'][k]
    beats[k]=dict(o,start=round(o['start']+edit['shift'],5),end=round(o['end']+edit['shift'],5))
assert all(b['phrase'] in script.read_text()for b in beats.values())
data=dict(module=2,slide=7,duration_seconds=duration,fps=30,audio_sha256=sha(wav),script_sha256=sha(script),stage='Final English WAV',method='Original opening and conclusion retain their measured pauses. Refer to edit.json for the slower AC passage and its word times.',pauses=pauses,beats=beats,final_hold_starts=beats['hold']['start'])
(here/'timeline.json').write_text(json.dumps(data,indent=2)+'\n')
print('AC scene',beats['acfeed']['start'],beats['both']['start'],'DC out',beats['outputDC']['start'],'hold',data['final_hold_starts'])
