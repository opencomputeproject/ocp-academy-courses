"""Decode the completed silent master and produce a review sheet and receipt."""
from pathlib import Path
import numpy as np
import subprocess as sp, re, json, hashlib, struct, os
from PIL import Image,ImageDraw,ImageFont,ImageChops,ImageStat
here=Path(__file__).resolve().parent
clock=json.loads((here/'timeline.json').read_text())
src=here.parents[2]/'audio/module2'
ff=os.getenv('FF',str(Path.home()/'Library/Python/3.9/lib/python/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1'))
font=ImageFont.truetype(os.getenv('INTER_FONT',str(Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf')),17)
file=here/'M2S7.mp4'
jpg=here/'M2S7.jpg'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
for suffix,kind in [('wav','audio'),('txt','script')]:
    assert sha(next(src.glob('slide_07*.'+suffix)))==clock[kind+'_sha256']
data=file.read_bytes()
assert data.index(b'moov')<data.index(b'mdat')
i=data.index(b'mdhd')
assert data[i+4]==0
rate,n=struct.unpack_from('>II',data,i+16)
sec=n/rate
dec=sp.run([ff,'-hide_banner','-xerror','-threads','1','-i',str(file),'-filter_threads','1','-f','null','-'],capture_output=True,check=True).stderr.decode()
header=dec.split('Stream mapping:')[0]
print(header)
assert '1920x1080' in header and '30 fps' in header and 'Video: h264' in header and 'yuv420p' in header and 'bt709' in header
assert 'Audio:' not in header and 'Subtitle:' not in header
cnt=int(re.findall('frame= *([0-9]+)',dec)[-1])
assert cnt==round(clock['duration_seconds']*30)
assert abs(sec-cnt/30)<1e-6 and abs(sec-clock['duration_seconds'])<.5/30
assert Image.open(jpg).size==(1920,1080)
def frame(t):
    buf=sp.check_output([ff,'-v','error','-ss',str(t),'-threads','1','-i',str(file),'-frames:v','1','-filter_threads','1','-vf','scale=480:270:flags=lanczos','-pix_fmt','rgb24','-f','rawvideo','-'])
    return Image.frombytes('RGB',(480,270),buf)
def diff(a,b):
    return round(sum(ImageStat.Stat(ImageChops.difference(a,b)).mean)/3,4)
end=frame(sec-.066)
delta=diff(frame(clock['final_hold_starts']+.1),end)
assert delta<.65
# Scan every decoded frame at quarter scale for clipped edge detail and a moving hold.
edge_max,hold_max=0,0.
with sp.Popen([ff,'-v','error','-threads','1','-i',str(file),'-filter_threads','1','-vf','scale=480:270:flags=area','-pix_fmt','gray','-f','rawvideo','-'],stdout=sp.PIPE) as movie:
    for index in range(cnt):
        pic=np.frombuffer(movie.stdout.read(480*270),dtype=np.uint8).reshape(270,480)
        edge_max=max(edge_max,int(pic[[0,-1],:].max()),int(pic[:,[0,-1]].max()))
        if index==int(clock['final_hold_starts']*30)+1: hold=pic.astype(np.int16)
        elif index>int(clock['final_hold_starts']*30)+1:
            hold_max=max(hold_max,float(np.abs(pic-hold).mean()))
    assert not movie.stdout.read(1) and movie.wait()==0
print('Edge max and hold change',edge_max,hold_max)
assert edge_max<100 and hold_max<.65
times=[0,6.5,11.35,14.21,17.81,19.65,24.8,27.47,30.1,32.3,35.4,40.48,43.2,49.63,55.07,59.1,63.6,68.8,75.4,85.4]
sheet=Image.new('RGB',(1920,300*5),'#101e2e')
draw=ImageDraw.Draw(sheet)
for i,t in enumerate(times):
    x=(i%4)*480
    y=(i//4)*300
    sheet.paste(frame(t),(x,y))
    draw.text((x+14,y+273),f'M2S7    /    {t:.2f} s',font=font,fill='#B2D8F6')
sheet.save(here/'filmstrip.jpg',quality=93)
result=dict(id='M2S7',seconds=sec,frames=cnt,fps=30,width=1920,height=1080,
  file_bytes=file.stat().st_size,sha256=sha(file),poster_sha256=sha(jpg),audio_seconds=clock['duration_seconds'],
  offset_seconds=round(sec-clock['duration_seconds'],6),audio_sha256=clock['audio_sha256'],script_sha256=clock['script_sha256'],
  final_hold_starts=clock['final_hold_starts'],final_hold_seconds=round(sec-clock['final_hold_starts'],4),
  final_hold_mean_difference_255=delta,codec='H.264 / BT.709 / 4:2:0',silent=True,faststart=True,
  fully_decoded=True,outermost_edge_peak_luma_255=edge_max,maximum_hold_luma_delta_255=round(hold_max,4),filmstrip_times=times)
print(result)
(here/'verification.json').write_text(json.dumps(result,indent=2)+'\n')
