"""Build one uninterrupted opening and split the two original takes at the purchase example.
The player keeps the animated thank-you visible. The standalone review fades to black.
"""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import wave
import hashlib
import imageio_ffmpeg

here = Path(__file__).resolve().parent
root = here.parents[1]
cinema = here.parent / 'Cinema'
scenes = here.parent / 'Scenes'
course = root
audio = course / 'audio/module1'
target = here / 'work/OCP-Market-Impact-Opening.mp4'
ff = os.environ.get('FF') or imageio_ffmpeg.get_ffmpeg_exe()
cut = json.loads((here / 'cut.json').read_text())
fps = cut['fps']

def recording(number, name):
    return here.parent / 'Recordings' / f'slide_{number:02d}' / name

def info(number, name):
    return json.loads(recording(number,name+'.json').read_text())

first = round(info(1, 'receipt')['final_seconds'] * fps)
lead = cut['answer_lead_frames']
join = cut['join_slide_2_frame']
thanks = cut['thank_you_start_frame']
end = cut['thank_you_end_frame']
purchase = cut['purchase_frame']
fade = cut['fade_frames']
out_frames = first + lead + end

def read_take(n):
    source = recording(n, 'paced.wav')
    assert hashlib.sha256(source.read_bytes()).hexdigest() == info(n,'receipt')['output_sha256']
    with wave.open(str(source)) as w:
        assert w.getnchannels()==1 and w.getsampwidth()==2 and w.getframerate()==22050
        return w.readframes(w.getnframes())

def offset(frame):
    return round(22050*frame/fps)*2

def write_track(file, samples):
    with wave.open(str(file),'wb') as w:
        w.setparams((1,2,22050,0,'NONE','not compressed'))
        w.writeframes(samples)

def splice(tmp):
    one, two = read_take(1), read_take(2)
    # Pick the silence before the /p/ rather than relying on punctuation timing.
    aligned = info(2, 'timing')
    text = ''.join(aligned['characters'])
    next_phrase = aligned['character_start_times_seconds'][text.index('Picture a purchase')]/info(2,'receipt')['tempo_factor']
    assert 0 < next_phrase - purchase/fps < .2
    boundary = offset(purchase)
    assert max(abs(x) for x in memoryview(two[boundary-1100:boundary+1100]).cast('h')) < 100
    assert len(one) <= offset(first+lead)
    movie = one.ljust(offset(first+lead), b'\0') + two[:boundary]
    write_track(tmp/'slide_01.wav', movie.ljust(offset(out_frames), b'\0'))
    write_track(tmp/'slide_02.wav', two[boundary:])

def inventory():
    items = json.loads((here/'slide_01_labels.json').read_text())
    for item in json.loads((scenes/'community_labels.json').read_text()):
        item['at_seconds'] = round(item['at_seconds']+(first+lead)/fps, 5)
        items.append(item)
    items.sort(key=lambda i:i['at_seconds'])
    (here/'Delivery/opening_labels.json').write_text(json.dumps(items,indent=2,ensure_ascii=False)+'\n')

def verify(file,expected):
    crc = subprocess.check_output([ff,'-nostdin','-v','error','-i',str(file),'-map','0:v:0','-c:v','copy','-f','framecrc','-'])
    actual = sum(1 for row in crc.splitlines() if row.startswith(b'0,'))
    if actual != expected:
        raise RuntimeError(f'{file.name} has {actual} of {expected} required frames')

