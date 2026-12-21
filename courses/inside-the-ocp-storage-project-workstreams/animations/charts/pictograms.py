"""Original supersampled isometric hardware glyphs. Coordinates are illustrative."""
from PIL import Image,ImageDraw,ImageFilter
import math
from functools import lru_cache
K=3
ink='#061629'; edge='#6eaccc'; white='#e2f7ff'; ice='#76eaff'; mint='#b6ef78'; gold='#ffcd66'
def p(x,y): return (int(round(x*K)),int(round(y*K)))
def start():
 global im,g
 im=Image.new('RGBA',(440*K,288*K));g=ImageDraw.Draw(im)
def poly(points,f,b=None,w=1.3):
 v=[p(x,y) for x,y in points]
 g.polygon(v,f)
 if b:g.line(v+[v[0]],b,max(1,int(w*K)),joint='curve')
def stroke(points,c,w=2):
 g.line([p(x,y) for x,y in points],c,int(w*K),joint='curve')
def ring(x,y,w,h,c,b=None,r=1.5):
 g.ellipse([p(x-w,y-h),p(x+w,y+h)],c,b,int(K*r))
def rect(x,y,w,h,c,rad=0,bd=None,bw=1):
 g.rounded_rectangle([p(x,y),p(x+w,y+h)],rad*K,fill=c,outline=bd,width=int(bw*K))
def iso(x,y,w,l,z,colors,line=None,tilt=.41):
 # origin is frontmost vertex
 a=(x,y);b=(x+w,y-w*tilt);c=(x+w-l,y-(w+l)*tilt);d=(x-l,y-l*tilt)
 T=lambda v:(v[0],v[1]+z)
 poly([a,d,T(d),T(a)],colors[1],line)
 poly([a,b,T(b),T(a)],colors[2],line)
 poly([a,b,c,d],colors[0],line)
 return lambda i,j:(x+i-j,y-(i+j)*tilt)
def close():
 return im.resize((440,288),Image.Resampling.LANCZOS)
def chip(P,i,j,w,l,z,screen=False):
 x,y=P(i,j);y-=z
 Q=iso(x,y,w,l,z,('#183659','#102741','#081b32'),edge)
 stroke([Q(5,l-5),Q(w-5,l-5),Q(w-5,5)],'#33678b',1.3)
 ring(*Q(w-7,8),2.5,1.5,mint)
 if screen:
  for k in range(4):stroke([Q(8,12+k*4),Q(w-10-7*(k==3),12+k*4)],ice,1.5)
@lru_cache(None)
def ssd(frame):
 start()
 P=iso(114,228,263,84,11,('#118e88','#07575f','#063445'),ice)
 # corner scallop, flash packages, signal traces and gold card edge
 for j in [7,77]:
  for i in range(28,250,15):ring(*P(i,j),2,1.15,'#73ded7')
 for j in [10,12,14,70,72]:stroke([P(30,j),P(185,j),P(191,j-4),P(249,j-4)],'#92e3c2',1.2)
 for j in [3,22]:
  w=13 if j==3 else 57
  x,y=P(261,j)
  Q=iso(x,y,24,w,6,('#a36c31','#9f6631','#604722'),gold)
  for k in range(2,w,4):stroke([Q(4,k),Q(23,k)],'#ffe7a6',2.1)
 for i in [6,12,18]:stroke([P(i,20),P(i,64)],'#f7cf72',2.5)
 for k,i in enumerate([26,89,152]):
  amt=frame/20
  height=9+max(0,math.sin(amt*math.pi*2.0-k*1.15))*14*math.sin(math.pi*amt)
  chip(P,i,17,56,49,height)
 for i in [217,236]:
  for j in [22,50]:
   x,y=P(i,j)
   iso(x,y-3,12,12,3,('#ffd47a','#a46e3c','#5d462b'),None)
 ring(*P(14,42),11,7,gold,white)
 ring(*P(14,42),7,4,ink)
 for j in [26,57,62]:
  stroke([P(214,j),P(218,j),P(223,j-4),P(258,j-4)],'#b1ffcc',1.5)
 return close()
