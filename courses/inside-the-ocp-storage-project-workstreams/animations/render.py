"""Local render driver. Use Python 3, Pillow, Clang and FFmpeg."""
from pathlib import Path
import json,os,platform,math,subprocess as sp,struct,hashlib,tempfile,argparse,shutil
from PIL import Image,ImageFont,ImageDraw
here=Path(__file__).resolve().parent
timing=json.loads((here/'timing.json').read_text())
out=here/'out'
proof=here/'proof'
def make(work,args):
    clock=timing[args.scene]
    source=here/clock['source']
    font=ImageFont.truetype(os.environ['INTER_FONT'],180)
    font.set_variation_by_axes([24,600])
    labels=json.loads((source/'labels.json').read_text())
    for path in (out,proof):path.mkdir(exist_ok=True)
    (work/'work').mkdir(exist_ok=True)
    with (work/'work/titles.bin').open('wb') as f:
        f.write(struct.pack('<i',len(labels)))
        for k,v in labels.items():
            im=Image.new('L',(int(font.getlength(v))+100,340))
            ImageDraw.Draw(im).text((20,20),v,fill=255,font=font)
            l,t,r,b=im.getbbox()
            im=im.crop((l-5,t-5,r+5,b+5))
            f.write(struct.pack('<i',len(k.encode()))+k.encode()+struct.pack('<ii',*im.size)+im.tobytes())
    beats=clock['beats']
    cuts=', '.join(str(u) for u in [beats[i-1] for i in clock['cuts']]+clock.get('cuts_seconds',[]))
    keys=['b','c','d','e'][:len(beats)-1]+['end']
    times=', '.join(f'{k}={v:.6f}' for k,v in zip(keys,beats))
    (work/'cue.h').write_text('namespace cue { constexpr int scene=%d; constexpr float %s; const vector<float> cuts={%s}; }'%(clock['scene'],times,cuts))
    target='-mcpu=native' if platform.machine().lower() in ('arm64','aarch64') else '-march=native'
    flags=['-O1','-g','-fsanitize=address,undefined'] if args.sanitize else ['-O3']
    sp.run(['clang++','-std=c++17',*flags,'-ffast-math',target,'-pthread','-Wno-narrowing','-I',str(work),'-I',str(source),'-I',str(here/'common'),str(source/'film.cpp'),'-o','film'],cwd=work,check=True)
    if args.preview:
        times=args.preview
        sp.run(['./film',str(args.width),'preview',*times],check=True,cwd=work)
        sheet=Image.new('RGB',(1440,((len(times)+2)//3)*300),'#111827')
        for i,t in enumerate(times):
            x,y=i%3*480,i//3*300
            picture=Image.open(work/f'work/p{t}.ppm')
            picture.save(proof/f'{args.scene}-{t}.jpg',quality=94,subsampling=0)
            sheet.paste(picture.resize((480,270),Image.Resampling.LANCZOS),(x,y))
            ImageDraw.Draw(sheet).text((x+10,y+274),t,fill='#a2ccfa')
        sheet.save(proof/f'{args.scene}.jpg',quality=94)
        return
    if args.audio:
        audio=Path(args.audio)/clock['narration']
        if hashlib.sha256(audio.read_bytes()).hexdigest()!=clock['wav_sha256']:raise ValueError('WAV changed. Check and update the measured phrases in timing.json')
    ff=os.getenv('FF') or shutil.which('ffmpeg')
    if not ff:
        import imageio_ffmpeg
        ff=imageio_ffmpeg.get_ffmpeg_exe()
    fps=30
    width=args.render_width
    frames=round(beats[-1]*fps)
    final=out/f'{args.scene}.mp4'
    with sp.Popen(['./film',str(width),'0',str(frames),str(fps),str(args.workers),'1'],stdout=sp.PIPE,cwd=work) as f:
        sp.run([ff,'-hide_banner','-v','error','-y','-nostdin','-f','rawvideo','-pix_fmt','rgb24','-s',f'{width}x{width*9//16}','-framerate',str(fps),'-i','-','-an','-filter_threads','1','-vf','scale=1920:1080:flags=lanczos+accurate_rnd:out_color_matrix=bt709:out_range=tv,format=yuv420p','-c:v','libx264','-threads','3','-crf','17','-preset','fast','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(work/'movie.mp4')],stdin=f.stdout,check=True)
        if f.wait():raise RuntimeError('render')
    sp.run([ff,'-v','error','-y','-ss',str(clock['poster']),'-i',str(work/'movie.mp4'),'-frames:v','1','-q:v','2',str(work/'poster.jpg')],check=True)
    (work/'movie.mp4').replace(final)
    (work/'poster.jpg').replace(final.with_suffix('.jpg'))
parser=argparse.ArgumentParser()
parser.add_argument('scene',choices=tuple(timing))
parser.add_argument('--preview',nargs='+')
parser.add_argument('--width',type=int,default=1280)
parser.add_argument('--workers',type=int,default=6)
parser.add_argument('--audio',help='Optional course audio root or companion voice directory to check the input WAV hash')
parser.add_argument('--render-width',type=int,default=2400)
parser.add_argument('--sanitize',action='store_true',help='Use Clang runtime diagnostics')
args=parser.parse_args()
if not os.getenv('INTER_FONT'):parser.error('Set INTER_FONT to the Inter variable font file.')
if not 1<=args.workers<=32:parser.error('Choose 1 to 32 workers.')
if any(w%16 or not 320<=w<=7680 for w in (args.width,args.render_width)):parser.error('Choose a width from 320 to 7680 in multiples of 16.')
if args.preview:
    try:
        if any(not math.isfinite(float(t)) or float(t)<0 for t in args.preview):raise ValueError()
    except ValueError:parser.error('Preview times must be nonnegative seconds.')
with tempfile.TemporaryDirectory(prefix='render-',dir=here) as w:make(Path(w),args)
