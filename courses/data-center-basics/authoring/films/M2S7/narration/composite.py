"""Assemble the M2S7 narration from PCM sources, cutting only at quiet boundaries."""
from pathlib import Path
import hashlib,json,wave,numpy as np
src=Path(__file__).resolve().parent
read=lambda p:json.loads(p.read_text())
save=lambda p,v:p.write_text(json.dumps(v,indent=2,ensure_ascii=False)+'\n')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def samples(p):
 with wave.open(str(p))as w:
  assert (w.getnchannels(),w.getsampwidth(),w.getframerate())==(1,2,22050)
  return np.frombuffer(w.readframes(w.getnframes()),dtype='<i2')
def write(p,x):
 with wave.open(str(p),'wb')as w:
  w.setparams((1,2,22050,0,'NONE','not compressed'));w.writeframes(x.astype('<i2').tobytes())
def cut(file,original,insert,raw,body,audio,script):
 rate=22050;cut1=round(58.18*rate);cut2=round(63.83*rate);gap=round(.32*rate)
 old=samples(file);voice=samples(insert)
 assert len(voice)==414540 and len(old)==1612845
 for n in [cut1,cut2]:
  assert np.max(abs(old[n-140:n+140]))<18
 y=np.concatenate([old[:cut1],voice,np.zeros(gap,dtype='<i2'),old[cut2:]])
 write(audio,y)
 oldtext=original.read_text();start=oldtext.index("Conventional A C-fed");end=oldtext.index("Both architectures")
 full=oldtext[:start].rstrip()+'\n\n'+body.read_text().strip()+'\n\n'+oldtext[end:]
 script.write_text(full)
 shift=(len(y)-len(old))/rate
 meta=read(raw);al=meta.get('alignment') or meta['normalized_alignment']
 import re
 ws=[dict(text=m[0],start=round(cut1/rate+al['character_start_times_seconds'][m.start()],4),end=round(cut1/rate+min(len(voice)/rate,al['character_end_times_seconds'][m.end()-1]),4)) for m in re.finditer(r'\S+',''.join(al['characters']))]
 assert len(ws)==50
 save(audio.parent/'edit.json',dict(model_id='eleven_v4',voice='Leo',scope='M2S7 only. New middle passage at native speed. The original opening and closing are sample-identical.',source_audio_sha256=sha(file),source_script_sha256=sha(original),insert_audio_sha256=sha(insert),insert_script_sha256=sha(body),audio_sha256=sha(audio),script_sha256=sha(script),duration_seconds=len(y)/rate,start=cut1/rate,end=(cut1+len(voice))/rate,old_resume=cut2/rate,new_resume=(cut1+len(voice)+gap)/rate,shift=shift,words=ws))
if __name__=='__main__':
 original=src/'prior';ins=src/'speech/M2S7';a=src/'rebuilt';a.mkdir(exist_ok=True);file=next(original.glob('slide_07*.wav'))
 cut(file,file.with_suffix('.txt'),ins/'native.wav',ins/'alignment.json',ins/'script.txt',a/file.name,a/file.with_suffix('.txt').name)