@lru_cache(None)
def disk(frame):
 start()
 P=iso(180,224,203,142,42,('#aacbe3','#386284','#1d415f'),edge,.4)
 for z in [26,35]:
  stroke([(39,167+z),(180,224+z),(382,143+z)],ink,2)
 Q=iso(180,219,194,133,5,('#cae2ef','#6696b7','#386485'),white,.4)
 for i in [11,181]:
  for j in [11,122]:
   ring(*Q(i,j),5.5,3.6,'#13385b',white,1)
 for i in [21,87,146]:
  x,y=P(i,0)
  ring(x,y+14,5,4,'#061829',edge)
 # inset blue status panel
 x,y=Q(20,21)
 R=iso(x,y-2,132,91,2,('#143756','#7ba1bd','#6097b8'),'#6592b5',.4)
 for j in [19,39,59,79]:stroke([R(6,j),R(126,j)],'#2b5571',1.5)
 # contact strip on front end
 poly([(52,184),(136,218),(136,234),(52,201)],'#071d32','#6084a5')
 for i in range(14):
  x=59+i*5.1;y=188+i*2.05
  if i!=5:stroke([(x,y),(x,y+11)],gold,3)
 for j in [44,54,63,73,83,93]:
  stroke([Q(164,j),Q(181,j)],'#587d95',2)
 # data bars, never a numerical measurement
 for j,h in enumerate([30,51,38,83]):
  step=max(0,min(1,(frame/20*1.75-j*.21)*1.4))
  if step>0: iso(*[q-h*step*(k==1) for k,q in enumerate(R(11+29*j,26))],18,28,h*step,('#ddffc6','#92d16c','#548e57') if j==3 else ('#b8fbff','#56d7e7','#2688af'),None,.4)
 return close()
@lru_cache(None)
def security(frame):
 start()
 P=iso(214,229,139,131,23,('#17436c','#112c50','#081c37'),edge,.46)
 for i in range(11,130,13):
  for a,b in [(P(i,0),P(i,-14)),(P(0,i),P(-14,i))]:
   stroke([(a[0],a[1]+12),(b[0],b[1]+12),(b[0],b[1]+19)],'#8db9cb',5)
 Q=iso(214,216,124,116,8,('#1f5377','#203d5c','#102d52'),ice,.46)
 for i in [13,28,43]:
  stroke([Q(i,9),Q(i,22),Q(i+8,30),Q(i+8,43)],'#6bcddb',2)
  ring(*Q(i,9),2.2,1.4,white)
 # A key diagram standing above an electronic device
 dy=math.sin(math.pi*(frame/20))*14
 def point(v,z=0):
  x,y=v;theta=-.43
  return 134+x*math.cos(theta)-y*math.sin(theta),125-dy+x*math.sin(theta)+y*math.cos(theta)+z
 shape=[(33,-14),(199,-14),(214,0),(207,10),(200,10),(200,33),(181,33),(181,17),(164,17),(164,39),(142,39),(142,15),(32,15)]
 for off,bg,border in [(12,'#a96a28','#824e25'),(7,'#cc8731','#ebad49'),(0,'#ffda72','#fff1ac')]:
  poly([point(v,off) for v in shape],bg,border,2)
  ring(*point((0,0),off),54,54,bg,border,2)
 ring(*point((0,0)),36,36,'#ab6423','#ffeaae',3)
 ring(*point((0,0),4),29,29,'#10314f','#db9d3a',2)
 stroke([point((49,-5)),point((196,-5))],'#b87927',4)
 stroke([point((49,-1)),point((196,-1))],'#fff1a1',3)
 return close()
@lru_cache(None)
def memory(frame):
 start();v=frame/20
 P=iso(215,235,169,159,15,('#318b89','#1d666c','#165761'),ice,.425)
 for x in range(14,166,12):
  for xx,yy in [P(x,4),P(4,x)]:ring(xx,yy,4,2.5,gold)
 for j in range(4):
  shift=(1-v)*(j+1)*8
  Q=iso(215,208-j*24-shift,125,118,15,('#9acfea','#4887a9','#305974') if j==3 else ('#367896','#284c75','#132e54'),ice,.425)
  for i in range(4,120,10):
   for t in [Q(i,0),Q(0,i)]:stroke([(t[0],t[1]+3),(t[0],t[1]+11)],'#82fbe3' if i%3 else gold,2.5)
  if j==3:
   for x in (8,65):
    for y in (8,62):
     q=Q(x,y)
     iso(q[0],q[1]-4,50,47,4,('#17406a','#366387','#16354e'),'#a6eff6',.425)
 return close()
