"""Editable deterministic motion study for M3S7. Render with Python/Pillow and ffmpeg.
Example: python3 m3_manifold_capacity_motion.py --duration 48 --cues 0,6,10,20,29,36 --prefix manifold
The six cues start the row, rack cutaway, QD detail, and three capacity states.
"""
import argparse, math, os, subprocess, shutil
from functools import lru_cache
from PIL import Image, ImageDraw, ImageFont
from pathlib import Path

W,H=1920,1080
ink='#374043'; muted='#5F6062'; silver='#D8DEDD'; green='#628D2B'
blue='#166BB2'; red='#BE4139'; purple='#514787'; paper='#FAFBFA'
def mix(a,b,r):
    if isinstance(a,str): a=tuple(bytes.fromhex(a.strip('#')))
    if isinstance(b,str): b=tuple(bytes.fromhex(b.strip('#')))
    return tuple(round(x+(y-x)*r) for x,y in zip(a,b))
@lru_cache(None)
def font(size,bold):
    path=Path('/System/Library/Fonts/Supplemental')/('Arial Bold.ttf' if bold else 'Arial.ttf')
    return ImageFont.truetype(str(path) if path.exists() else ('DejaVuSans-Bold.ttf' if bold else 'DejaVuSans.ttf'),size)
def title(d,xy,s,size=42,bold=True,color=ink,anchor='la'):
    d.text(xy,s,font=font(size,bold),fill=color,anchor=anchor)
def line(d,pts,fill,width):
    d.line(pts,fill=fill,width=width,joint='curve')
def tube(d,pts,color,w):
    line(d,pts,mix(color,'#222728',.45),w)
    line(d,[(x,y-1) for x,y in pts],color,max(2,w-3))
    line(d,[(x,y-w*.21) for x,y in pts],mix(color,'#FFFFFF',.4),max(1,round(w*.14)))
def tick(d,x,y,ct='blue'):
    color=blue if ct=='blue' else red
    d.ellipse((x-8,y-8,x+8,y+8),fill=color)
def flow(d,pts,phase,color):
    lengths=[math.dist(a,b) for a,b in zip(pts,pts[1:])]
    L=sum(lengths)
    for u in range(0,math.ceil(L/125)):
        dst=(phase*78+u*125)%L
        for a,b,l in zip(pts,pts[1:],lengths):
            if dst<=l and l:
                ux=(b[0]-a[0])/l; uy=(b[1]-a[1])/l
                x=a[0]+dst*ux; y=a[1]+dst*uy
                # Small traveling chevrons identify direction along the actual pipe.
                line(d,[(x-ux*5-uy*3,y-uy*5+ux*3),(x,y),(x-ux*5+uy*3,y-uy*5-ux*3)],color,3)
                break
            dst-=l
def plate(d,x,y,w,h,depth):
    d.polygon([(x,y),(x+w,y),(x+w+depth,y-depth*.48),(x+depth,y-depth*.48)],fill='#E0E5E4')
    d.rectangle((x,y,x+w,y+h),fill='#ABB6B7',outline='#637071',width=2)
    d.polygon([(x+w,y),(x+w+depth,y-depth*.48),(x+w+depth,y+h-depth*.48),(x+w,y+h)],fill='#687678')
def rack(d,bx,by,scale=1):
    def p(x,y,z):return bx+(x+.71*y)*scale,by+(.24*x-.48*y-z)*scale
    def face(c,*v):d.polygon([p(*n) for n in v],fill=c)
    def seg(c,w,*v):line(d,[p(*n) for n in v],c,max(1,round(w*scale)))
    w,h,dep=165,270,100
    face('#C1C9C8',(0,0,h),(w,0,h),(w,dep,h),(0,dep,h))
    face('#647174',(w,0,0),(w,dep,0),(w,dep,h),(w,0,h))
    face('#394447',(0,0,0),(w,0,0),(w,0,h),(0,0,h))
    for z in range(12,260,14):
        face('#778386',(7,0,z),(156,0,z),(156,0,z+9),(7,0,z+9))
        for x in (13,39,65,91,117):
            seg('#4E595C',2,(x,0,z+5),(x+17,0,z+5))
        seg('#A8CC79',2,(146,0,z+5),(152,0,z+5))
    for x in (3,160):seg('#B4BEBE',3,(x,0,4),(x,0,265))
    for y in (10,87):seg('#8E9B9D',2,(w,y,5),(w,y,265))
    for x in (20,51,82,113):
        seg('#95A2A3',2,(x,17,h),(x+22,17,h))
    return p
