"""Render the OCP workstream map."""
import argparse,subprocess as sp,os,math,wave,json,hashlib
from pathlib import Path
from functools import lru_cache
import numpy as np
from PIL import Image, ImageDraw, ImageFont,ImageColor
from pictograms import ssd,disk,security,memory
root=Path(__file__).resolve().parent
wav=Path(os.environ['COURSE_RUNTIME'])/'audio/module1/slide_02_map.wav'
proof=root.parent/'proof'; output=root.parent/'out'
for d in [proof,output]:d.mkdir(exist_ok=True)
with wave.open(str(wav)) as audio:duration=audio.getnframes()/audio.getframerate()
N=round(30*duration)
assert N==1072 and hashlib.sha256(wav.read_bytes()).hexdigest()=='6d376e06b781cc9cfb564ca83f53ed706afa1fe95123e3d482acf3c91070fe94','Check phrase alignment and retime for new narration.'
W,H=1920,1080
yy,xx=np.ogrid[:H,:W]
q=np.exp(-((xx-894)**2+(yy-234)**2)/1100000)*22+np.exp(-((xx-35)**2+(yy-1270)**2)/300000)*11
bg=Image.fromarray(np.stack([q*.27+4,q+19,q*1.6+38],axis=2).astype('uint8'))
aqua='#78e5f6';green='#baf488';text='#f3f9ff';muted='#bad2e2';dim='#83a1b4'
xs=[340,960,1580]
typeface=os.environ['INTER_FONT']
@lru_cache(None)
def font(size,weight):
 f=ImageFont.truetype(typeface,size);f.set_variation_by_axes([26,weight]);return f
def label(draw,x,y,s,size,color=text,weight=620,anchor='mm'):
 draw.text((x,y),s,font=font(size,weight),fill=color,anchor=anchor)
def ramp(t,start,span):
 u=max(0,min(1,(t-start)/span));return u*u*(3-2*u)
def blend(a,b,v):
 return tuple(int(c+(d-c)*v) for c,d in zip(ImageColor.getrgb(a),ImageColor.getrgb(b)))
@lru_cache(180)
def scaled(i,stage,size):
 pic=[ssd,disk,security,memory][i](stage)
 return pic.resize((size,round(size*288/440)),Image.Resampling.LANCZOS)
