"""Build the standalone 3D lesson film and two JPEG media files."""
import os, shutil, struct, subprocess, sys, tempfile, json
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
from labels import LABELS
from cues import verify, BASE, SPEECH
FONT = Path(os.environ.get('INTER_FONT',Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf'))
FF=os.getenv('FF',shutil.which('ffmpeg') or str(Path.home()/'Library/Python/3.9/lib/python/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1'))
TIMING=json.loads((BASE/'timing.json').read_text())
FPS=TIMING['fps']
FRAMES=round(TIMING['duration_seconds']*FPS)
if (SPEECH/'audio.wav').exists():verify(TIMING)

def build(tmp):
    for src in (BASE/'Engine').iterdir():
        if src.is_file(): shutil.copyfile(src,tmp/src.name)
    for n in ['sequence.h','overlay.h','motion.h']: shutil.copyfile(BASE/n,tmp/n)
    finish=tmp/'finish.h'
    finish.write_text(finish.read_text().replace('(post[j]+grain)*fade','post[j]*fade').replace(
        ' for(auto &el:text){',' overlay(*this);\n for(auto &el:text){'))
    # Clip subpixel samples along the top and left edges of each localized mask.
    finish.write_text(finish.read_text().replace('if(iy>=h-1)', 'if(iy<0||iy>=h-1)').replace(
        'if(ix>=w-1)','if(ix<0||ix>=w-1)'))
    film=tmp/'film.cpp'
    film.write_text(film.read_text().replace('#include "finish.h"', '#include "motion.h"\n#include "overlay.h"\n#include "finish.h"'))
    (tmp/'beats.h').write_text('\n'.join(f'constexpr float {key}_{k}={v[k]:.4f}f;'
      for key,v in TIMING['beats'].items() for k in ('start','end')))
    (tmp/'work').mkdir(exist_ok=True)
    with (tmp/'work/titles.bin').open('wb') as out:
        out.write(struct.pack('<i',len(LABELS)))
        for key,(label,px,weight) in LABELS.items():
            f=ImageFont.truetype(str(FONT),px*3)
            f.set_variation_by_axes([32,weight])
            b=f.getbbox(label)
            img=Image.new('L',(b[2]-b[0]+18,b[3]-b[1]+18))
            ImageDraw.Draw(img).text((9-b[0],9-b[1]),label,font=f,fill=255)
            out.write(struct.pack('<i',len(key))+key.encode()+struct.pack('<ii',*img.size)+img.tobytes())
    subprocess.run(['clang++','-std=c++17','-mcpu=native','-O3','-ffast-math','-Wno-narrowing','-pthread','film.cpp','-o','film'],check=True,cwd=tmp)
def preview(tmp):
    ts=[0,5.0,7.8,10.8,12.1,13.62,14.8,15.8,17.2,20.4,23.0,27.0]
    subprocess.run(['./film','1280','preview',*map(str,ts)],cwd=tmp,check=True)
    sheet=Image.new('RGB',(3*640,4*360))
    for i,t in enumerate(ts):
        img=Image.open(tmp/f'work/p{t}.ppm')
        sheet.paste(img.resize((640,360),Image.Resampling.LANCZOS),(i%3*640,i//3*360))
    sheet.save(tmp/'shots.jpg',quality=95)
    for t in [0,10.8,20.4]:
        subprocess.run(['./film','1920','preview',str(t)],cwd=tmp,check=True)
        Image.open(tmp/f'work/p{t}.ppm').save(tmp/f'inspect{t}.jpg',quality=96)
def movie(tmp):
    out=tmp/'M3S10.mp4'
    with subprocess.Popen(['./film','2560','0',str(FRAMES),str(FPS),'2','1'],cwd=tmp,stdout=subprocess.PIPE) as render:
        try:
            subprocess.run([FF,'-loglevel','error','-nostdin','-y','-f','rawvideo','-pix_fmt','rgb24',
                '-s','2560x1440','-framerate',str(FPS),'-i','-','-filter_threads','1',
                '-vf','scale=1920:1080:out_color_matrix=bt709:flags=lanczos,format=yuv420p',
                '-an','-c:v','libx264','-threads','1','-preset','fast','-crf','16',
                '-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709',
                '-movflags','+faststart',str(out)],stdin=render.stdout,check=True)
        finally:
            render.stdout.close()
        if render.wait():raise RuntimeError('3D render failed')
    from verify import validate
    validate(out,TIMING)
    for name in ('M3S10.mp4','M3S10.jpg','M3S13.jpg','validation.json','Filmstrip.jpg','text_inventory.json'):
        (tmp/name).replace(BASE/name)

if __name__=='__main__':
    with tempfile.TemporaryDirectory(prefix='.service-',dir=BASE) as td:
        tmp=Path(td)
        build(tmp)
        if '--preview' in sys.argv:
            preview(tmp)
            shutil.copyfile(tmp/'shots.jpg',BASE/'Preview.jpg')
        else:
            movie(tmp)