@lru_cache(None)
def scene(k):
    im=Image.new('RGB',(W,H),paper); d=ImageDraw.Draw(im); paths=[]
    if k==0:
        title(d,(105,95),'Full-row manifold',64)
        title(d,(108,182),'The shared supply and return serve the entire row.',38,False,muted)
        def p(x,y,z):return 245+x+.71*y,695+.24*x-.48*y-z
        for x in range(-80,1250,100):
            line(d,[p(x,-55,0),p(x,215,0)],'#E0E5E3',2)
        for y in range(-50,221,50):
            line(d,[p(-80,y,0),p(1240,y,0)],'#E0E5E3',2)
        for x in (70,335,600,865):
            px,py=p(x,0,0);rack(d,px,py)
        for c,h,rev in ((red,320,True),(blue,375,False)):
            trunk=[p(-90,0,h),p(1210,0,h)];tube(d,trunk,c,20)
            paths.append((trunk[::-1] if rev else trunk,c))
            for x in (70,335,600,865):
                xx=x+(110 if rev else 52)
                branch=[p(xx,0,h),p(xx,0,275)]
                tube(d,branch,c,9)
                dx,dy=branch[1];d.rounded_rectangle((dx-8,dy-7,dx+8,dy+5),3,fill='#A7B0AE',outline=ink,width=2)
        for y,c,word in ((370,blue,'Supply'),(448,red,'Return')):
            tick(d,1460,y,'blue' if c==blue else 'red');title(d,(1482,y),word,40,True,ink,'lm')
    elif k==1:
        title(d,(105,80),'Parallel loops in one rack',62)
        title(d,(106,164),'Trace each drop from the supply to the return.',37,False,muted)
        plate(d,500,287,750,590,91)
        d.rounded_rectangle((532,329,1216,834),12,fill='#394549')
        for y in range(350,824,22):
            line(d,[(543,y),(1203,y)],'#536065',4)
        for x,c in ((420,blue),(1340,red)):
            tube(d,[(x,282),(x,879)],c,35)
        for i,y in enumerate((462,683)):
            r=y+74
            d.rounded_rectangle((604,y-29,1135,r+28),15,fill='#B9C3C3',outline='#687778',width=3)
            for x in range(640,1100,41):
                line(d,[(x,y-18),(x,r+14)],'#A3AEAE',3)
            for sx in (625,1113):
                for sy in (y-13,r+13):
                    d.ellipse((sx-4,sy-4,sx+4,sy+4),fill='#697779')
            b=[(420,y),(600,y),(655,y+14),(821,y+14)]
            mid=[b[-1],(1014,y+14),(1034,y+32),(1034,y+42),(1014,r-11),(823,r-11)]
            warm=[mid[-1],(797,r-11),(797,r+2),(818,r+8),(1054,r+8),(1136,r),(1340,r)]
            tube(d,b,blue,15);tube(d,mid,'#718B9A',15);tube(d,warm,red,15)
            for cx,cy in ((594,y),(1140,r)):
                d.rounded_rectangle((cx-17,cy-12,cx+17,cy+12),4,fill='#A4AFAE',outline=ink,width=2)
                for sx in (cx-9,cx+8):line(d,[(sx,cy-10),(sx,cy+10)],'#546061',2)
            paths.extend([(b,blue),(mid,ink),(warm,red)])
            title(d,(1440,y+35),f'Loop {i+1}',44,True,ink,'lm')
        title(d,(420,949),'Supply',40,True,blue,'ma');title(d,(1340,949),'Return',40,True,red,'ma')
    elif k==2:
        title(d,(105,83),'Liquid-to-rack quick disconnects',60)
        title(d,(106,165),'Planned connections shown at the same scale.',37,False,muted)
        for cx,cy,R,word in ((555,540,65,'1 inch'),(1305,540,130,'2 inches')):
            # Axial view shows the nominal opening; body envelope is illustrative.
            for factor,color in ((1.59,'#5D696B'),(1.54,'#A8B3B3'),(1.39,'#768383'),(1.31,'#CDD5D4'),(1.18,'#566362'),(1.08,'#BFC9C8'),(1.0,'#374345')):
                r=R*factor
                d.ellipse((cx-r,cy-r,cx+r,cy+r),fill=color)
            for i in range(32):
                a=i*math.pi/16
                line(d,[(cx+1.41*R*math.cos(a),cy+1.41*R*math.sin(a)),(cx+1.51*R*math.cos(a),cy+1.51*R*math.sin(a))],'#5B6768',3)
            line(d,[(cx-R,cy),(cx+R,cy)],'white',3)
            for xx,sign in ((cx-R,1),(cx+R,-1)):
                d.polygon([(xx,cy),(xx+sign*13,cy-5),(xx+sign*13,cy+5)],fill='white')
            title(d,(cx,812),word,55,True,ink,'ma')
        title(d,(949,910),'Nominal diameter  ·  connector geometry is illustrative',33,False,muted,'ma')
    else:
        title(d,(99,85),'Screen one 2-inch path',63)
        title(d,(102,168),'Table 3  ·  fluid speed 3 m/s',39,False,muted)
        title(d,(112,354),'Fixed liquid load',42,True)
        title(d,(105,423),'300 kW',105,True,purple)
        title(d,(113,598),'Illustrative demand',33,False,muted)
        title(d,(720,291),'Cooling limit',43,True)
        x0=725;s=2.5;xload=x0+s*300
        for yy,cap,ratio in ((466,365,'1 L/min per kW'),(713,243,'1.5 L/min per kW')):
            if k == 3:
                d.rounded_rectangle((x0,yy,x0+980,yy+64),8,fill='#E0E5E2')
                continue
            title(d,(x0,yy-66),ratio,40,True)
            d.rounded_rectangle((x0,yy,x0+980,yy+64),8,fill='#E0E5E2')
            if k==4 and yy==713:continue
            d.rounded_rectangle((x0,yy,x0+s*cap,yy+64),8,fill=green if yy==466 else muted)
            title(d,(x0+s*cap-14,yy+31),f'{cap} kW',37,True,'white','rm')
        for y in range(426,795,18):
            line(d,[(xload,y),(xload,y+10)],purple,4)
        title(d,(xload,831),'300 kW load',35,True,purple,'ma')
        title(d,(105,937),'Capacity screen only. Verify branch hydraulics and component limits in design.',37,False,muted)
    return im,paths
