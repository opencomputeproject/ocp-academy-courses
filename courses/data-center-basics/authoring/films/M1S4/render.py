"""Build the M1S4 English proof from the final spoken phrase markers.

Run python3 render.py for the MP4 and poster. Use --sheet <JPEG> for previews.
"""
from pathlib import Path
import argparse, hashlib, json, os, struct, subprocess, tempfile, wave
from PIL import Image, ImageDraw, ImageFont
import imageio_ffmpeg

HERE=Path(__file__).resolve().parent
MEDIA=HERE.parents[1]/'Media'
FONT=Path(os.environ.get('INTER_FONT',Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf'))
FF=os.environ.get('FF',imageio_ffmpeg.get_ffmpeg_exe())
timing=json.loads((HERE/'timeline.json').read_text())
fps=timing['fps']
frames=round(fps*timing['duration_seconds'])
copy=json.loads((HERE/'labels.json').read_text())
def compile_renderer(work):
    pairs=','.join('{%.5ff, %.5ff}'%(a,b) for a,b in timing['anchors'])
    (work/'cues.h').write_text('inline float fromVoice(float now){const float pairs[][2]={'+pairs+'}; for(unsigned n=1;n<sizeof(pairs)/sizeof(pairs[0]);n++){ if(now<=pairs[n][0])return m(pairs[n-1][1],pairs[n][1],sat((now-pairs[n-1][0])/(pairs[n][0]-pairs[n-1][0]))); }return pairs[sizeof(pairs)/sizeof(pairs[0])-1][1];}\n')
    (work/'work').mkdir(exist_ok=True)
    with (work/'work'/'titles.bin').open('wb') as f:
        f.write(struct.pack('<i',len(copy)))
        for key,label in copy.items():
            font=ImageFont.truetype(str(FONT),220)
            font.set_variation_by_axes([32,570 if key not in ['use','held','receipt'] else 505])
            im=Image.new('L',(int(font.getlength(label))+96,380))
            ImageDraw.Draw(im).text((34,36),label,fill=255,font=font)
            a,b,c,d=im.getbbox()
            if key.startswith('node'):
                a0,b,c0,d=ImageDraw.Draw(im).textbbox((34,36),'Laptop Switch Server Storage',font=font)
            im=im.crop((a-6,b-6,c+6,d+6))
            f.write(struct.pack('<i',len(key))+key.encode()+struct.pack('<ii',*im.size)+im.tobytes())
    subprocess.run(['clang++','-I',str(work),'-O3','-ffast-math','-mcpu=native','-std=c++17','-pthread','-Wno-narrowing',str(HERE/'film.cpp'),'-o','film'],cwd=work,check=True)
def sheet(work,path,times):
    times=[str(i) for i in times]
    subprocess.run(['./film','832','preview',*times],cwd=work,check=True,stderr=subprocess.DEVNULL)
    grid=Image.new('RGB',(480*3,((len(times)+2)//3)*288))
    for i,t in enumerate(times):
        x=(i%3)*480;y=(i//3)*288
        with Image.open(work/'work'/f'p{t}.ppm') as im: grid.paste(im.resize((480,270),Image.Resampling.LANCZOS),(x,y))
        ImageDraw.Draw(grid).text((x+6,y+271),t,fill='white')
    grid.save(path,quality=94,subsampling=0)
def movie(work,threads):
    MEDIA.mkdir(exist_ok=True)
    movie=work/'M1S4.mp4'
    cmd=['./film','1920','0',str(frames),str(fps),str(threads),'1']
    encoder=[FF,'-y','-nostdin','-v','error','-f','rawvideo','-pix_fmt','rgb24','-s','1920x1080','-framerate',str(fps),'-i','-','-an','-vf','scale=out_color_matrix=bt709:out_range=tv,format=yuv420p','-c:v','libx264','-crf','17','-threads','3','-preset','fast','-g',str(2*fps),'-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(movie)]
    with subprocess.Popen(cmd,cwd=work,stdout=subprocess.PIPE) as src:
        subprocess.run(encoder,stdin=src.stdout,check=True)
        if src.wait():raise RuntimeError('Renderer failed')
    subprocess.run([FF,'-v','error','-nostdin','-y','-ss',str(timing['final_hold_starts']+.18),'-i',str(movie),'-frames:v','1','-q:v','2',str(MEDIA/'M1S4.jpg')],check=True)
    (MEDIA/'M1S4.mp4').write_bytes(movie.read_bytes())
if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('--sheet',type=Path)
    ap.add_argument('--times',nargs='+')
    ap.add_argument('--threads',type=int,default=4)
    args=ap.parse_args()
    wav=HERE.parents[2]/'audio/module1/slide_04_service_journey.wav'
    if wav.exists():
        assert hashlib.sha256(wav.read_bytes()).hexdigest()==timing['audio_sha256']
        with wave.open(str(wav)) as w: assert round(w.getnframes()/w.getframerate()*fps)==frames
    with tempfile.TemporaryDirectory(prefix='dc-placement-') as base:
        work=Path(base)
        compile_renderer(work)
        if args.sheet:sheet(work,args.sheet,args.times or [0,1.6,3.5,4.7,5.5,6.35,7.7,8.54,9.46,10.53,11.83,13.35,14.64,16.56,17.84,19.06,20.8,22.2,23.86,25.76,29.5])
        else:movie(work,args.threads)
