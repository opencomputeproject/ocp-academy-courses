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
def backing():
    # A low-contrast navy wash, made at small size to preserve video compression.
    b=Image.new('RGB',(384,216))
    pix=b.load()
    for j in range(b.height):
        for i in range(b.width):
            q=1/(1+((i-328)/142)**2+((j-51)/121)**2)
            w=1/(1+((i-35)/120)**2+((j-202)/90)**2)
            pix[i,j]=(int(5+q*8+w*3),int(14+q*19+w*10),int(28+q*26+w*16))
    return b.resize((W,H),Image.Resampling.BICUBIC)
BKG=backing()
def intro(bg,t):
    # The six moving lights are workloads, never a scale of energy.
    a=1-appear(t,T['before']-1.12,.56)
    rect(bg,LEFT,301,LEFT+92,308,GREEN,a)
    put(bg,LEFT,372,LANG['intro'],55,BLUE,580,a,limit=723)
    put(bg,LEFT,506,LANG['same'],106,WHITE,650,a,limit=739)
    put(bg,LEFT,616,LANG['fewer'],92,GREEN,630,a*appear(t,1.5,.72),limit=748,rise=25)
    put(bg,LEFT,745,LANG['targets'],50,SUB,490,a*appear(t,3.06,.6),limit=759,rise=20)
    return bg
def formula(bg,which,a):
    if a<=0:return
    colors=[WHITE,SUB,WHITE,SUB,BLUE,SUB,GREEN]
    if which=='add':colors=[WHITE,SUB,BLUE,SUB,GOLD]
    chunks=LANG[which]; size=71
    while True:
        widths=[font(size,580).getlength(c) for c in chunks]
        if sum(widths)<1690: break
        size-=1
        if size<40:raise ValueError('Shorten the translated equation')
    x=.5*(W-sum(widths))
    for c,w,color in zip(chunks,widths,colors):
        put(bg,x,925,c,size,color,580,a,rise=13);x+=w
def chart(t):
    bg=BKG.copy()
    finished=appear(t,T['saving']-.28,.54)
    if finished<.5:put(bg,LEFT,124,LANG['title'],91,WHITE,635,1-finished*2,limit=1115)
    if finished>.5:put(bg,LEFT,124,LANG['answer'],91,WHITE,635,2*finished-1,limit=1115)
    put(bg,W-LEFT,235,LANG['units'],49,SUB,505,anchor=1,limit=675)
    # Legend and column labels use the same anchors throughout.
    for x,txt,color,at,limit in [(LEFT,'blue',BLUE,T['before']-.75,304),(500,'amber',GOLD,T['overhead']-.21,540)]:
        a=appear(t,at)
        rect(bg,x,215,x+40,255,color,a)
        put(bg,x+59,235,LANG[txt],50,SUB,515,a,limit=limit)
    rect(bg,LEFT,288,W-LEFT,291,LINE,.79)
    a=appear(t,T['total']-.19); b=appear(t,T['ratio']-1.36)
    put(bg,1382,361,LANG['total'],53,SUB,555,a,.5,249)
    put(bg,1680,361,LANG['pue'],53,SUB,555,b,.5,210)
    # The common chart origin and 0.9 px/unit scale guarantee exact comparisons.
    # The non-IT segment is the same 180 pixels in both rows.
    for row,(tag,y0,it,over,tot,rat,iw) in enumerate([
        ('before',461,'before','overhead','total','ratio',900),
        ('after',707,'it','fixed','newtotal','newratio',720)
    ]):
        x=LEFT; v=LANG['values'][row]; y=y0-63
        alpha=appear(t,T[tag]-.27)
        if alpha<=0:continue
        put(bg,LEFT,y0-100,LANG[tag],56,WHITE,585,alpha,limit=830,rise=12)
        p=appear(t,T[it]+(.52 if row==0 else 0),1.15)
        q=appear(t,T[over],.77)
        rect(bg,x,y,x+iw*p,y+126,BLUE)
        rect(bg,x+iw,y,x+iw+180*q,y+126,GOLD)
        # Fixed labels fade in as each bar comes to a rest.
        put(bg,x+iw*.5,y0,v[0],73,INK,660,appear(p,.78,.22),.5,iw-30)
        put(bg,x+iw+90,y0,v[1],64,INK,660,appear(q,.78,.22),.5,153)
        put(bg,1382,y0,v[2],80,WHITE,630,appear(t,T[tot],.65),.5,244,16)
        put(bg,1680,y0,v[3],80,WHITE,630,appear(t,T[rat],.54),.5,232,16)
    # A line projects the end of the original total down to the 200-unit gap.
    gap=appear(t,T['newtotal']+1.13,.64)
    if gap:
        right=LEFT+1080
        for y in range(534,765,20):
            rect(bg,right-2,y,right+2,y+9,SUB,.6*gap)
        dash_y=707
        for z in [right-172,right-1]:rect(bg,z-2,dash_y-15,z+2,dash_y+15,GREEN,gap)
        rect(bg,right-172,dash_y-2,right,dash_y+2,GREEN,gap)
    rect(bg,LEFT,819,W-LEFT,822,LINE,.82)
    # Context shifts from the components to the arithmetic, then to the result.
    formula(bg,'add',stay(t,T['before']-.32,T['ratio']-1.79))
    formula(bg,'divide',stay(t,T['ratio']-1.79,T['ratio']+.03))
    formula(bg,'beforeRatio',stay(t,T['ratio']+.03,T['it']+.35))
    formula(bg,'divide',stay(t,T['it']+.35,T['newratio']-.08))
    formula(bg,'afterRatio',stay(t,T['newratio']-.08,T['denominator']+.69))
    put(bg,960,925,LANG['why'],66,WHITE,565,stay(t,T['denominator']+.69,T['saving']),.5,1690,12)
    final=appear(t,T['saving'],.56)
    if final>0:
        put(bg,LEFT,925,LANG['saved'],76,GREEN,660,final,limit=686,rise=13)
        put(bg,W-LEFT,925,LANG['sameService'],56,SUB,510,final,1,946,13)
    return bg