def frame(t,starts):
    k=max(i for i,v in enumerate(starts) if t>=v)
    base,paths=scene(k);im=base.copy();d=ImageDraw.Draw(im)
    for pts,col in paths:flow(d,pts,t,'#FFFFFF')
    elapsed=t-starts[k]
    if k==2 and elapsed<1.2:
        # Simultaneously sweep across both bores at the same physical scale.
        for cx,R in ((555,65),(1305,130)):
            x=cx-R+min(2*R,elapsed*230)
            extent=math.sqrt(max(0,R**2-(x-cx)**2))
            line(d,[(x,540-extent),(x,540+extent)],'#BAC9A8',3)
    if k>=4 and elapsed<1.8:
        yy,cap=(466,365) if k==4 else (713,243)
        # Reveal measured capacity against the stationary 300 kW demand line.
        fraction=min(1,elapsed/1.8)
        progress=725+2.5*cap*(fraction*fraction*(3-2*fraction))
        d.rectangle((progress,yy,725+2.5*cap,yy+64),fill='#E0E5E2')
        for y in range(426,795,18):
            line(d,[(1475,y),(1475,y+10)],purple,4)
    return im
def main():
    ap=argparse.ArgumentParser();ap.add_argument('--duration',type=float,default=48);ap.add_argument('--cues',default='0,6,10,20,29,36');ap.add_argument('--fps',type=int,default=30);ap.add_argument('--prefix',default='manifold');args=ap.parse_args(); cues=[float(v) for v in args.cues.split(',')]
    assert len(cues)==6 and cues[0]==0 and cues==sorted(cues) and cues[-1]<args.duration
    target=Path(args.prefix);frame(cues[0]+1,cues).save(str(target)+'_poster.png')
    ff=os.environ.get('FFMPEG_BIN') or shutil.which('ffmpeg')
    proc=subprocess.Popen([ff,'-hide_banner','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1920x1080','-r',str(args.fps),'-i','-','-an','-c:v','libx264','-threads','3','-preset','veryfast','-crf','17','-pix_fmt','yuv420p','-movflags','+faststart',str(target)+'.mp4'],stdin=subprocess.PIPE)
    frozen={}
    for i in range(round(args.duration*args.fps)):
        t=i/args.fps;k=max(j for j,v in enumerate(cues) if t>=v)
        if k>=2 and t-cues[k]>=1.85:
            if k not in frozen:frozen[k]=frame(t,cues).tobytes()
            data=frozen[k]
        else:data=frame(t,cues).tobytes()
        proc.stdin.write(data)
    proc.stdin.close();assert proc.wait()==0
if __name__=='__main__':main()
