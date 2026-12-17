"""Rebuild the monitoring film and its after-change callback on macOS."""
from pathlib import Path
import hashlib, json, os, shutil, struct, subprocess, sys, tempfile, wave, re
from PIL import Image, ImageDraw, ImageFont, ImageChops, ImageStat
import imageio_ffmpeg

BASE = Path(__file__).resolve().parent
FONT = Path(os.environ.get('INTER_FONT',Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf'))
CLOCK = json.loads((BASE/'timing.json').read_text())
FPS = 30
FRAMES = round(CLOCK['duration_seconds']*FPS)
FF = imageio_ffmpeg.get_ffmpeg_exe()
# Indices of cue words in the supplied English alignment. Recheck these indices
# if updating narration or translating. "callback" is a still-only scene.
STARTS = dict(equipment=13,power=14,cooling=16,look=17,rising=25,peak=42,
              questions=50,loadQ=54,airQ=58,confirm=69,jobCheck=75,airCheck=79,
              exhaust=83,crossed=88,agreement=89,question=102)
CUES = {k: CLOCK['words'][i]['start'] for k,i in STARTS.items()}
CUES['callback'] = FRAMES/FPS+1.
LOOKS = [0,4.4,6.95,8,11.4,13.5,16.9,18.76,22.1,24.6,26.65,27.81,29.88,32.9,37.35]
def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def verify():
    speech = BASE.parents[1]/'speech'/'M4S8'
    if (speech/'audio.wav').exists():
        for kind,suffix in [('audio','wav'),('script','txt')]:
            p = speech/(kind+'.'+suffix)
            if digest(p)!=CLOCK[kind+'_sha256']:
                raise RuntimeError(f'Timing requires realignment for {p}')
        with wave.open(str(speech/'audio.wav')) as wav:
            assert abs(wav.getnframes()/wav.getframerate()-CLOCK['duration_seconds']) < .0001
    assert abs(FRAMES/FPS-CLOCK['duration_seconds']) <= 1/(FPS*2)
    assert CUES['question'] < FRAMES/FPS - 1.5

def build(tmp):
    for src in (BASE/'Engine').iterdir():
        if src.is_file(): shutil.copyfile(src,tmp/src.name)
    for n in ['sequence.h','overlay.h']: shutil.copyfile(BASE/n,tmp/n)
    finish=tmp/'finish.h'
    text=finish.read_text().replace('(post[j]+grain)*fade','post[j]*fade').replace(
        ' for(auto &el:text){',' overlay(*this);\n for(auto &el:text){')
    text='\n'.join(line for line in text.splitlines() if 'if(t>48.f&&' not in line)
    # Use the first pixel within the sampled mask. A fractional origin at
    # smaller sizes otherwise reads the preceding row of an unrelated mask.
    text=text.replace("max(0,int(b))","max(0,int(ceilf(b)))").replace("max(0,int(a))","max(0,int(ceilf(a)))")
    finish.write_text(text)
    film=tmp/'film.cpp'
    film.write_text(film.read_text().replace('#include "finish.h"', '#include "overlay.h"\n#include "finish.h"'))
    (tmp/'beats.h').write_text('\n'.join(f'constexpr float {key}={v:.6f}f;' for key,v in CUES.items()))
    (tmp/'work').mkdir(exist_ok=True)
    labels = json.loads((BASE/'labels.json').read_text())
    labels.append([49,640,{'deg'+str(i):f'{i} °C' for i in range(21,30)}])
    with (tmp/'work/titles.bin').open('wb') as out:
        out.write(struct.pack('<i',sum(len(group[2]) for group in labels)))
        for px,weight,group in labels:
            f=ImageFont.truetype(str(FONT),px*3)
            f.set_variation_by_axes([32,weight])
            for key,label in group.items():
                b=f.getbbox(label)
                img=Image.new('L',(b[2]-b[0]+18,b[3]-b[1]+18))
                ImageDraw.Draw(img).text((9-b[0],9-b[1]),label,font=f,fill=255)
                out.write(struct.pack('<i',len(key))+key.encode()+struct.pack('<ii',*img.size)+img.tobytes())
    subprocess.run(['clang++','-std=c++17','-mcpu=native','-O3','-ffast-math','-Wno-narrowing','-pthread','film.cpp','-o','film'],check=True,cwd=tmp)

def sheet(images,out):
    sheet=Image.new('RGB',(4*548,4*308))
    for i,img in enumerate(images):
        sheet.paste(img.resize((548,308),Image.Resampling.LANCZOS),(i%4*548,i//4*308))
    sheet.save(out,quality=96,subsampling=0)

def still(tmp):
    t=str(round(CUES['callback']+.05,5))
    subprocess.run(['./film','3072','preview',t],cwd=tmp,check=True)
    Image.open(tmp/f'work/p{t}.ppm').resize((1920,1080),Image.Resampling.LANCZOS).save(BASE/'M4S19.jpg',quality=96,subsampling=0)

def preview(tmp):
    ts=LOOKS+[round(CUES['callback']+.05,5)]
    subprocess.run(['./film','1152','preview',*map(str,ts)],cwd=tmp,check=True)
    sheet([Image.open(tmp/f'work/p{t}.ppm') for t in ts],BASE/'preview.jpg')
    still(tmp)

def movie(tmp):
    out=tmp/'M4S8.mp4'
    # Two geometry workers and one video encoder. The final frame's pixels
    # are repeated for the remaining narration without re-rendering.
    end=int(CUES['question']*FPS)+2
    render=subprocess.Popen(['./film','2304','0',str(end),str(FPS),'2','1'],cwd=tmp,stdout=subprocess.PIPE)
    subprocess.run([FF,'-loglevel','error','-nostdin','-y','-f','rawvideo','-pix_fmt','rgb24','-s','2304x1296','-framerate',str(FPS),'-i','-','-filter_threads','1','-vf',f'scale=1920:1080:out_color_matrix=bt709:flags=lanczos,format=yuv420p,tpad=stop_mode=clone:stop={FRAMES-end}','-an','-c:v','libx264','-threads','1','-preset','fast','-crf','16','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(out)],stdin=render.stdout,check=True)
    render.stdout.close()
    if render.wait():raise RuntimeError('3D render failed')
    subprocess.run([FF,'-loglevel','error','-y','-threads','1','-ss',str(LOOKS[-1]),'-i',str(out),'-frames:v','1','-threads','1','-q:v','2',str(BASE/'M4S8.jpg')],check=True)
    shutil.copyfile(out,BASE/out.name)

def check_hold(out):
    # Read the last 2.5 seconds in display order, allowing only the tiny
    # differences caused by H.264 interframe reconstruction.
    first=int(CUES['question']*FPS)+1
    cmd=[FF,'-nostdin','-loglevel','error','-threads','1','-ss',f'{first/FPS:.8f}',
         '-i',str(out),'-filter_threads','1','-vf','scale=960:540:flags=area,format=gray',
         '-c:v','rawvideo','-threads','1','-f','rawvideo','-']
    proc=subprocess.Popen(cmd,stdout=subprocess.PIPE)
    mean=[]
    while True:
        data=proc.stdout.read(960*540)
        if not data:break
        assert len(data)==960*540
        im=Image.frombytes('L',(960,540),data)
        if not mean:ref=im
        mean.append(ImageStat.Stat(ImageChops.difference(im,ref)).mean[0])
    assert proc.wait()==0 and len(mean)==FRAMES-first, len(mean)
    assert max(mean)<.5, max(mean)
    return dict(first_frame_zero_based=first,frames=len(mean),max_mean_luma_difference=round(max(mean),5))

def review(tmp):
    out=BASE/'M4S8.mp4'
    atoms=[]
    with out.open('rb') as src:
        while True:
            h=src.read(8)
            if not h:break
            size,name=struct.unpack('>I4s',h)
            if size==1:size=struct.unpack('>Q',src.read(8))[0]-8
            assert size>=8
            atoms.append(name)
            src.seek(size-8,1)
    assert atoms.index(b'moov')<atoms.index(b'mdat')
    ff=[FF,'-nostdin','-hide_banner','-threads','1','-i',str(out),'-filter_threads','1','-f','null','-']
    log=subprocess.run(ff,check=True,stderr=subprocess.PIPE,text=True).stderr
    assert 'Audio:' not in log and 'Video: h264' in log and '1920x1080' in log and '30 fps' in log,log
    assert int(re.findall(r'frame= *([0-9]+)',log)[-1])==FRAMES
    hold=check_hold(out)
    chosen=[]
    for t in LOOKS:
        frame=tmp/f'{t}.png'
        subprocess.run([FF,'-loglevel','error','-threads','1','-ss',str(t),'-i',str(out),'-frames:v','1','-filter_threads','1','-threads','1',str(frame)],check=True)
        chosen.append(Image.open(frame))
    sheet(chosen+[Image.open(BASE/'M4S19.jpg')],BASE/'filmstrip.jpg')
    report=dict(width=1920,height=1080,fps=FPS,frames=FRAMES,codec='h264',faststart=True,audio_streams=0,
                duration=FRAMES/FPS,narration=CLOCK['duration_seconds'],error_seconds=FRAMES/FPS-CLOCK['duration_seconds'],
                hold_from=CUES['question'],decoded_hold=hold,cues=CUES,filmstrip_seconds=LOOKS+['M4S19'],
                sha256={n:digest(BASE/n) for n in ('M4S8.mp4','M4S8.jpg','M4S19.jpg','timing.json','filmstrip.jpg')})
    (BASE/'verification.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report,indent=2))

if __name__=='__main__':
    verify()
    mode=sys.argv[1] if len(sys.argv)>1 else 'full'
    assert mode in ('preview','still','full','review')
    with tempfile.TemporaryDirectory(prefix='.render-',dir=BASE) as td:
        tmp=Path(td)
        if mode!='review':build(tmp)
        if mode=='preview':preview(tmp)
        if mode in ('full','still'):still(tmp)
        if mode=='full':movie(tmp)
        if mode in ('full','review'):review(tmp)