def compose(i,rack=None):
    t=min(i/FPS,TIMING['final_hold_starts'])
    switch=appear(t,T['before']-.94,.80)
    if switch>=1:return chart(t)
    rack=intro(rack,t)
    if switch<=0:return rack
    return Image.blend(rack,chart(t),switch)
def render(preview=False):
    work=WORK/'racks.mkv'
    first_frames=math.ceil(T['before']*FPS)
    retime=['-vf', f'setpts={first_frames}/207*PTS,tpad=stop_mode=clone:stop_duration=1,fps=30','-frames:v',str(first_frames)] if first_frames!=207 else []
    proc=subprocess.Popen([FF,'-v','error','-threads','2','-i',str(work),*retime,'-f','rawvideo','-pix_fmt',RGB,'-'],stdout=subprocess.PIPE)
    if preview:
        frame_ids=[0,79,158,209,273,356,420,466,521,610,684,739,823,915,1020,1184]
        sheet=Image.new('RGB',(4*480,4*270))
    else:
        target=WORK/'M4S11.mp4'
        enc=subprocess.Popen([FF,'-hide_banner','-loglevel','error','-y','-f','rawvideo','-pix_fmt',RGB,'-s','1920x1080','-r',str(FPS),'-i','-','-an','-vf','scale=out_color_matrix=bt709,format=yuv420p','-c:v','libx264','-threads','3','-crf','16','-preset','fast','-color_primaries','bt709','-colorspace','bt709','-color_trc','bt709','-movflags','+faststart',str(target)],stdin=subprocess.PIPE)
    for i in range(N):
        raw=proc.stdout.read(W*H*3) if i<first_frames else None
        if preview and i not in frame_ids:continue
        frame=compose(i,Image.frombytes('RGB',(W,H),raw) if raw else None)
        if preview:
            j=frame_ids.index(i)
            sheet.paste(frame.resize((480,270),Image.Resampling.LANCZOS),((j%4)*480,(j//4)*270))
        else:
            enc.stdin.write(frame.tobytes())
            if i%300==0:print(i,flush=True)
    assert proc.wait()==0
    if preview:
        sheet.save(WORK/'sheet.jpg',quality=94)
    else:
        enc.stdin.close(); assert enc.wait()==0
        import shutil
        suffix='' if LOCALE=='en' else '.'+LOCALE
        shutil.copyfile(target,OUT/f'M4S11{suffix}.mp4')
        frame.save(OUT/f'M4S11{suffix}.jpg',quality=96,subsampling=0)
        print(N,'frames complete')
if __name__=='__main__': render(preview=len(sys.argv)==2)
