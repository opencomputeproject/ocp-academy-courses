"""Render four informative §7 examples. Times are seconds on the narration clock."""
import argparse, math, os, subprocess
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT=Path(__file__).resolve().parent
W,H=1920,1080
GREEN='#8DC63F'; DARK='#313639'; INK='#555b5d'; BLUE='#2c73af'; RED='#b34446'
PAPER='#f8f9f7'
fonts={}
def font(n,bold=False):
    key=(n,bold)
    if key not in fonts:
        arial = Path('/System/Library/Fonts/Supplemental') / ('Arial Bold.ttf' if bold else 'Arial.ttf')
        fallback = 'DejaVuSans-Bold.ttf' if bold else 'DejaVuSans.ttf'
        fonts[key] = ImageFont.truetype(str(arial) if arial.exists() else fallback, n)
    return fonts[key]
def txt(x,y,s,n=35,bold=False,color=DARK):
    d.text((x,y),s,font=font(n,bold),fill=color,anchor='lt')
def smooth(t):
    t=max(0,min(1,t)); return t*t*(3-2*t)
def line(points,color,w): d.line(points,fill=color,width=w,joint='curve')
def iso(x,y,z): return (ox+sc*(x-.58*y),oy+sc*(.29*x+.39*y-z))
def path(points,c,w): line([iso(*p) for p in points],c,max(1,round(w*sc)))
def box(x,y,z,a,b,c,top='#e2e5e2',front='#bcc1bd',side='#9fa8a3'):
    def face(pts,fill):
        v=[iso(*p) for p in pts]; d.polygon(v,fill=fill); line(v+[v[0]],'#7e8781',max(1,round(sc*1.4)))
    face([(x+a,y,z),(x+a,y+b,z),(x+a,y+b,z+c),(x+a,y,z+c)],side)
    face([(x,y+b,z),(x+a,y+b,z),(x+a,y+b,z+c),(x,y+b,z+c)],front)
    face([(x,y,z+c),(x+a,y,z+c),(x+a,y+b,z+c),(x,y+b,z+c)],top)
def scene(x,y,scale):
    global ox,oy,sc
    ox,oy,sc=x,y,scale
def floor(a,b):
    box(-20,-20,-10,a,b,10,'#eaece8','#d2d7d1','#d1d6d0')
    for i in range(0,a-20,50): path([(i,-20,1),(i,b-20,1)],'#d7dbd6',1)
    for j in range(0,b-20,50): path([(-20,j,1),(a-20,j,1)],'#d7dbd6',1)
def rack(x,y,w=60,tall=154,kind='compute'):
    b=65
    box(x,y,2,w,b,tall,'#dadfd9','#555d5b','#929b96')
    for h in range(8,tall-8,9 if kind!='power' else 20):
        box(x+3,y+b,h,w-6,1,6,'#888f89','#757d77','#7d8680')
        for k in range(7,int(w)-12,5):
            path([(x+k,y+b+2,h+1),(x+k,y+b+2,h+4)],'#434a47',1)
        path([(x+w-10,y+b+2,h+3),(x+w-7,y+b+2,h+3)],GREEN,2)
    for i in (8,w-13):
        path([(x+i,y+10,tall+2),(x+i,y+50,tall+2)],'#adb5af',3)
def label(x,y,title,detail):
    d.rectangle((x,y+5,x+6,y+79),fill=GREEN)
    txt(x+25,y,title,44,True); txt(x+26,y+53,detail,29,color=INK)
def top(left,right):
    txt(75,59,'§7   /   INFORMATIVE OUTLOOK',26,True,INK)

def bus(t):
    top('Modular busway taps','POWER DISTRIBUTION')
    scene(560,425,1.58); floor(660,200)
    for x in (30,107,184,261,338,415,492): rack(x,30)
    box(-4,37,212,593,38,26,'#dadeda','#868e88','#999f99')
    for x in range(19,580,70):
        box(x,45,239,30,17,3,'#606763','#7b837c','#666e67')
    lift=25*(1-smooth((t-.2)/.28))
    for x,w in [(86,28),(282,41),(452,55)]:
        box(x,43,242+lift,w,31,29,'#dbe6ce','#acbd9d','#a2b295')
        path([(x+4,75,252+lift),(x+w-4,75,252+lift)],GREEN,4)
    label(90,900,'100–500 A','Illustrative tap range')
    label(956,900,'Common busway','Different taps can serve different rack loads')
def layout(t):
    top('Where does conversion happen?','POWER CONVERSION')
    for idx,(x,flag) in enumerate(((240,False),(1085,True))):
        scene(x,510,1.43); floor(390,195)
        if flag:
            box(156,-186,-5,95,76,5)
            rack(165,-182,60,90,'power')
        for k in range(4): rack(45+k*69,30,59,147,'power' if k==0 and not flag else 'compute')
        if not flag:
            box(45,95,5,59,1,138,'#ccd7bf','#a4b395','#b5c4a7')
            for h in (22,49,76,103): path([(51,97,h),(98,97,h)],'#77896d',4)
        else:
            path([(192,-117,92),(192,13,153),(285,13,153)],'#7e8979',6)
            p=smooth(t/.55)
            path([(192,-117,92),(192,-117+130*p,92+61*p)],GREEN,5)
            if p>=1: path([(192,13,153),(285,13,153)],GREEN,5)
    label(91,775,'In-row conversion','Power equipment occupies row space')
    label(952,775,'Conversion moved','An 800 V DC feed can free row space')
