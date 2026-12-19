"""Render the HBF picture master. Native C++ RGB frames, no browser recording or audio synthesis."""
import argparse, json, os, shutil, struct, subprocess, tempfile, wave
from pathlib import Path
from PIL import ImageFont

here = Path(__file__).resolve().parent
p = argparse.ArgumentParser()
p.add_argument("destination", type=Path, help="Use a separate working folder for the output and previews")
p.add_argument("--wav", type=Path, help="Final paced master; required for encoding")
p.add_argument("--frames", type=float, nargs="+", help="Proof selected cue times without encoding")
p.add_argument("--width", type=int, default=1920)
p.add_argument("--threads", type=int, default=3)
args = p.parse_args()
out = args.destination.resolve()
out.mkdir(parents=True, exist_ok=True)
shared = here.parent / "m1_memory_wall"
timeline = json.loads((here / 'timeline.json').read_text())
duration = timeline['duration']
if args.wav:
    with wave.open(str(args.wav)) as wav:
        measured = wav.getnframes() / wav.getframerate()
    if abs(measured-duration) > 0.001:
        raise ValueError('Retime the scenes to this performance before rendering.')
elif not args.frames:
    p.error('Verify duration with --wav before encoding.')
fps = timeline['fps']
frames = round(fps * duration)
ff = os.environ.get('FFMPEG_BIN') or shutil.which('ffmpeg')
font = ImageFont.truetype(os.environ.get('INTER_FONT', str(Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf')), 186)
font.set_variation_by_axes([32,586])
korean = ImageFont.truetype(os.environ.get('KOREAN_FONT', '/System/Library/Fonts/AppleSDGothicNeo.ttc'),
                              186, index=int(os.environ.get('KOREAN_FONT_INDEX', '4')))
labels = json.loads((here/'labels.json').read_text())
with tempfile.TemporaryDirectory(prefix='m3-render-', dir=out) as scratch:
    work = Path(scratch)
    (work/'work').mkdir()
    cues = ''.join('constexpr float %s=%.6ff;\n'%(k,v) for k,v in timeline['cues'].items())
    # Camera paths, geometry, highlights and captions share one scene clock.
    points = timeline['clock']  # seconds: [Korean performance, original scene]
    if not all(a[0]<b[0] and a[1]<b[1] for a,b in zip(points, points[1:])):
        raise ValueError('Scene time must progress strictly forward')
    ramp = 'inline float sceneTime(float t) {\n'
    for (a,x),(b,y) in zip(points,points[1:]):
        ramp += 'if (t <= %.7ff) return %.7ff + (t-%.7ff)*%.7ff;\n' % (b,x,a,(y-x)/(b-a))
    ramp += 'return %.7ff; }\n' % points[-1][1]
    (work/'cues.h').write_text("namespace cue {\n"+cues+ramp+"}\n")
    with (work/'work/titles.bin').open('wb') as stream:
        stream.write(struct.pack('<i',len(labels)))
        for key, text in labels.items():
            face = korean if any('가' <= c <= '힣' for c in text) else font
            glyph = face.getmask(text, mode='L')
            stream.write(struct.pack('<i',len(key))+key.encode()+struct.pack('<ii',*glyph.size)+bytes(glyph))
    # Resolve scene.h in this film and the renderer internals in the shared directory.
    source = (shared/'film.cpp').read_bytes()
    subprocess.run(['clang++','-x','c++','-I',str(work),'-I',str(here),'-I',str(shared),'-O3','-ffast-math','-mcpu=native','-pthread','-Wno-narrowing','-std=c++17','-','-o','film'],input=source,cwd=work,check=True)
    width = args.width
    if not args.frames and width != 1920:
        raise ValueError('Use native 1080p for delivery')
    times = args.frames or [timeline['poster']]
    subprocess.run(['./film',str(width),'preview',*map(str,times)],cwd=work,check=True)
    for second in times:
        name = 'still-%s.png'%second if args.frames else 'm3_serving_patterns_poster.png'
        subprocess.run([ff,'-nostdin','-loglevel','error','-y','-i',str(work/'work'/('p%s.ppm'%second)),str(out/name)],check=True)
    if not args.frames:
        print(f'{frames} frames, {frames/fps:.4f} s',flush=True)
        enc = [ff,'-nostdin','-loglevel','error','-y','-f','rawvideo','-pixel_format','rgb24','-video_size','1920x1080','-framerate',str(fps),'-i','pipe:0','-an','-vf','scale=out_color_matrix=bt709:out_range=tv,format=yuv420p','-vcodec','libx264','-crf','16','-preset','medium','-x264-params',timeline['zones'],'-g',str(fps),'-threads',str(args.threads),'-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(out/'m3_serving_patterns.mp4')]
        with subprocess.Popen(['./film','1920','0',str(frames),str(fps),str(args.threads),'1'],cwd=work,stdout=subprocess.PIPE) as proc:
            subprocess.run(enc,stdin=proc.stdout,check=True)
            if proc.wait(): raise RuntimeError('Film renderer failed')
