"""Render the Market Impact opening against the existing, pitch-corrected Leo take."""
import argparse
import imageio_ffmpeg
import json
import os
from pathlib import Path
from struct import pack
import subprocess

from PIL import Image, ImageDraw, ImageFont

HERE = Path(__file__).resolve().parent
os.chdir(HERE)
WORK = HERE/'work'
WORK.mkdir(exist_ok=True)
FONT = str(HERE.parents[1]/'assets/fonts/open-sans.ttf')
FF = os.environ.get('FF') or imageio_ffmpeg.get_ffmpeg_exe()

rec = HERE.parent/'Recordings/slide_01'
data = json.loads((rec/'timing.json').read_text())
receipt = json.loads((rec/'receipt.json').read_text())
timing = ''.join(data['characters'])
def at(words):
    return data['character_start_times_seconds'][timing.index(words)]/receipt['tempo_factor']

stops = {'campus':'Then came', 'prometheus':'Prometheus', 'homes':'More than thirty',
         'fiber':'understands fiber', 'summit':'halls of the','crowd':'And the people',
         'y23':'In twenty twenty-three','count23':'forty-four hundred','y24':'seven thousand','y25':'Nearly eleven',
         'y26':'fifteen thousand','table':'Some design','seat':'one seat'}
cues = {k:at(words) for k,words in stops.items()}
(WORK/'cues.h').write_text('namespace cue {\n'+''.join(
    f'constexpr float {k}={v:.7f}f;\n' for k,v in cues.items())+'}\n')

labels = {}
text_inventory = []
def lettering(key, text, first, weight=580, space=-.022):
    size=192
    font=ImageFont.truetype(FONT,size)
    font.set_variation_by_axes([weight,100])
    canvas=Image.new('L',(int(font.getlength(text)+size*max(1,len(text)*space+1)),size*2))
    draw=ImageDraw.Draw(canvas)
    x=size*.2
    for char in text:
        draw.text((x,size*.3),char,font=font,fill=255)
        x+=font.getlength(char)+size*space
    l,t,r,b=canvas.getbbox()
    labels[key]=canvas.crop((l-5,t-6,r+5,b+6))
    text_inventory.append(dict(text=text,at_seconds=round(first,3)))

lettering('prom','Prometheus',cues['prometheus'],595)
lettering('count','30+',cues['homes'],655)
lettering('structures','structures',cues['homes']+.13,530)
lettering('people','GLOBAL SUMMIT',cues['crowd'],680,.065)
for year,total in zip(range(23,27),['4,401','7,047','10,835','15,000']):
    when=cues['y'+str(year)]
    lettering('n'+str(year),total,cues['count23'] if year==23 else when,635,-.033)
    lettering('year'+str(year),'20'+str(year),when,555,-.011)
lettering('place','San Jose',cues['y26']+1.15,535)
with open(WORK/'titles.bin','wb') as f:
    f.write(pack('<i',len(labels)))
    for key,im in labels.items():
        f.write(pack('<i',len(key)))
        f.write(key.encode())
        f.write(pack('<ii',*im.size))
        f.write(im.tobytes())
(HERE/'slide_01_labels.json').write_text(json.dumps(text_inventory,indent=2)+'\n')

def compile_renderer():
    subprocess.run(['clang++','-DOCP_SUMMIT_HALL','-std=c++17','-ffast-math','-mcpu=native','-O3','film.cpp','-o','work/film'],check=True)

def preview(times,width):
    subprocess.run(['./work/film',str(width),'preview',*times],check=True)
    cols=min(3,len(times))
    tw=432
    th=tw*9//16
    sheet=Image.new('RGB',(cols*tw,((len(times)+cols-1)//cols)*(th+20)),'#151722')
    draw=ImageDraw.Draw(sheet)
    for i,t in enumerate(times):
        with Image.open(WORK/f'p{t}.ppm') as frame:
            x=tw*(i%cols)
            y=(th+20)*(i//cols)
            sheet.paste(frame.resize((tw,th),Image.Resampling.LANCZOS),(x,y))
            draw.text((x+8,y+th+2),t,fill='white')
    sheet.save(WORK/'hall-contact.png')

def encode(width,threads):
    fps=24
    frames=round(receipt['final_seconds']*fps)
    render=['./work/film',str(width),'0',str(frames),str(fps),str(threads),'1']
    encode=[FF,'-nostdin','-loglevel','error','-y','-f','rawvideo','-pixel_format','rgb24',
        '-video_size',f'{width}x{width*9//16}','-framerate',str(fps),'-i','-','-an',
        '-vf','scale=1920:1080:flags=lanczos+accurate_rnd+full_chroma_int:out_color_matrix=bt709:out_range=tv,format=yuv420p',
        '-c:v','libx264','-preset','fast','-threads','3','-crf','18',
        '-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709',
        '-movflags','+faststart','work/opening.mp4']
    with subprocess.Popen(render,stdout=subprocess.PIPE) as rend:
        subprocess.run(encode,stdin=rend.stdout,check=True)
        if rend.wait()!=0:
            raise RuntimeError('render failed')
    (WORK/'opening.mp4').replace('scene_01.mp4')
    chair_time=f'{(frames-.32)/fps:.6f}'
    subprocess.run(['./work/film','1920','preview',chair_time],check=True)
    with Image.open(WORK/f'p{chair_time}.ppm') as seat:
        seat.save(HERE.parents[1]/'figures/open-seat.png')

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--width',type=int,default=1920)
    parser.add_argument('--threads',type=int,default=4)
    parser.add_argument('--preview',nargs='+')
    args=parser.parse_args()
    compile_renderer()
    if args.preview:
        preview(args.preview,args.width)
    else:
        encode(args.width,args.threads)