# The extra camera frames span a breath between the question and the technician's answer.
clock = f'format=yuv420p,setsar=1,settb=1/{fps},setpts=N'
from_rgb = f'scale=out_color_matrix=bt709:out_range=tv,{clock}'
filters = (
    f'[0:v]trim=end_frame={first},{clock}[v1];'
    f'[2:v]{from_rgb}[moving];'
    f'[1:v]trim=start_frame={join}:end_frame={thanks},{clock}[v2];'
    f'[3:v]{from_rgb}[outro];'
    f'[v1][moving][v2][outro]concat=n=4:v=1:a=0,settb=1/{fps},setpts=N,split=2[lesson][master];'
    f'[master]fade=out:start_frame={out_frames-fade}:nb_frames={fade-1}[preview]'
)
target.parent.mkdir(exist_ok=True)
with tempfile.TemporaryDirectory(prefix='opening-',dir=target.parent) as scratch:
    tmp = Path(scratch)
    splice(tmp)
    env = os.environ.copy()
    subprocess.run([sys.executable, '-B', str(cinema/'bridge.py'), str(tmp), '--exchange'], check=True)
    subprocess.run(['node', str(cinema/'motion.cjs'), '--ending', str(tmp/'end.rgba')], env=env, check=True)
    inputs = ['-i',str(here/'scene_01.mp4'),'-i',str(scenes/'community.mp4')]
    for pix, name, channels, length in [('rgb24','exchange.rgb',3,lead+join), ('rgba','end.rgba',4,end-thanks)]:
        file = tmp / name
        if file.stat().st_size != length * 1920 * 1080 * channels:
            raise RuntimeError(f'Incomplete frames in {file.name}')
        inputs += ['-f','rawvideo','-pixel_format',pix,'-video_size','1920x1080','-framerate',str(fps),'-i',str(file)]
    inputs += ['-i',str(tmp/'slide_01.wav')]
    common = ['-c:v','libx264','-threads','4','-r',str(fps),'-pix_fmt','yuv420p',
        '-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709',
        '-bsf:v','h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1','-movflags','+faststart']
    subprocess.run([ff,'-nostdin','-loglevel','error','-y',*inputs,'-filter_complex_threads','2',
        '-filter_complex',filters,'-map','[preview]','-map','4:a',*common,'-preset','fast','-crf','17',
        '-c:a','aac','-b:a','128k','-ar','48000','-ac','1',str(tmp/'preview.mp4'),
        '-map','[lesson]','-an',*common,'-preset','medium','-crf','21','-maxrate','9200k','-bufsize','14M',
        str(tmp/'scene_01.mp4')],check=True)
    for file in ['preview.mp4','scene_01.mp4']:
        verify(tmp/file,out_frames)
    verify(course/'figures/scene_02.mp4',round(info(2,'receipt')['final_seconds']*fps)-purchase)
    delivery=here/'Delivery'
    delivery.mkdir(exist_ok=True)
    subprocess.run([ff,'-nostdin','-loglevel','error','-y','-i',str(tmp/'scene_01.mp4'),'-i',str(tmp/'slide_01.wav'),
        '-c:v','copy','-c:a','aac','-b:a','128k','-ar','48000','-ac','1','-movflags','+faststart',str(tmp/'opening.mp4')],check=True)
    verify(tmp/'opening.mp4',out_frames)
    (tmp/'slide_01.wav').replace(delivery/'slide_01.wav')
    subprocess.run([ff,'-nostdin','-loglevel','error','-y','-i',str(delivery/'slide_01.wav'),
        '-b:a','96k','-ar','44100','-ac','1',str(delivery/'slide_01.mp3')],check=True)
    script=(here.parent/'Narration.md').read_text().split('## 00 · ',1)[1].split('\n\n',1)[1].split('\n## 01 · ',1)[0]
    (delivery/'slide_01.txt').write_text('# pronunciation: OCP, IDC, AMD and AI are spoken as letters.\n'+script.strip()+'\n')
    (tmp/'slide_02.wav').replace(audio/'slide_02.wav')
    (tmp/'scene_01.mp4').replace(delivery/'scene_01.mp4')
    (tmp/'opening.mp4').replace(course/'figures/opening.mp4')
    (tmp/'preview.mp4').replace(target)
    subprocess.run([ff,'-nostdin','-loglevel','error','-y','-i',str(course/'figures/opening.mp4'),
        '-frames:v','1',str(course/'figures/opening.png')],check=True)
    inventory()
print(f'{target.name}, {out_frames} frames, {out_frames/fps:.3f} s')