def cooling(t):
    top('Match cooling to the equipment','MIXED COOLING')
    scene(470,455,1.65); floor(640,188)
    for k in range(6): rack(37+k*86,25,66,166,'storage' if k>=4 else 'compute')
    for i,col in enumerate((BLUE,RED)):
        y=104+i*12
        path([(15,y,10),(360,y,10)],col,3)
        for x in (53,139,225,311):
            path([(x+i*8,y,10),(x+i*8,y,85),(x+i*8,91,85)],col,3)
    for k in (4,5):
        for z in (40,74,108):
            a=37+k*86+33
            for n in range(3):
                y=94+(t*95+n*15)%54
                path([(a,y,z),(a,y+10,z)],'#515b5c',4)
    label(93,905,'Compute and network','Liquid cooling at high heat density')
    label(1042,905,'Storage','Air cooling can coexist in the same facility')
def pointat(pts,f):
    lens=[math.dist(a,b) for a,b in zip(pts,pts[1:])]; k=(f%1)*sum(lens)
    for a,b,h in zip(pts,pts[1:],lens):
        if k<=h: return tuple(a[j]+(b[j]-a[j])*k/h for j in range(2))
        k-=h
    return pts[-1]
def loop(t):
    top('Contain a leak locally','LOCAL LIQUID CIRCUITS')
    # A local branch view is deliberately a functional section, not a piping design.
    x0,x1=280,1248
    for x,col,name in ((x0,BLUE,'Supply'),(x1,RED,'Return')):
        line([(x,328),(x,826)],col,15)
        txt(x-55,262,name,30,True,col)
    detected=t>.16
    isolated=t>.30
    for i,y in enumerate((446,715)):
        active=i==1 or not isolated
        supply=[(x0,y),(617,y)]; ret=[(899,y),(x1,y)]
        for pts,col in ((supply,BLUE),(ret,RED)):
            line(pts,col if active else '#949b98',11)
            if active:
                for k in range(3):
                    a,b=pointat(pts,t*3.2+k/3)
                    d.polygon([(a-9,b-7),(a+4,b),(a-9,b+7)],fill='white')
        d.rounded_rectangle((617,y-50,899,y+50),radius=12,fill='#dce1da',outline=INK,width=3)
        txt(664,y-14,'Local load',36,True)
        for vx in (468,1045):
            d.polygon([(vx-20,y-16),(vx+20,y+16),(vx+20,y-16),(vx-20,y+16)],fill=DARK)
            line([(vx,y-16),(vx,y-34)],DARK,4)
            line([(vx-12,y-34),(vx+12,y-34)],DARK,5)
            if not active: line([(vx-13,y-16),(vx+13,y+16)],'#ba533c',6)
        txt(1330,y-30,'Affected branch' if i==0 else 'Other branch',38,True)
        txt(1330,y+23,('Valves isolate' if isolated else ('Leak detected' if detected else 'Flowing')) if i==0 else 'Flow continues',32,color=INK)
    if detected:
        d.ellipse((811,517,843,549),fill='#a34934')
        txt(857,517,'Leak sensor',28,True)
    txt(280,897,'Illustrative branch boundary',32,color=INK)
def frame(sec,bounds):
    global d
    im=Image.new('RGB',(W,H),PAPER); d=ImageDraw.Draw(im)
    i=min(3,sum(sec>=v for v in bounds[1:]))
    [bus,layout,cooling,loop][i]((sec-bounds[i])/(bounds[i+1]-bounds[i]))
    return im
def main():
    p=argparse.ArgumentParser()
    p.add_argument('--cues',default='0,12.42,25.36,36.62,52.684')
    p.add_argument('--fps',type=int,default=30)
    p.add_argument('--prefix',type=Path,default=ROOT/'future_trends')
    a=p.parse_args(); bounds=list(map(float,a.cues.split(',')))
    frame(8,bounds).save(str(a.prefix)+'_poster.png')
    ff=os.environ.get('FFMPEG_BIN','ffmpeg')
    cmd=[ff,'-hide_banner','-loglevel','error','-y','-f','rawvideo','-pixel_format','rgb24','-video_size','1920x1080','-framerate',str(a.fps),'-i','pipe:0','-an','-c:v','libx264','-threads','3','-preset','veryfast','-crf','17','-pix_fmt','yuv420p','-movflags','+faststart',str(a.prefix)+'.mp4']
    with subprocess.Popen(cmd,stdin=subprocess.PIPE) as proc:
        for n in range(round(bounds[-1]*a.fps)):
            proc.stdin.write(frame(n/a.fps,bounds).tobytes())
        proc.stdin.close()
        if proc.wait(): raise RuntimeError('ffmpeg failed')
if __name__=='__main__': main()
