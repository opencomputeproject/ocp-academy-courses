"""Render editable native 3D teaching films. Silent RGB24 input at full resolution."""
import argparse, json, math, os, shutil, struct, subprocess, tempfile, wave
from pathlib import Path
from PIL import ImageFont, Image
here = Path(__file__).resolve().parent
p = argparse.ArgumentParser()
p.add_argument('film',choices=['m1_controller','m2_channels','m3_fleet'])
p.add_argument('--wav',type=Path)
p.add_argument('--frames',type=float,nargs='+',help='Proof cue times without encoding')
p.add_argument('--width',type=int,default=1920)
p.add_argument('--threads',type=int,default=7)
p.add_argument('--out',type=Path)
args=p.parse_args()
idx=int(args.film[1])
settings=json.loads((here/'timelines.json').read_text())[args.film]
labels=json.loads((here/'labels.json').read_text())[args.film]
out=args.out or here.parent/('authoring/film-qa' if args.frames else 'figures')
out=out.resolve()
out.mkdir(parents=True,exist_ok=True)
wavfile=args.wav or here.parent/settings['wav']
duration=settings['duration']
if wavfile.exists():
 with wave.open(str(wavfile)) as wav:
    if abs(duration - wav.getnframes()/wav.getframerate())>.001: raise ValueError('Retime the scenes to the new performance before rendering.')
fps=settings['fps']
frames=round(fps*duration)
ff=os.environ.get('FFMPEG_BIN') or shutil.which('ffmpeg')
if not ff:
 ff = subprocess.check_output(['python3','-c','import imageio_ffmpeg; print(imageio_ffmpeg.get_ffmpeg_exe())'],text=True).strip()
font=ImageFont.truetype(os.environ.get('INTER_FONT',str(Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf')),186)
font.set_variation_by_axes([32,586])
with tempfile.TemporaryDirectory(prefix='hw-mgmt-') as scratch:
    work=Path(scratch)
    (work/'work').mkdir()
    cues=''.join('constexpr float %s=%.6ff;\n'%(k,v) for k,v in settings['cues'].items())
    (work/'cues.h').write_text("namespace cue {\n"+cues+"}\n")
    with (work/'work/titles.bin').open('wb') as stream:
        stream.write(struct.pack('<i',len(labels)))
        for key, text in labels.items():
            glyph = font.getmask(text,mode='L')
            stream.write(struct.pack('<i',len(key))+key.encode()+struct.pack('<ii',*glyph.size)+bytes(glyph))
    subprocess.run(['clang++','-I',str(work),'-O3','-ffast-math','-mcpu=native','-pthread','-Wno-narrowing','-std=c++17',str(here/'film.cpp'),'-DFILM='+str(idx),'-o','film'],cwd=work,check=True)
    width=args.width
    if not args.frames and width!=1920: raise ValueError('Use native 1080p for delivery')
    times=args.frames or [settings['poster']]
    subprocess.run(['./film',str(width),'preview',*map(str,times)],cwd=work,check=True)
    for second in times:
        name=f'm{idx}-{second:06.2f}.png' if args.frames else args.film+'_poster.png'
        im=Image.open(work/'work'/('p%s.ppm'%second)); im.save(out/name)
    if not args.frames:
        print(f'{frames} frames, {frames/fps:.4f} s',flush=True)
        enc=[ff,'-nostdin','-loglevel','error','-y','-f','rawvideo','-pixel_format','rgb24','-video_size','1920x1080','-framerate',str(fps),'-i','pipe:0','-an','-vf','scale=out_color_matrix=bt709:out_range=tv,format=yuv420p','-vcodec','libx264','-crf',({1:'18',2:'15',3:'17'}[idx]),'-preset','medium','-g',str(fps),'-threads','4','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(out/(args.film+'.mp4'))]
        with subprocess.Popen(['./film','1920','0',str(frames),str(fps),str(args.threads),'1'],cwd=work,stdout=subprocess.PIPE) as proc:
            subprocess.run(enc,stdin=proc.stdout,check=True)
            if proc.wait(): raise RuntimeError('Film renderer failed')
