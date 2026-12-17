"""Film a move from the open seat to the drawing, in the same 3D room as slide 1."""
import json, os, subprocess, sys
from pathlib import Path
import imageio_ffmpeg
from PIL import Image

here=Path(__file__).resolve().parent
op=here.parent/'Opening'
rec=here.parent/'Recordings'
work=Path(sys.argv[1]).resolve()
work.mkdir(parents=True,exist_ok=True)
(work/'work').mkdir(exist_ok=True)
def timing(slide):
    base=rec/f'slide_{slide:02}'
    take=json.loads((base/'receipt.json').read_text())
    align=json.loads((base/'timing.json').read_text())
    words=''.join(align['characters'])
    def cue(phrase):
        return align['character_start_times_seconds'][words.index(phrase)]/take['tempo_factor']
    return take['final_seconds'],cue
length,cue=timing(1)
cut=json.loads((op/'cut.json').read_text())
fps=cut['fps']
length=round(length*fps)/fps
lead=cut['answer_lead_frames']
span=lead+cut['join_slide_2_frame']
_,two=timing(2)
end=two('“Could we')
(work/'work'/'titles.bin').write_bytes(bytes(4))
source=(op/'film.cpp').read_text().split('#include "opening.h"')[0]
source+='\nnamespace cue { constexpr float table=%.9ff; }\n'%cue('Some design')
source+=next(s for s in (op/'opening.h').read_text().splitlines() if s.startswith('const V leaf='))+'\n'
# Keep the laptop clock and final chair camera in motion through the cut.
source+=(op/'seat.h').read_text()
key='    R.cam(eye,aim,31.5f-8.72f*back-1.831f*settle,.047f*(1-back),19.67f-9.87f*back+6.33f*settle);'
assert key in source
source=source.replace(key, """
    float t=R.t-LENGTH;
    float travel=sm(-.05f,4.46f,t);
    float h=sm(.03f,4.56f,t);
    V target={.016f,.769f,-.942f};
    V ray=aim-eye;
    float bearing=m(atan2f(ray.x,-ray.z),atanf(.196f),travel);
    float angle=m(asinf(-unit(ray).y),1.566f,h);
    float distance=m(len(ray),.921f,travel);
    aim=mix(aim,target,sm(.0f,3.93f,t));
    eye=aim+distance*V{-sinf(bearing)*cosf(angle),sinf(angle),cosf(bearing)*cosf(angle)};
    R.cam(eye,aim,31.5f-8.72f*back-1.831f*settle,0,m(19.67f-9.87f*back+6.33f*settle,.42f,h));
""".replace('LENGTH',f'{length:.9f}f'))
# Render extra real frames for the standalone exchange. The motion and its
# velocity meet the course source exactly after the first two seconds.
source+='''
void Renderer::mainScene(){
    if(t>=8.f){
        t-=8.f;
        t-=%.9ff*s(0.f,%.9ff,t);
    }
    t+=%.9ff; chairScene(*this);
}
'''%(lead/fps,span/fps,length)
source+='#include "export.h"\n'
(work/'move.cpp').write_text(source)
subprocess.run(['clang++','-I',str(op),'-std=c++17','-O3','-mcpu=native','-ffast-math','-Wno-narrowing','move.cpp','-o','move'],cwd=work,check=True)
if sys.argv[2:]==['--exchange']:
    with subprocess.Popen(['./move','1920',str(fps*8),str(fps*8+span),str(fps),'4','1'],cwd=work,stdout=subprocess.PIPE) as p:
        with (work/'exchange.rgb').open('wb') as handle:
            import shutil
            shutil.copyfileobj(p.stdout,handle)
        if p.wait() or (work/'exchange.rgb').stat().st_size!=span*1920*1080*3:
            raise RuntimeError('Incomplete chair exchange')
elif len(sys.argv)>2:
    times=sys.argv[2:]
    subprocess.run(['./move','960','preview',*times],cwd=work,check=True)
    sheet=Image.new('RGB',(480*3,270*((len(times)+2)//3)))
    for i,t in enumerate(times):
        img=Image.open(work/'work'/f'p{t}.ppm')
        sheet.paste(img.resize((480,270)),(480*(i%3),270*(i//3)))
    sheet.save(work/'chair-move.jpg',quality=95)
else:
    frames=round(24*end)
    ff=imageio_ffmpeg.get_ffmpeg_exe()
    with subprocess.Popen(['./move','1920','0',str(frames),'24','4','1'],cwd=work,stdout=subprocess.PIPE) as p:
        subprocess.run([ff,'-v','error','-y','-f','rawvideo','-pixel_format','rgb24','-framerate','24','-s','1920x1080','-i','-','-vf','format=rgba','-f','rawvideo',str(work/'move.rgba')],stdin=p.stdout,check=True)
        if p.wait():raise RuntimeError('Camera move failed')
    print(frames, 'frames')