def put(im,pic,x,y,alpha=1):
 if alpha<=0:return
 mask=pic.getchannel('A')
 if alpha<1:mask=mask.point(lambda a:int(a*alpha))
 im.paste(pic,(int(x-pic.width//2),int(y-pic.height//2)),mask)
def disc(d,x,y,r,c):
 d.ellipse((x-r,y-r,x+r,y+r),fill=c)
headlines=[['Datacenter NVMe','SSD – Feedback'],['Datacenter SAS / SATA','Specifications'],['NVMe Key Management','OCP L.O.C.K.']]
prompts=[['How should a drive','report delays?'],['What usage data','should drives report?'],['Who can access','the encryption key?']]
# Cues are measured from the paced WAV. Begin each highlight during the pause before the words.
spoken=[3.854,14.093,20.804]
activation=[t-.29 for t in spoken]
reveal=[6.55,18.27,20.72]
finish=[13.58,20.30,27.58]
flash_group=28.111
flash_prompt=32.02
samples=[2.85,8.64,19.76,26.41,30.0,34.8]
top='OCP Storage Project'
sub='Three semi-private workstreams'
bottom='High Bandwidth Flash'
scope=['Works with Storage','and other projects']
prompt4=['How can flash keep data','near an AI processor?']
@lru_cache(100)
def lines(msg,size,col,weight,lead):
 fw=font(size,weight)
 fg=Image.new('RGBA',(610,lead*2+26))
 d=ImageDraw.Draw(fg)
 for i,line in enumerate(msg):
  assert fw.getlength(line)<599,(line,fw.getlength(line))
  label(d,305,lead/2+10+lead*i,line,size,col,weight)
 return fg
Y,X=np.ogrid[-183:183,-265:265]
halo=Image.new('RGBA',(530,366),'#2babbf')
halo.putalpha(Image.fromarray((np.exp(-((X/162)**2+(Y/103)**2))*74).astype(np.uint8)))
def frame(t):
 im=bg.copy();p=ImageDraw.Draw(im)
 move=ramp(t,flash_group-.68,.93)
 offset=round(111*(1-move))
 label(p,960,offset+69,top,70,text,700)
 label(p,960,offset+142,sub,45,aqua,560)
 f=ramp(t,0,1.3)
 ty=offset+202
 p.line((960,ty-28,960,ty),aqua,4)
 p.line((960-620*f,ty,960+620*f,ty),aqua,4)
 for i,x in enumerate(xs):
  intro=ramp(t,.65+.34*i,.70)
  active=ramp(t,activation[i],.59)*(1-ramp(t,finish[i]-.22,.6))
  focus=ramp(t,activation[i],.54)
  q=ramp(t,reveal[i],.57)
  if (i==1 or f>.995):
   p.line((x,ty,x,ty+26),aqua,4)
   p.ellipse((x-9,ty+19,x+9,ty+37),outline=aqua,fill=green if active>.2 else '#132a49',width=4)
  if intro==0:continue
  cy=offset+361+int(27*(1-intro))
  stage=int(20*ramp(t,[3.91,16.43,21.36][i],[5.55,2.85,4.23][i]))
  put(im,halo,x,cy,active*intro)
  size=int(329+68*active+(34 if i==0 else 0))
  icon=scaled(i,stage,size)
  put(im,icon,x,cy-(7 if i==0 else 0),intro*(.80+.2*focus))
  y=offset+536+round(18*(1-intro))
  put(im,lines(tuple(headlines[i]),49,text,655,55),x,y,intro*(.86+.14*focus))
  v=int(57*q)
  if v>0:
   p.line((x-v,y+78,x+v,y+78),green,5)
   put(im,lines(tuple(prompts[i]),45,green,560,51),x,y+150+int(19*(1-q)),q)
  if active>.02:
   # Follow the corresponding branch from the shared junction during the spoken introduction.
   u=ramp(t,activation[i],.65)
   px=round(960+(x-960)*u)
   color=blend(aqua,green,active)
   p.line((960,ty,px,ty),color,5)
   if u>.96:p.line((x,ty,x,ty+26),color,5)
   disc(p,px,ty+round(27*ramp(t,activation[i]+.51,.31)),round(8*active),green)
   if active>.6:
    phase=ramp(t,activation[i]+.86,.8)
    r=round(10+phase*12)
    p.ellipse((x-r,ty+27-r,x+r,ty+27+r),outline=blend(green,'#132f46',phase),width=3)
 b=ramp(t,flash_group-.29,.77)
 if b>0:
  y=round(916+(1-b)*340)
  p.rounded_rectangle((48,y-133,1872,y+133),31,'#143852',outline='#34617a',width=2)
  put(im,scaled(3,round(20*ramp(t,28.96,2.28)),358),253,y+7)
  label(p,477,y-63,bottom,52,text,675,'lm')
  for k,line in enumerate(scope):label(p,477,y+4+49*k,line,43,aqua,550,'lm')
  p.line((1152,y-78,1152,y+78),'#46708b',3)
  v=ramp(t,flash_prompt,.84)
  put(im,lines(tuple(prompt4),45,green,590,55),1508,y+int((1-v)*15),v)
 return im
def inventory():
 log=[(.1,top+' · '+sub)]
 for i,title in enumerate(headlines):log.append((round(1.42+i*.34,2),' '.join(title)))
 for i,question in enumerate(prompts):log.append((round(reveal[i]+.60,2),' '.join(question)))
 log+=[(round(flash_group+.50,2),bottom+' · '+' '.join(scope)),(round(flash_prompt+.84,2),' '.join(prompt4))]
 (proof/'map-inventory.json').write_text(json.dumps({'map':[dict(at_seconds=t,text=s) for t,s in sorted(log)]},indent=2,ensure_ascii=False)+'\n')
def sheet():
 montage=Image.new('RGB',(1548,1458),'#071629')
 for n,t in enumerate(samples):
  x,y=12+768*(n%2),14+483*(n//2)
  label(ImageDraw.Draw(montage),x+5,y+18,f'{t:04.2f} s',24,muted,580,'lm')
  montage.paste(frame(t).resize((756,425),Image.Resampling.LANCZOS),(x,y+41))
 montage.save(proof/'review.jpg',quality=94)
 frame(34).resize((750,422),Image.Resampling.LANCZOS).save(proof/'overview.png')
if __name__=='__main__':
 sheet()
 parser=argparse.ArgumentParser();parser.add_argument('--render',action='store_true')
 if parser.parse_args().render:
  frame(34).save(output/'map.jpg',quality=95,subsampling=0)
  cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-s','1920x1080','-pix_fmt','rgb24','-r','30','-i','-','-an','-c:v','libx264','-pix_fmt','yuv420p','-preset','fast','-crf','16','-g','30','-movflags','+faststart',str(output/'map.mp4')]
  proc=sp.Popen(cmd,stdin=sp.PIPE)
  for n in range(N):
   proc.stdin.write(frame(n/30).tobytes())
  proc.stdin.close()
  assert proc.wait()==0
  inventory()
  print('Encoded',N,'frames, end delta (ms)',round(1000*(N/30-duration),3))
