"""M3S9 • Original scene for the Academy First Snow software renderer."""
from pathlib import Path
import hashlib, json, os, shutil, struct, subprocess, sys, tempfile, wave
from PIL import Image, ImageDraw, ImageFont
import imageio_ffmpeg

BASE = Path(__file__).resolve().parent
OUTPUT = BASE.parents[1]/'Media'
COURSE = BASE.parents[2]
TIMING = json.loads((BASE/'timing.json').read_text())
FONT = Path(os.environ.get('INTER_FONT',Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf'))
FPS = TIMING['fps']
FRAMES = round(TIMING['duration_seconds']*FPS)
LABELS = {
 'eg': ('ILLUSTRATIVE EXAMPLE',28,670),
 'head': ('Capacity in use',68,615),
 'done': ('Cooling at capacity',68,615),
 'space': ('Rack space',41,525), 'power': ('Power',41,525),
 'cooling': ('Cooling',41,525), 'network': ('Network traffic',36,475),
 'two': ('2 of 8 positions occupied',39,550),
 'three': ('3 of 8 positions occupied',39,550),
 'four': ('4 of 8 positions still free',39,550),
 'hold': ('Installation on hold',43,635),
 **{f'v{i}':(f'{i}%',47,660) for i in range(101)}
}

def verify():
    if COURSE.exists():
        for kind,suffix in [('audio','wav'),('script','txt')]:
            p = COURSE/'audio/module3'/('slide_09_rack_budgets.' + suffix)
            if hashlib.sha256(p.read_bytes()).hexdigest()!=TIMING[kind+'_sha256']:
                raise RuntimeError(f'Timing requires realignment for {p}')
        with wave.open(str(COURSE/'audio/module3/slide_09_rack_budgets.wav')) as w:
            assert abs(w.getnframes()/w.getframerate()-TIMING['duration_seconds']) < .0001
    assert FPS == 30 and FRAMES == 679

def build(tmp):
    for src in (BASE/'Engine').iterdir():
        if src.is_file(): shutil.copyfile(src,tmp/src.name)
    for n in ['sequence.h','overlay.h']: shutil.copyfile(BASE/n,tmp/n)
    finish=tmp/'finish.h'
    finish.write_text(finish.read_text().replace('(post[j]+grain)*fade','post[j]*fade').replace(
        ' for(auto &el:text){',' overlay(*this);\n for(auto &el:text){'))
    film=tmp/'film.cpp'
    film.write_text(film.read_text().replace('#include "finish.h"', '#include "overlay.h"\n#include "finish.h"'))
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
    ts=[0,2.7,5.3,7.6,8.9,10.8,11.98,13.8,16,17.8,19.6,22.56]
    subprocess.run(['./film','960','preview',*map(str,ts)],cwd=tmp,check=True)
    sheet=Image.new('RGB',(3*640,4*360))
    for i,t in enumerate(ts):
        img=Image.open(tmp/f'work/p{t}.ppm')
        sheet.paste(img.resize((640,360),Image.Resampling.LANCZOS),(i%3*640,i//3*360))
    sheet.save(tmp/'shots.jpg',quality=93)
    subprocess.run(['./film','1920','preview','19.64'],cwd=tmp,check=True)
    Image.open(tmp/'work/p19.64.ppm').save(tmp/'inspect.jpg',quality=95)

def movie(tmp):
    ff=imageio_ffmpeg.get_ffmpeg_exe()
    out=tmp/'M3S9.mp4'
    render=subprocess.Popen(['./film','2560','0',str(FRAMES),str(FPS),os.environ.get('FILM_WORKERS','4'),'1'],cwd=tmp,stdout=subprocess.PIPE)
    subprocess.run([ff,'-loglevel','error','-nostdin','-y','-f','rawvideo','-pix_fmt','rgb24','-s','2560x1440','-framerate',str(FPS),'-i','-','-vf','scale=1920:1080:out_color_matrix=bt709:flags=lanczos,format=yuv420p','-an','-c:v','libx264','-threads','3','-preset','fast','-crf','16','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(out)],stdin=render.stdout,check=True)
    render.stdout.close()
    if render.wait():raise RuntimeError('3D render failed')
    assert imageio_ffmpeg.count_frames_and_secs(str(out))[0]==FRAMES
    OUTPUT.mkdir(exist_ok=True)
    subprocess.run([ff,'-loglevel','error','-y','-ss','19.64','-i',str(out),'-frames:v','1','-q:v','2',str(OUTPUT/'M3S9.jpg')],check=True)
    shutil.copyfile(out,OUTPUT/out.name)

if __name__=='__main__':
    verify()
    if len(sys.argv)>1:
        tmp=Path(sys.argv[1]).resolve()
        tmp.mkdir(parents=True,exist_ok=True)
        build(tmp)
        preview(tmp)
    else:
        with tempfile.TemporaryDirectory(prefix='rack-film-') as td:
            build(Path(td))
            movie(Path(td))
