"""Compose an editable localized teaching film. Times are from the existing course WAV."""
from pathlib import Path
import json,sys,subprocess,functools,os,math
from PIL import Image,ImageDraw,ImageFont,ImageColor
import imageio_ffmpeg
ROOT=Path(__file__).resolve().parent
OUT=ROOT.parents[1]/'Media'
WORK=Path(sys.argv[1]).resolve()
LOCALE=os.getenv('FILM_LANGUAGE','en')
TIMING=json.loads((ROOT/f'timing.{LOCALE}.json').read_text())
LANG=json.loads((ROOT/f'strings.{LOCALE}.json').read_text())
T={k:b['start'] for k,b in TIMING['beats'].items()}
FONT=os.getenv('FILM_FONT', str(Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf'))
W,H,FPS=1920,1080,30
N=round(FPS*TIMING['duration_seconds'])
RGB='rgb24'
FF=imageio_ffmpeg.get_ffmpeg_exe()
GREEN='#BBF576'; BLUE='#76D1FF'; GOLD='#FFC276'; WHITE='#F7FBFF'
SUB='#C6D9EE'; LINE='#40576D'; INK='#071727'
LEFT=114
def curve(x):
    x=max(0,min(1,x)); return x*x*(3-2*x)
def appear(t,start,duration=.47):
    return curve((t-start)/duration)
def stay(t,a,b,d=.32):
    return appear(t,a,d)*(1-appear(t,b-d,d))
@functools.lru_cache(None)
def font(px,wgt):
    face=ImageFont.truetype(FONT,int(px))
    try: face.set_variation_by_axes([32,wgt])
    except (ValueError,OSError): pass
    return face
@functools.lru_cache(None)
def label(text,px,wt,limit):
    face=font(px,wt)
    if limit and face.getlength(text)>limit:
        size=max(1,math.floor(px*limit/face.getlength(text)))
        face=font(size,wt)
        if size<37: raise RuntimeError(f'Please shorten the translated label: {text}')
    l,t,r,b=face.getbbox(text)
    mask=Image.new('L',(r-l+4,b-t+4))
    ImageDraw.Draw(mask).text((2-l,2-t),text,font=face,fill=255)
    # Keep baseline stable across translated labels with descenders and figures.
    ah=face.getbbox('H')
    return mask,round((ah[1]+ah[3])/2-t+2)
def put(bg,x,y,text,px,color=WHITE,wgt=600,alpha=1,anchor=0,limit=0,rise=0):
    if alpha<=0:return
    im,cap=label(text,px,wgt,limit); x=round(x-anchor*im.width); y=round(y-cap+(1-alpha)*rise)
    if x<0 or y<0 or x+im.width>W or y+im.height>H: raise ValueError(text)
    if alpha<1:im=im.point(lambda p:round(p*alpha))
    bg.paste(color,(x,y,x+im.width,y+im.height),im)
def rect(bg,x,y,x2,y2,color,alpha=1):
    x,y,x2,y2=map(round,(x,y,x2,y2))
    if x>=x2 or y>=y2 or alpha<=0:return
    ImageDraw.Draw(bg,'RGBA').rectangle([x,y,x2-1,y2-1],fill=ImageColor.getrgb(color)+(round(alpha*255),))
def dash(bg,x,y,width,color):
    rect(bg,x,y-3,x+width,y+3,color)
# This scene has no camera labels baked in. Each language can re-time its video.
def color(c,a):return ImageColor.getrgb(c)+(round(255*max(0,min(1,a))),)
def path(bg,points,c,width,a):
    if a>0:ImageDraw.Draw(bg,'RGBA').line(points,fill=color(c,a),width=width,joint='curve')
def circ(bg,x,y,r,c,a,fill=True,width=4):
    if a<=0:return
    rgb=color(c,a)
    ImageDraw.Draw(bg,'RGBA').ellipse((round(x-r),round(y-r),round(x+r),round(y+r)),fill=rgb if fill else None,outline=rgb if not fill else None,width=width)
def down(bg,x,y,h,c,a,pulse):
    path(bg,[(x,y),(x,y+h-4)],c,5,a)
    path(bg,[(x-12,y+h-15),(x,y+h),(x+12,y+h-15)],c,5,a)
    if 0<=pulse<=1:
        circ(bg,x,y+h*pulse,16,c,.35*a);circ(bg,x,y+h*pulse,9,WHITE,a)
def lines(bg,key,at,duration,txtsize=71,top=453):
    a=stay(at,0,duration,.32)
    if a>0:
        for i,txt in enumerate(LANG[key]):
            put(bg,1063,top+i*(txtsize+14),txt,txtsize,GREEN if i else WHITE,600,a,limit=784,rise=18)
def stack(bg,t,kind,alpha):
    if alpha<=0:return
    vm=kind=='vm';x=490 if vm else 1430
    c=BLUE if vm else GOLD
    a=alpha
    emphasis=appear(t,15.78,.54) if vm else 0
    hu=appear(t,6.70 if vm else 12.72,.53)*a
    put(bg,x,110,LANG[kind],72,WHITE,630,a,.5,777,10)
    for n in [0,1]:
        xx=x+(-191 if n==0 else 191)
        m=a*(1-.58*emphasis*n)
        arrival=appear(t,15.89,.5) if vm and n==0 else 0
        tone=GREEN if arrival>.25 else c
        rect(bg,xx-177,190,xx+177,358,'#122E43' if vm else '#362D2B',m)
        rect(bg,xx-177,190,xx+177,198,c,m)
        rect(bg,xx-177,190,xx+177,198,GREEN,m*arrival)
        put(bg,xx,242,LANG[('vm' if vm else 'ct')+str(n+1)],51,tone,640,m,.5,314)
        put(bg,xx,312,LANG['guest'] if vm else LANG['app'],49,WHITE,510,m,.5,313)
        pulse=(t-16.24)/.51 if vm and n==0 else -1
        down(bg,xx,363,50,tone,hu*(1-.58*emphasis*n),pulse)
    marker=stay(t,16.6,18.15,.34) if vm else 0
    rect(bg,x-368,422,x+368,527,c,hu)
    rect(bg,x-368,422,x+368,527,GREEN,hu*marker)
    put(bg,x,475,LANG['hypervisor' if vm else 'kernel'],56,INK,645,hu,.5,701)
    down(bg,x,534,57,GREEN if marker>.22 else c,hu,(t-17.03)/.50 if vm else -1)
    put(bg,x,992,LANG['host'],50,SUB,520,a,.5,698)
def opening(bg,t):
    a=1-appear(t,1.44,.52)
    rect(bg,95,393,209,401,GREEN,a)
    put(bg,95,509,LANG['intro'],94,WHITE,640,a,limit=563)
    put(bg,95,620,LANG['host'],61,BLUE,540,a,limit=566)
    m=stay(t,10.72,15.96,.43)
    if m>0:
        # A separate physical host appears beside the first. No connection is drawn.
        layer=bg.crop((20,0,960,1080))
        bg.paste(Image.blend(bg.crop((960,0,1900,1080)),layer,m),(960,0))
        rect(bg,958,102,962,988,LINE,m*.75)
    stack(bg,t,'vm',stay(t,2.45,18.47,.62))
    stack(bg,t,'containers',m)
    lines(bg,'separate',t-4.01,2.99)
    lines(bg,'manage',t-7.00,3.79)
    lines(bg,'follow',t-15.97,2.42)
    return bg
def demand(bg,t):
    a=appear(t,18.88,.65)
    put(bg,96,119,LANG['more'],84,WHITE,628,a,limit=1713,rise=18)
    rect(bg,96,204,1824,207,LINE,a*.81)
    # The number on the physical resource matches the noun, never an instrument reading.
    for j,((u,v),at) in enumerate(zip([(1275,389),(1269,543),(1647,520),(965,647)],[21.65,22.25,22.88,23.48])):
        y=321+135*j
        ramp=appear(t,at,.38)
        pulse=stay(t,at,at+.73,.27)
        a1=appear(t,20.24+j*.185,.40)
        tone=GREEN if ramp>.38 else SUB
        circ(bg,131,y,36,SUB,a1)
        circ(bg,131,y,36,GREEN,ramp)
        put(bg,131,y,LANG['ids'][j],47,INK,690,a1,.5,63)
        put(bg,198,y,LANG['resources'][j],58,WHITE,540,a1,limit=480,rise=11)
        if ramp:
            # Paired identifiers correspond directly to the lit heatsink, DIMMs, drives and adapter.
            circ(bg,u,v,43,INK,ramp)
            circ(bg,u,v,35,GREEN,ramp)
            put(bg,u,v,LANG['ids'][j],47,INK,690,ramp,.5,60)
            circ(bg,u,v,44+24*appear(t,at,.7),GREEN,pulse*.90,False)
            path(bg,[(697,y+22),(697,y-22)],tone,6,ramp)
            path(bg,[(679,y-5),(697,y-23),(715,y-5)],tone,6,ramp)
    ep=appear(t,24.59,.53);eh=appear(t,25.34,.68)
    rect(bg,96,875,1824,878,LINE,ep*.8)
    if ep:
        ImageDraw.Draw(bg,'RGBA').polygon([(147,918),(99,974),(129,974),(114,1011),(169,950),(140,950),(158,918)],fill=color(BLUE,ep))
        put(bg,203,965,LANG['power'],60,BLUE,610,ep,limit=697,rise=11)
    if eh:
        for k in range(3):
            path(bg,[(int(1025+25*k+5*math.sin(i*.10)),1001-i) for i in range(77)],GOLD,7,eh)
        put(bg,1122,965,LANG['heat'],60,GOLD,610,eh,limit=708,rise=11)
    return bg
def clock(t):
    points=[(0,0)]+[(T[k],v) for k,v in [('logical',2.50),('hypervisor',6.88),('containers',10.92),('kernel',12.92),('trace',15.78),('activity',19.10),('processors',21.88),('consequences',24.64)]]+[(TIMING['final_hold_starts'],26.42)]
    for (x,a),(y,b) in zip(points,points[1:]):
        if t<=y:return a+(b-a)*(t-x)/(y-x)
    return 26.42
def render(preview):
    work=WORK/'host.mkv'
    proc=subprocess.Popen([FF,'-v','error','-threads','2','-i',str(work),'-f','rawvideo','-pix_fmt',RGB,'-'],stdout=subprocess.PIPE)
    if preview:
        frame_ids=[0,90,169,233,308,350,404,449,493,527,577,634,679,733,760,946]
        sheet=Image.new('RGB',(4*480,4*270))
    else:
        target=WORK/'M4S7.mp4'
        enc=subprocess.Popen([FF,'-hide_banner','-loglevel','error','-y','-f','rawvideo','-pix_fmt',RGB,'-s','1920x1080','-r',str(FPS),'-i','-','-an','-vf','scale=out_color_matrix=bt709,format=yuv420p','-c:v','libx264','-threads','3','-crf','16','-preset','fast','-color_primaries','bt709','-colorspace','bt709','-color_trc','bt709','-movflags','+faststart',str(target)],stdin=subprocess.PIPE)
    read=-1
    for i in range(N):
        t=clock(i/FPS)
        while read<round(t*FPS):
            raw=proc.stdout.read(W*H*3);read+=1
        if preview and i not in frame_ids:continue
        frame=Image.frombytes('RGB',(W,H),raw)
        if t<=18.85:opening(frame,t)
        else:demand(frame,t)
        if preview:
            j=frame_ids.index(i)
            sheet.paste(frame.resize((480,270),Image.Resampling.LANCZOS),((j%4)*480,(j//4)*270))
        else:
            enc.stdin.write(frame.tobytes())
            if i%300==0:print(i,flush=True)
    proc.stdout.read()
    assert proc.wait()==0
    if preview:
        sheet.save(WORK/'sheet.jpg',quality=94)
    else:
        enc.stdin.close(); assert enc.wait()==0
        import shutil
        suffix='' if LOCALE=='en' else '.'+LOCALE
        shutil.copyfile(target,OUT/f'M4S7{suffix}.mp4')
        frame.save(OUT/f'M4S7{suffix}.jpg',quality=96,subsampling=0)
        print(N,'frames complete')
if __name__=='__main__': render(preview=len(sys.argv)==2)
