"""Insert the conversational Summit passage in the two quiet gaps of Leo's original take."""
from pathlib import Path
import sys, wave, json, hashlib, array, audioop
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from record import recording_scripts,HERE
folder=HERE/'Recordings/slide_01'
sr=22050
fps=json.loads((HERE/'Opening/cut.json').read_text())['fps']
def sha(data):return hashlib.sha256(data).hexdigest()
def load(name):
    f=folder/name
    receipt=json.loads((f/'receipt.json').read_text())
    align=json.loads((f/'timing.json').read_text())
    assert sha((f/'paced.wav').read_bytes())==receipt['output_sha256']
    with wave.open(str(f/'paced.wav')) as audio:
        assert (audio.getframerate(),audio.getsampwidth(),audio.getnchannels())==(sr,2,1)
        samples=audio.readframes(audio.getnframes())
    return samples,align,receipt
base,old,original=load('source')
insert,new,take=load('hallway')
rate=original['tempo_factor']
assert rate==take['tempo_factor']
# These boundaries fall in digital silence. Keep the downstream take on the same
# video frame phase so the handoff between the chair and technician is unchanged.
start,stop=round(21.14*sr),round(26.87*sr)
delta=round(140*sr/fps)
newstart=round(6.58*sr)
newstop=newstart+(stop-start)+delta
for samples,n in [(base,start),(base,stop),(insert,newstart),(insert,newstop)]:
    assert audioop.max(samples[2*n-2000:2*n+2000],2)<60, 'Review the audio edit point'
merged=base[:2*start]+insert[2*newstart:2*newstop]+base[2*stop:]
aligned={k:[] for k in old}
aft=' More than seven thousand'
def segment(a,lo,hi,correction):
    for name,values in a.items():
        part=values[lo:hi]
        if name!='characters':part=[v+correction*rate/sr for v in part]
        aligned[name].extend(part)
before=''.join(old['characters'])
middle=''.join(new['characters'])
segment(old,0,before.index('[brightly]'),0)
segment(new,middle.index('[conversationally]'),middle.index(aft),start-newstart)
segment(old,before.index(aft),None,delta)
body=''.join(aligned['characters'])
assert body==recording_scripts()[0][2]
# Constrain alignment of whitespace and the acting direction at the two edits.
starts=aligned['character_start_times_seconds']; ends=aligned['character_end_times_seconds']
for i in range(1,len(starts)):
    if starts[i]<ends[i-1]:
        assert ends[i-1]-starts[i]<.13
        starts[i]=ends[i-1]
        ends[i]=max(starts[i],ends[i])
assert all(0<=a<=b for a,b in zip(starts,ends)) and starts==sorted(starts)
out=folder/'paced.wav'
with wave.open(str(out),'wb') as w:
    w.setparams((1,2,sr,0,'NONE','not compressed'))
    w.writeframes(merged)
receipt={k:original[k] for k in ['model_id','voice_id','tempo_factor','tempo_multiplier']}
receipt.update(final_seconds=len(merged)/(sr*2),text_sha256=sha(body.encode()),output_sha256=sha(out.read_bytes()),
    method='Paced sources joined at silence after “talking” and before “More than seven thousand”',
    edit={'source':'source','pickup':'hallway','base_sample_range':[start,stop],'pickup_sample_range':[newstart,newstop],
          'additional_credits':take['billed_characters']})
(folder/'receipt.json').write_text(json.dumps(receipt,indent=2,ensure_ascii=False)+'\n')
(folder/'timing.json').write_text(json.dumps(aligned,ensure_ascii=False))
(folder/'paced.txt').write_text(body+'\n')
print(receipt['final_seconds'],len(body),'characters')
