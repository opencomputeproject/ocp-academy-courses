"""Render an original animated comparison from the data table in the drive bay activity."""
import hashlib,json,subprocess as sp,os,re,wave
from pathlib import Path
from functools import lru_cache
import numpy as np
from PIL import Image, ImageDraw, ImageFont
where=Path(__file__).resolve().parent
c=Path(os.environ['COURSE_RUNTIME'])
rows=[list(map(int,r)) for r in re.findall(r'data-band="(\d+)".*?<td>(\d+)</td><td>(\d+)</td>',(c/'resources/bay-lab.html').read_text())]
assert len(rows)==24 and rows[10]==[1000,93,96] and rows[12]==[1600,103,96]
wav=c/'audio/module1/slide_07_bands.wav'
if hashlib.sha256(wav.read_bytes()).hexdigest()!='a55fe32f4e484af7f3f442e48a5e322a7b65e2aa0dcd9f7b8f21e4b68c32e418':raise ValueError('Review timing for changed narration.')
with wave.open(str(wav)) as w:nframes=round(30*w.getnframes()/w.getframerate())
white='#eff7ff';aqua='#66e4f4';lime='#c2f581';light='#b8cce0';base='#0a2036';line='#325271';faint='#5c7893'
w,h=1920,1080
Y,X=np.mgrid[0:h,0:w]
b=(np.exp(-((X-450)**2+(Y-90)**2)/790000)*19+np.exp(-((X-1760)**2+(Y-1000)**2)/420000)*12)
bg=Image.fromarray(np.stack([b*.36+6,b+21,b*1.45+39],axis=2).astype(np.uint8))
@lru_cache(None)
def font(size,wt):
 f=ImageFont.truetype(os.environ['INTER_FONT'],size)
 f.set_variation_by_axes([21,wt]);return f
def ease(t,start,dt=.68):
 u=max(0.,min(1.,(t-start)/dt));return u*u*(3-2*u)
