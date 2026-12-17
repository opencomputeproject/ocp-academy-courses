"""Build the M1S9 English proof from script-matched sentence boundaries.

Run python3 render.py for the MP4 and poster. Use --sheet <JPEG> for previews.
"""
from pathlib import Path
import argparse, hashlib, json, os, struct, subprocess, tempfile, wave
from PIL import Image, ImageDraw, ImageFont


HERE=Path(__file__).resolve().parent
MEDIA=HERE
FONT=Path(os.environ.get('INTER_FONT',Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf'))
FF=os.environ.get('FF',str(Path.home()/'Library/Python/3.9/lib/python/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1'))
timing=json.loads((HERE/'timing.en.json').read_text())
fps=timing['fps']
frames=int(fps*timing['duration_seconds']+.9999)
copy=json.loads((HERE/'strings.en.json').read_text())
def compile_renderer(work):
    anchors=timing['anchors']
    (work/'retime.h').write_text("inline float pace(float t){ float pts[][2]={"+",".join("{%.6ff,%.6ff}"%(a,b)for a,b in anchors)+"}; for(int i=1;i<sizeof(pts)/sizeof(pts[0]);i++){if(t<=pts[i][0])return pts[i-1][1]+(pts[i][1]-pts[i-1][1])*(t-pts[i-1][0])/(pts[i][0]-pts[i-1][0]);}return pts[sizeof(pts)/sizeof(pts[0])-1][1];}")
    cues={k:v['start'] for k,v in timing['beats'].items()}
    cues['stopFrame']=timing['final_hold_starts']
    (work/'cues.h').write_text('namespace clocked {\n'+''.join(f'constexpr float {k}={v:.4f}f;\n' for k,v in cues.items())+'}\n')
    (work/'work').mkdir(exist_ok=True)
    with (work/'work'/'titles.bin').open('wb') as f:
        f.write(struct.pack('<i',len(copy)))
        for key,label in copy.items():
            font=ImageFont.truetype(str(FONT),220)
            font.set_variation_by_axes([32,615 if key not in ['resources','when','criteria'] else 505])
            im=Image.new('L',(int(font.getlength(label))+96,380))
            ImageDraw.Draw(im).text((34,36),label,fill=255,font=font)
            a,b,c,d=im.getbbox()
            if key.startswith('kind') or key in ('straight', 'tilted', 'training', 'inference', 'power', 'heat', 'energy'):
                a0,b,c0,d=ImageDraw.Draw(im).textbbox((34,36),'Regional Enterprise Telecom Industrial',font=font)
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
    movie=work/'M1S9.mp4'
    cmd=['./film','1920','0',str(frames),str(fps),str(threads),'1']
    encoder=[FF,'-y','-nostdin','-v','error','-f','rawvideo','-pix_fmt','rgb24','-s','1920x1080','-framerate',str(fps),'-i','-','-an','-vf','scale=out_color_matrix=bt709:out_range=tv,format=yuv420p','-c:v','libx264','-crf','18','-threads','2','-preset','fast','-g',str(2*fps),'-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(movie)]
    with subprocess.Popen(cmd,cwd=work,stdout=subprocess.PIPE) as src:
        subprocess.run(encoder,stdin=src.stdout,check=True)
        if src.wait():raise RuntimeError('Renderer failed')
    subprocess.run([FF,'-v','error','-nostdin','-y','-ss','4.52','-i',str(movie),'-frames:v','1','-q:v','2',str(MEDIA/'M1S9.jpg')],check=True)
    (MEDIA/'M1S9.mp4').write_bytes(movie.read_bytes())
if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('--sheet',type=Path)
    ap.add_argument('--times',nargs='+')
    ap.add_argument('--threads',type=int,default=4)
    args=ap.parse_args()
    wav=HERE.parents[1]/'speech'/'M1S9'/'audio.wav'
    if wav.exists():
        assert hashlib.sha256(wav.read_bytes()).hexdigest()==timing['audio_sha256']
        with wave.open(str(wav)) as w: assert abs(w.getnframes()/w.getframerate()*fps-frames)<1
    with tempfile.TemporaryDirectory(prefix='dc-factory-') as base:
        work=Path(base)
        compile_renderer(work)
        if args.sheet:sheet(work,args.sheet,args.times or [0,2.9,4.4,7.8,10.7,12.8,15.1,17.5,19.4,20.8,21.9,23.2,24.7,26.6,28.5,30.9,33.6,35.7,37.2,39.3,40.8,42.7,44.4])
        else:movie(work,args.threads)
