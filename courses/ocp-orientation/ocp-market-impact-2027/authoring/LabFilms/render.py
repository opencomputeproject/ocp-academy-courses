"""Render a teaching film with the opening's 3D renderer.

Run 'python3 render.py 6' for the full movie, or add one or more time offsets
in seconds for a preview sheet. The same commands support slides 7 and 9.
"""
import json
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from PIL import Image, ImageDraw, ImageFont
import imageio_ffmpeg

ROOT = Path(__file__).resolve().parent
OPENING = ROOT.parent / 'Opening'
FIGURES = ROOT.parent.parent / 'figures'
FF = os.getenv('FF', imageio_ffmpeg.get_ffmpeg_exe())
FPS = 24
FONT = Path(os.environ['INTER_FONT'])

def build(work, number, titles):
    # Share the same camera, models and geometry as the opening film.
    source = (OPENING / 'film.cpp').read_text()
    helpers = (OPENING / 'opening.h').read_text()
    helpers = helpers[helpers.index('const V leaf='):helpers.index('void campus(')]
    source = source.replace('#include "opening.h"', helpers + '\n#include "studio.h"\n#include "scene_%02d.h"' % number)
    (work/'scene.cpp').write_text(source)
    font = ImageFont.truetype(str(FONT), 192)
    font.set_variation_by_axes([32,600])
    with (work/'work'/'titles.bin').open('wb') as stream:
        stream.write(struct.pack('<i',len(titles)))
        for key,copy,at in titles:
            image = Image.new('L',(int(font.getlength(copy))+100,360))
            ImageDraw.Draw(image).text((30,25),copy,font=font,fill=255)
            l,t,r,b = image.getbbox()
            image = image.crop((l-4,t-5,r+4,b+5))
            stream.write(struct.pack('<i',len(key))+key.encode()+struct.pack('<ii',*image.size)+image.tobytes())
    subprocess.run(['clang++','-I',str(ROOT),'-I',str(OPENING),'-std=c++17','-ffast-math','-O3','-mcpu=native','-pthread','-Wno-narrowing','scene.cpp','-o','film'],cwd=work,check=True)

def framegrid(work,times,number):
    subprocess.run(['./film','640','preview',*times],cwd=work,check=True,stderr=subprocess.DEVNULL)
    grid=Image.new('RGB',(3*400,((len(times)+2)//3)*225))
    for i,time in enumerate(times):
        image=Image.open(work/'work'/f'p{time}.ppm')
        grid.paste(image.resize((400,225)),(i%3*400,i//3*225))
    grid.save(ROOT/f'preview_{number:02}.jpg',quality=95)

def encode(work,number,seconds,titles):
    count=round(seconds*FPS)
    name=f'scene_{number:02}'
    output=work/(name+'.mp4')
    with subprocess.Popen(['./film','1920','0',str(count),str(FPS),'4','1'],cwd=work,stdout=subprocess.PIPE) as film:
        subprocess.run([FF,'-nostdin','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1920x1080',
            '-framerate',str(FPS),'-i','-','-an','-vf','scale=out_color_matrix=bt709,format=yuv420p',
            '-c:v','libx264','-crf','17.5','-preset','veryfast','-threads','3','-color_primaries','bt709','-color_trc','bt709',
            '-colorspace','bt709','-movflags','+faststart',str(output)],stdin=film.stdout,check=True)
        if film.wait(): raise RuntimeError('Scene render failed')
    subprocess.run([FF,'-v','error','-nostdin','-y','-sseof','-0.25','-i',str(output),'-frames:v','1',str(FIGURES/(name+'.png'))],check=True)
    target=FIGURES/(name+'.mp4')
    pending = target.with_suffix('.pending.mp4')
    pending.write_bytes(output.read_bytes())
    pending.replace(target)
    (ROOT.parent/'Scenes'/f'slide_{number:02}_labels.json').write_text(json.dumps([{'text':copy,'at_seconds':at} for _,copy,at in titles],indent=2,ensure_ascii=False)+'\n')

if __name__=='__main__':
    number=int(sys.argv[1])
    times=sys.argv[2:]
    data=json.loads((ROOT.parent/'Recordings'/f'slide_{number:02}'/'receipt.json').read_text())
    titles=json.loads((ROOT/f'type_{number:02}.json').read_text())
    with tempfile.TemporaryDirectory(prefix='market-films-') as folder:
        directory=Path(folder)
        (directory/'work').mkdir()
        build(directory,number,titles)
        if times: framegrid(directory,times,number)
        else: encode(directory,number,data['final_seconds'],titles)
