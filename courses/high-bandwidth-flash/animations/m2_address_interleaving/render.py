"""Render the HBF picture master. Native C++ RGB frames, no browser recording or audio synthesis."""
import argparse, json, os, shutil, struct, subprocess, tempfile, wave
from pathlib import Path
from PIL import ImageFont

here = Path(__file__).resolve().parent
p = argparse.ArgumentParser()
p.add_argument("destination", type=Path, help="Use a separate working folder for the output and previews")
p.add_argument("--wav", type=Path, required=True)
p.add_argument("--frames", type=float, nargs="+", help="Proof selected cue times without encoding")
p.add_argument("--width", type=int, default=1920)
p.add_argument("--threads", type=int, default=3)
args = p.parse_args()
out = args.destination.resolve()
out.mkdir(parents=True, exist_ok=True)
with wave.open(str(args.wav)) as wav:
    duration = wav.getnframes() / wav.getframerate()
timeline = json.loads((here / 'timeline.json').read_text())
if abs(duration-timeline['duration']) > 0.001:
    raise ValueError('Retime the scenes to this performance before rendering.')
fps = timeline['fps']
frames = round(fps * duration)
ff = os.environ.get('FFMPEG_BIN') or shutil.which('ffmpeg')
font = ImageFont.truetype(os.environ.get('INTER_FONT', str(Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf')), 186)
font.set_variation_by_axes([32,586])
labels = json.loads((here/'labels.json').read_text())
with tempfile.TemporaryDirectory(prefix='hbf-render-') as scratch:
    work = Path(scratch)
    (work/'work').mkdir()
    cues = ''.join('constexpr float %s=%.6ff;\n'%(k,v) for k,v in timeline['cues'].items())
    (work/'cues.h').write_text("namespace cue {\n"+cues+"}\n")
    with (work/'work/titles.bin').open('wb') as stream:
        stream.write(struct.pack('<i',len(labels)))
        for key, text in labels.items():
            glyph = font.getmask(text, mode='L')
            stream.write(struct.pack('<i',len(key))+key.encode()+struct.pack('<ii',*glyph.size)+bytes(glyph))
    # Compile the shared engine with the local scene first in the include path.
    shared = here.parent/'m1_memory_wall'
    (work/'film.cpp').write_bytes((shared/'film.cpp').read_bytes())
    subprocess.run(['clang++','-I',str(work),'-I',str(here),'-I',str(shared),'-O3','-ffast-math','-mcpu=native','-pthread','-Wno-narrowing','-std=c++17',str(work/'film.cpp'),'-o','film'],cwd=work,check=True)
    width = args.width
    if not args.frames and width != 1920:
        raise ValueError('Use native 1080p for delivery')
    times = args.frames or [timeline['poster']]
    subprocess.run(['./film',str(width),'preview',*map(str,times)],cwd=work,check=True)
    for second in times:
        name = 'still-%s.png'%second if args.frames else 'm2_address_interleaving_poster.png'
        subprocess.run([ff,'-nostdin','-loglevel','error','-y','-i',str(work/'work'/('p%s.ppm'%second)),str(out/name)],check=True)
    if not args.frames:
        print(f'{frames} frames, {frames/fps:.4f} s',flush=True)
        enc = [ff,'-nostdin','-loglevel','error','-y','-f','rawvideo','-pixel_format','rgb24','-video_size','1920x1080','-framerate',str(fps),'-i','pipe:0','-an','-vf','scale=out_color_matrix=bt709:out_range=tv,format=yuv420p','-vcodec','libx264','-crf','14','-preset','fast','-g',str(fps),'-threads',str(args.threads),'-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(out/'m2_address_interleaving.mp4')]
        with subprocess.Popen(['./film','1920','0',str(frames),str(fps),str(args.threads),'1'],cwd=work,stdout=subprocess.PIPE) as proc:
            subprocess.run(enc,stdin=proc.stdout,check=True)
            if proc.wait(): raise RuntimeError('Film renderer failed')
