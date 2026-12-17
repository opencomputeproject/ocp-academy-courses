"""M2S11 • Original scene for the Academy First Snow software renderer."""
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
LABELS = {}
groups = [
(56,625,{"same":"Cooling capacity"}),
(30,670,{'example':'ROOM CUTAWAY','compare':'SAME EQUIPMENT','coil':'COIL CUTAWAY','out':'HEAT REJECTION'}),
(62,615,{'room':'Room airflow','absorb':'Heat pickup','return':'Warm return','cool':'Cooling coil','outside':'Outdoors','mix':'Open aisle','sealed':'Hot aisle','contained':'contained','none':'unchanged','check':'Verify','reverse':'Exhaust','back':'circulates back'}),
(41,550,{'supply':'Cool supply','exhaust':'Warm exhaust','sends':'Cool air returns','returns':'to the equipment.','heat':'Heat transfer','input':'Equipment inlets','equipment':'IT equipment','system':'Connected system','reentry':'Recirculation','crac':'CRAC','crah':'CRAH','refrigerant':'Refrigerant','water':'Chilled water','verify':'Check','count1':'Inlet conditions','count2':'Airflow','count3':'Cooling controls','to':'Heat moves into','intake':'Air enters the front.','exits':'It exits at the rear.','rises':'Warm air rises','top':'to the return.','roomAir':'Room air recirculates.','heatOut':'Heat moves outside.','trapped':'Exhaust reaches','inlet':'the front again.','guided':'Exhaust flows','upwards':'to the room unit.'}),
(34,610,{'unit':'CRAC or CRAH','rack':'IT rack','hot':'Hot aisle','front':'Inlet','rear':'Exhaust','source':'Warm air','bottom':'Cooled air','plant':'Outdoor unit','airflow':'Room air'})
]
for px,weight,rows in groups:
    for key,label in rows.items(): LABELS[key]=(label,px,weight)

def verify():
    if COURSE.exists():
        for kind,suffix in [('audio','wav'),('script','txt')]:
            p = COURSE/'audio/module2'/('slide_11_containment_effect.' + suffix)
            if hashlib.sha256(p.read_bytes()).hexdigest()!=TIMING[kind+'_sha256']:
                raise RuntimeError(f'Timing requires realignment for {p}')
        with wave.open(str(COURSE/'audio/module2/slide_11_containment_effect.wav')) as w:
            assert abs(w.getnframes()/w.getframerate()-TIMING['duration_seconds']) < .0001
    assert FPS == 30 and FRAMES == 1279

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
    ts=[0,4.65,7.9,11,14.9,17.6,21.2,24,28.99,31.36,34.9,38.9]
    subprocess.run(['./film','960','preview',*map(str,ts)],cwd=tmp,check=True)
    sheet=Image.new('RGB',(3*640,4*360))
    for i,t in enumerate(ts):
        img=Image.open(tmp/f'work/p{t}.ppm')
        sheet.paste(img.resize((640,360),Image.Resampling.LANCZOS),(i%3*640,i//3*360))
    sheet.save(tmp/'shots.jpg',quality=93)
    subprocess.run(['./film','1920','preview','38.9'],cwd=tmp,check=True)
    Image.open(tmp/'work/p38.9.ppm').save(tmp/'inspect.jpg',quality=95)

def movie(tmp):
    ff=imageio_ffmpeg.get_ffmpeg_exe()
    out=tmp/'M2S11.mp4'
    render=subprocess.Popen(['./film','2304','0',str(FRAMES),str(FPS),os.environ.get('FILM_WORKERS','4'),'1'],cwd=tmp,stdout=subprocess.PIPE)
    subprocess.run([ff,'-loglevel','error','-nostdin','-y','-f','rawvideo','-pix_fmt','rgb24','-s','2304x1296','-framerate',str(FPS),'-i','-','-vf','scale=1920:1080:out_color_matrix=bt709:flags=lanczos,format=yuv420p','-an','-c:v','libx264','-threads','3','-preset','fast','-crf','16','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(out)],stdin=render.stdout,check=True)
    render.stdout.close()
    if render.wait():raise RuntimeError('3D render failed')
    assert imageio_ffmpeg.count_frames_and_secs(str(out))[0]==FRAMES
    OUTPUT.mkdir(exist_ok=True)
    subprocess.run([ff,'-loglevel','error','-y','-ss','38.9','-i',str(out),'-frames:v','1','-q:v','2',str(OUTPUT/'M2S11.jpg')],check=True)
    shutil.copyfile(out,OUTPUT/out.name)

if __name__=='__main__':
    verify()
    if len(sys.argv)>1:
        tmp=Path(sys.argv[1]).resolve()
        tmp.mkdir(parents=True,exist_ok=True)
        build(tmp)
        preview(tmp)
    else:
        with tempfile.TemporaryDirectory(prefix='aisle-film-') as td:
            build(Path(td))
            movie(Path(td))