def drawframe(t):
 im=bg.copy();p=ImageDraw.Draw(im)
 def txt(x,y,msg,f=46,color=white,wt=570,anchor='lm'):
  fo=font(f,wt);p.text((x,y),msg,font=fo,fill=color,anchor=anchor)
 def box(x,y,x2,y2,fill,border=None,r=24):p.rounded_rectangle((x,y,x2,y2),r,fill,border,width=3)
 def point(x,y,kind,r):
  x,y,r=map(int,(x,y,r))
  if kind==1:p.ellipse((x-r,y-r,x+r,y+r),aqua)
  else:p.polygon([(x-r,y),(x,y-r),(x+r,y),(x,y+r)],fill=lime)
 txt(96,86,'HDD DYNAMICS     /     TOP MICROPHONE',34,light,660)
 for i,x in [(1,1310),(2,1590)]:
  point(x,87,i,17);txt(x+38,87,'Setup X'+str(i),39,(aqua if i==1 else lime))
 if t<8.76:
  txt(96,195,'Sound across 24 frequency bands',64,white,690)
  def xi(i):return int(232+i*65)
  def yi(v):return int(844-13.6*(v-70))
  for y in [70,80,90,100,110]:
   p.line((209,yi(y),1756,yi(y)),line,width=3);txt(81,yi(y),str(y)+' dB',34,light)
  for k in [0,3,6,10,13,17,20,23]:
   txt(xi(k),900,f'{rows[k][0]:,}',35,light,550,'mm')
  for i in [10,12]:
   if t>5.2 and ease(t,5.2+(i-10)*.65)>.02:
    height=round(555*ease(t,5.2+(i-10)*.65))
    box(xi(i)-30,851-height,xi(i)+30,851,'#244462',faint,11)
  for j in (1,2):
   u=ease(t,.3+.45*j,3.62)*23
   for i,row in enumerate(rows):
    if i>u:break
    x=xi(i);y=yi(row[j]);cold=(aqua if j==1 else lime)
    if i<23:
     v=min(1,u-i)
     p.line((x,y,x+int(65*v),int(y+v*(yi(rows[i+1][j])-y))),cold,width=5)
    point(x,y,j,11 if j==1 else 12)
  txt(975,996,'Band center in hertz (Hz)',43,white,540,'mm')
 else:
  txt(96,195,'Two bands, two different answers',64,white,690)
  x=lambda db:454+int((db-90)*80)
  for i in range(90,106,3):
   p.line((x(i),334,x(i),826),line,width=3)
   txt(x(i),288,str(i)+' dB',38,light,550,'mm')
  for i,(freq,d1,d2) in enumerate([rows[10],rows[12]]):
   if i and t<17.4:continue
   y=432+i*255
   txt(94,y,f'{freq:,} Hz',49,white,640)
   p.line((395,y,1742,y),faint,width=3)
   t1,t2=([10.18,12.88],[19.62,22.12])[i]
   if t>t2:
    v=ease(t,t2,.8);p.line((x(d1),y,x(d1)+(x(d2)-x(d1))*v,y),light,width=6)
   for k,(db,start) in enumerate([(d1,t1),(d2,t2)]):
    v=ease(t,start,.48)
    if v<=.01:continue
    dx=x(db);ink=aqua if k==0 else lime
    point(dx,y,1+k,v*24)
    if v>.2:txt(dx,y-57 if k==0 else y+64,str(db)+' dB',43,ink,660,'mm')
   show=14.8 if i==0 else 24.3
   if t>show:
    lo=1 if d1<d2 else 2;xx=x(min(d1,d2));cl=aqua if lo==1 else lime
    rad=round(29+11*ease(t,show,.45));p.ellipse((xx-rad,y-rad,xx+rad,y+rad),outline=cl,width=3)
    txt(94,y+68,'X'+str(lo)+' lower',36,cl,620)
  message='Compare one band at a time.'
  if 14.8<t<17.4:message='At 1,000 Hz, X1 has the lower reading.'
  elif 17.4<=t<24.35:message='Does that hold at 1,600 Hz?'
  elif 24.35<=t<30.15:message='At 1,600 Hz, X2 has the lower reading.'
  elif t>=30.15:message='Next, measure how much data a drive can read.'
  box(88,883,1832,1025,'#163958')
  txt(960,949,message,49,white,610,'mm')
 return im
if __name__=='__main__':
 F=where.parent/'out';proof=where.parent/'proof'
 for p in [F,proof]:p.mkdir(exist_ok=True)
 for i in [4,7.7,16,23,32]:
  drawframe(i).resize((800,450),Image.Resampling.LANCZOS).save(proof/f'{i}.png')
 drawframe(32).save(F/'bands.jpg',quality=94)
 out=sp.Popen(['ffmpeg','-hide_banner','-loglevel','error','-y','-f','rawvideo','-s','1920x1080','-pix_fmt','rgb24','-r','30','-i','-','-an','-c:v','libx264','-pix_fmt','yuv420p','-g','30','-preset','fast','-crf','17','-movflags','+faststart',str(F/'bands.mp4')],stdin=sp.PIPE)
 cache=None;pixels=None
 for n in range(nframes):
  t=n/30
  if n==0 or n%2==0:pixels=drawframe(t).tobytes()
  out.stdin.write(pixels)
 out.stdin.close()
 assert out.wait()==0
 log=[(4.8,'HDD Dynamics / Top microphone · Setup X1 · Setup X2 · Sound across 24 frequency bands · 70–110 dB · Band center in hertz (Hz) · 100 to 20,000'),(9.5,'Two bands, two different answers · 90–105 dB · 1,000 Hz · Compare one band at a time.'),(16,'93 dB · 96 dB · X1 lower · At 1,000 Hz, X1 has the lower reading.'),(23,'1,600 Hz · 103 dB · 96 dB · Does that hold at 1,600 Hz?'),(26,'X2 lower · At 1,600 Hz, X2 has the lower reading.'),(32,'Next, measure how much data a drive can read.')]
 (proof/'bands-inventory.json').write_text(json.dumps({'bands':[dict(at_seconds=t,text=s) for t,s in log]},indent=2))
 print('frames',nframes)
