"""Recover motion cues from measured slide narration. Reuse timing.json for standalone builds."""
from pathlib import Path
import json, hashlib, wave
BASE=Path(__file__).resolve().parent
SPEECH=BASE.parents[1]/'speech/M3S10'
def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()
def verify(timing):
    for k,n in [('audio','audio.wav'),('script','script.txt')]:
        if digest(SPEECH/n)!=timing[k+'_sha256']:
            raise ValueError('Realign the slide narration before rendering')
    with wave.open(str(SPEECH/'audio.wav')) as wav:
        assert abs(wav.getnframes()/wav.getframerate()-timing['duration_seconds'])<.00001

if __name__=='__main__':
    j=json.loads((SPEECH/'timing.json').read_text())
    verify(j)
    t={k:j[k] for k in ('duration_seconds','audio_sha256','script_sha256','cue_basis')}
    t.update(module=3,slide=10,fps=30,beats={},words=j['words'])
    def cue(name,a,b):
        w=t['words'][a:b+1]
        t['beats'][name]={'start':w[0]['start'],'end':w[-1]['end'],'phrase':' '.join(v['text'] for v in w)}
    cue('blue',14,30)
    cue('first',20,36)
    cue('blocked',37,39)
    cue('reset',40,45)
    cue('reroute',46,52)
    cue('second',53,60)
    cue('connected',61,66)
    cue('scope',67,78)
    cue('drawing',79,85)
    cue('routeCheck',86,89)
    cue('air',90,95)
    cue('finish',90,91) # Freeze as the final spoken check begins.
    t.update(poster_seconds=20.4,callback_seconds=10.8,final_hold_starts=t['beats']['finish']['end'])
    print(t['beats'])
    (BASE/'timing.json').write_text(json.dumps(t,indent=2)+'\n')
