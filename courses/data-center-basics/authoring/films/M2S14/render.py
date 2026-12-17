"""Build the silent heat-path proof from the Academy clock. No audio synthesis."""
from pathlib import Path
import json,os,sys,subprocess as sp,struct,hashlib,tempfile
from PIL import Image,ImageFont,ImageDraw
here=Path(__file__).resolve().parent
out=here.parents[1]/'Media'
clock=json.loads((here/'timeline.json').read_text())
src=here.parents[2]/'audio/module2'
for suffix,kind in [('wav','audio'),('txt','script')]:
    assert hashlib.sha256(next(src.glob('slide_14*.'+suffix)).read_bytes()).hexdigest()==clock[kind+'_sha256']
ff=os.getenv('FF',str(Path.home()/'Library/Python/3.9/lib/python/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1'))
font=ImageFont.truetype(os.getenv('INTER_FONT',str(Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf')),180)
font.set_variation_by_axes([24,600])
text=json.loads((here/'labels.json').read_text())
def make(work):
    (work/'work').mkdir(exist_ok=True)
    with (work/'work/titles.bin').open('wb') as f:
        f.write(struct.pack('<i',len(text)))
        for k,v in text.items():
            im=Image.new('L',(int(font.getlength(v))+100,340))
            ImageDraw.Draw(im).text((20,20),v,fill=255,font=font)
            l,t,r,b=im.getbbox()
            im=im.crop((l-5,t-5,r+5,b+5))
            f.write(struct.pack('<i',len(k))+k.encode()+struct.pack('<ii',*im.size)+im.tobytes())
    (work/'cue.h').write_text('namespace c {\n'+''.join('constexpr float %s=%.6ff;\n'%(('returning' if k=='return' else k),v['start'])for k,v in clock['beats'].items())+'}\n')
    sp.run(['clang++','-std=c++17','-O3','-ffast-math','-mcpu=native','-pthread','-Wno-narrowing','-I',str(work),str(here/'film.cpp'),'-o','film'],cwd=work,check=True)
    if len(sys.argv)>1:
        times=sys.argv[1:]
        sp.run(['./film','960','preview',*times],check=True,cwd=work)
        sheet=Image.new('RGB',(1440,((len(times)+2)//3)*288),'#111827')
        for i,t in enumerate(times):
            x,y=i%3*480,i//3*288
            sheet.paste(Image.open(work/f'work/p{t}.ppm').resize((480,270),Image.Resampling.LANCZOS),(x,y))
            ImageDraw.Draw(sheet).text((x+10,y+270),t,fill='#a2ccfa')
        sheet.save(here.parents[1]/'qa/m2-review.jpg',quality=93)
        return
    fps=30
    w=2304
    frames=round(clock['duration_seconds']*fps)
    with sp.Popen(['./film',str(w),'0',str(frames),str(fps),'4','1'],stdout=sp.PIPE,cwd=work) as f:
        sp.run([ff,'-hide_banner','-v','error','-y','-nostdin','-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{w*9//16}','-framerate',str(fps),'-i','-','-an','-vf','scale=1920:1080:flags=lanczos+accurate_rnd:out_color_matrix=bt709:out_range=tv,format=yuv420p','-c:v','libx264','-threads','3','-crf','17','-preset','fast','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(out/'M2S14.mp4')],stdin=f.stdout,check=True)
        if f.wait():raise RuntimeError('render')
    sp.run([ff,'-v','error','-y','-ss','15.5','-i',str(out/'M2S14.mp4'),'-frames:v','1','-q:v','2',str(out/'M2S14.jpg')],check=True)
with tempfile.TemporaryDirectory(prefix='heat-study-') as w:make(Path(w))
