"""Row B, 1920 x 1080. Render a single narration-length pass from timed scenes.
Python 3, Pillow, PyAV and ffmpeg with libx264. See README for the source plates.
"""
from pathlib import Path
import os, math, json, argparse, subprocess, functools, wave
from PIL import Image, ImageDraw, ImageFont
import av

ROOT=Path(__file__).resolve().parents[1]
C=json.loads((ROOT/'course.json').read_text())
out=ROOT/'figures'
white='#FFFFFF'; ink='#30363B'; graphite='#5F6062'; dark='#343895'; green='#8DC63F'; leaf='#50791B'; pale='#E7F1DA'; gray='#DDE3E1'; fog='#F4F6F5'; edge='#A2ADA9'; blue='#2474C4'; red='#C8453D'; amber='#A95B14'; gold='#F6B71C'
fonts=Path(os.getenv('COURSE_FONTS','/Applications/Microsoft PowerPoint.app/Contents/Resources/DFonts'))
@functools.lru_cache(None)
def font(size,bold):
    filename='Franklin Gothic '+('Demi' if bold else 'Book')+'.ttf'
    return ImageFont.truetype(str(fonts/filename),size)
def fresh(bg=white):
    global im,d
    im=Image.new('RGB',(1920,1080),bg); d=ImageDraw.Draw(im)
def text(x,y,value,size=54,color=ink,align='l',bold=True,width=None,record=True):
    size=int(size);value=str(value)
    if record: labels.setdefault(value,round(t,2))
    if width:
        while d.textlength(value,font=font(size,bold))>width and size>33:size-=1
    anchor=align+'m'
    x0,y0,x1,y1=d.textbbox((x,y),value,font=font(size,bold),anchor=anchor)
    assert x0>=0 and y0>=0 and x1<1920 and y1<1080,(value,x0,y0,x1,y1)
    d.text((x,y),value,anchor=anchor,font=font(size,bold),fill=color)
def line(x,y,u,v,c=ink,w=4): d.line((x,y,u,v),c,w)
def rect(x,y,w,h,c,r=0,stroke=None,lw=2):
    if min(w,h)>.1:d.rounded_rectangle((x,y,x+w,y+h),radius=r,fill=c,outline=stroke,width=lw)
def circ(x,y,r,c,st=None,lw=2):d.ellipse((x-r,y-r,x+r,y+r),fill=c,outline=st,width=lw)
def poly(points,c,st=None):d.polygon(points,fill=c,outline=st)
def smooth(t0,dt=1.25):
    a=max(0,min(1,(t-t0)/dt));return a*a*(3-2*a)
def scale(t0,dt=1.25):return min(1,max(0,(t-t0)/dt))
def dim(x,y,u,v,label,x0,y0,align='m',col=leaf):
    line(x,y,u,v,col,5)
    for xx,yy in [(x,y),(u,v)]:
        if x==u:line(xx-16,yy,xx+16,yy,col,5)
        else:line(xx,yy-16,xx,yy+16,col,5)
    text(x0,y0,label,47,col,align)
def rack(x,b,w,h,kind=0,live=True):
    y=b-h;a=w*.23;j=a*.53
    poly([(x,y),(x+a,y-j),(x+w+a,y-j),(x+w,y)],'#C5CCCA',graphite)
    poly([(x+w,y),(x+w+a,y-j),(x+w+a,b-j),(x+w,b)],'#454B4B',graphite)
    rect(x,y,w,h,'#676E6F',3,ink)
    if kind==1:
        rect(x+w*.06,y+9,w*.88,h-18,'#ADB6B4')
        for k in range(3):
            yy=y+h*(.1+k*.28)
            rect(x+w*.13,yy,w*.74,h*.225,'#E3E8E5',4,graphite)
            path=[(x+w*.57,yy+h*.03),(x+w*.43,yy+h*.115),(x+w*.55,yy+h*.115),(x+w*.45,yy+h*.19)]
            d.line(path,leaf,max(3,int(w/32)))
    elif kind==2:
        for k in range(3):
            yy=y+h*(k+.5)/3
            r=min(w*.38,h*.14)
            circ(x+w*.5,yy,r,ink,edge,3)
            for i in range(6):
                a=i*math.pi/3+t*3.6
                poly([(x+w*.5,yy),(x+w*.5+math.cos(a)*r*.82,yy+math.sin(a)*r*.82),(x+w*.5+math.cos(a+.55)*r*.72,yy+math.sin(a+.55)*r*.72)],gray)
            circ(x+w*.5,yy,r*.16,green)
    else:
        n=8 if h>220 else 5
        for k in range(n):
            yy=y+.045*h+.91*h/n*k
            rect(x+.073*w,yy,w*.854,.8*h/n,ink,3)
            for i in [.27,.5,.73]:line(x+w*.12,yy+i*.8*h/n,x+w*.72,yy+i*.8*h/n,'#788384',max(1,int(h/190)))
            circ(x+w*.837,yy+.40*h/n,max(2.5,.023*w),green if live else graphite)
def slab(x,y,w,h):
    a=h*.9
    poly([(x,y),(x+w,y),(x+w+a,y+h),(x+a,y+h)],fog,edge)
    for i in range(1,17):
        dx=x+i*w/17;line(dx,y,dx+a,y+h,gray,2)
    for i in range(1,4):line(x+i*a/4,y+h*i/4,x+w+i*a/4,y+h*i/4,gray,2)
def trace(points,c,progress=1,width=14):
    length=[math.dist(a,b) for a,b in zip(points,points[1:])]
    left=sum(length)*progress
    for ((x,y),(u,v)),n in zip(zip(points,points[1:]),length):
        k=min(1,left/max(n,1));line(x,y,x+(u-x)*k,y+(v-y)*k,c,width)
        circ(x,y,width//2,c);circ(x+(u-x)*k,y+(v-y)*k,width//2,c)
        left-=n
        if left<=0:break
def pulse(points,start,period=2):
    length=[math.dist(a,b) for a,b in zip(points,points[1:])]
    dist=sum(length)*((t-start)%period)/period
    for ((x,y),(u,v)),n in zip(zip(points,points[1:]),length):
        if dist<=n:
            circ(x+(u-x)*dist/n,y+(v-y)*dist/n,6,white);break
        dist-=n
def meter(x,y,w,h,ratio,limit=None,col=green):
    rect(x,y,w,h,gray,6)
    rect(x,y,w*min(ratio,limit if limit else 1),h,col,5)
    if limit!=None:
        xx=x+w*limit
        if ratio>limit:rect(xx,y,(ratio-limit)*w,h,gold,4)
        line(xx,y-17,xx,y+h+17,ink,5)
def bore(x,y,r):
    circ(x,y,r+21,gray,graphite,3);circ(x,y,r+12,'#F2F4F5',edge,3);circ(x,y,r,'#D7E7F8',blue,5)
    line(x-r+5,y,x+r-5,y,blue,4)
    for v in [-1,1]:
        line(x+v*(r-8),y+10,x+v*(r-8),y-10,blue,4)
def plate(sec):
    global im,d,decoder,decoded,video,index,previous,stored
    if decoder is None:
        decoder=av.open(str(source));video=decoder.streams.video[0];decoded=decoder.decode(video=0)
    at=max(0,min(round(sec*float(video.average_rate)),video.frames-1))
    if at<index:
        decoder.seek(0);decoded=decoder.decode(video=0);index=-1
    if at!=index:
        while index<at:fr=next(decoded);index+=1
        stored=fr.to_image()
    im=stored.copy();d=ImageDraw.Draw(im)
def remap(cues):
    for (a,x),(b,y) in zip(cues,cues[1:]):
        if t<=b:return x+(y-x)*scale(a,b-a)
    return cues[-1][1]
def s13():
    fresh()
    slab(110,775,1500,157)
    text(100,75,'Row B',58,dark)
    text(1810,75,'Replacement rack' if t<9 else 'Upstream power' if t<20.5 else 'Shared coolant paths' if t<27 else 'Access and service' if t<31.8 else 'Hall connections',56,ink,'r')
    x0=423
    if t>=27 and t<31.8:
        poly([(220,824),(1650,824),(1740,924),(310,924)],pale,leaf)
        text(982,872,'Keep the service aisle clear',48,leaf,'m')
    for i in range(7):
        x=x0+155*i
        if i!=2:rack(x,806,132,350)
    arrival=smooth(.7,3.3); dock=smooth(4,1.7)
    x=x0+155*2
    if t<4.0:
        rect(x-4,455,143,360,None,5,green,5)
    rack(x-571*(1-arrival),806+130*(1-dock),132,350)
    rect(x-5-571*(1-arrival),450+130*(1-dock),143,363,None,6,dark,6)
    if t<9:text(880,999,'Same width   ·   New power and flow requirements',52,dark,'m')
    if t>=9:
        rect(408,195,1130*smooth(9),42,graphite,7)
        rect(412,205,1120*smooth(9),10,green)
        for i in range(7):
            xx=x0+155*i+63
            line(xx,234,xx,234+209*smooth(10+i*.08),leaf if i==2 else graphite,10)
        text(973,149,'Row busway',44,graphite,'m')
        trace([(407,216),(230,216),(230,318)],leaf,smooth(13,2),13)
        if t>14.8:
            rect(88,314,284,137,fog,12,edge)
            text(230,365,'Hall',51,ink,'m');text(230,414,'supply',45,ink,'m')
        if t<20.5:text(952,1000,'How much power is available upstream?',52,leaf,'m')
    if t>=20.5:
        for shift,c in [(0,blue),(56,red)]:
            yy=303+shift
            line(1594,yy,1594-1195*smooth(20.5+shift/90,1.5),yy,c,20)
            for i in range(7):
                xx=x0+i*155+33+shift
                line(xx,yy,xx,yy+(445-yy)*smooth(22+i*.09),c,12)
            if t>23:
                trace([(1594,yy),(1670+shift,yy),(1670+shift,451)],c)
                pts=[(1670+shift,441),(1670+shift,yy),(x+33+shift,yy),(x+33+shift,440)]
                pulse(pts if not shift else pts[::-1],23,2.7)
        if t>=23:
            rect(1565,448,274,148,fog,12,edge)
            text(1702,503,'Heat',46,ink,'m');text(1702,555,'rejection',46,ink,'m')
        if t>=31.8:
            trace([(230,450),(230,637)],leaf,smooth(31.8))
            text(230,687,'Utility',44,ink,'m')
            text(968,995,'Confirm supply, heat rejection and access together',50,dark,'m')
        elif t<27:text(957,997,'Supply to the rack  /  Return to the manifold',49,graphite,'m')

def s23():
    if t<24.45:
        plate(1+12.5*smooth(0,15.5))
        rect(0,0,1920,286,white)
        text(92,84,'Trip 1    /    Rack',60,dark)
        text(92,190,'8,000 lb'+('  +  1,200 lb' if t>=13 else '')+('  =  9,200 lb' if t>=18.8 else ''),65,ink)
        if t>=7.8:
            text(1812,84,'Lift rating    9,000 lb',54,ink,'r')
            label='200 lb over   /   Stop' if t>=20.6 else 'Which trip is over?' if t>=10 else 'Check the load'
            text(1812,190,label,58,amber if t>=20.6 else graphite,'r')
            meter(1090,246,725,24,(8000+1200*smooth(13))/10000,.9)
    elif t<35.5:
        fresh()
        text(88,91,'Trip 2    /    Sidecar',62,dark);text(1823,91,'Lift rating    9,000 lb',54,ink,'r')
        slab(97,809,1550,129)
        x=196+485*smooth(24.6,4.7)
        rect(604,304,432,60,graphite,6)
        for xx in (616,1000):rect(xx,358,23,470,edge)
        rect(568,835,485,30,graphite)
        for a in (x+25,x+207):circ(a,819,16,ink)
        rect(x-12,770,267,35,leaf,4)
        rack(x,770,198,360,1)
        text(1142,352,'7,000  +  1,200 lb',54)
        if t>26.2:
            text(1142,458,'8,200 lb',80,leaf)
            meter(1142,535,629,45,.82*smooth(26.2),.9)
        if t>=29:text(1142,677,'800 lb below rating',52,leaf)
        if t>=30.3:text(958,995,'Verify wheel loads, platform, threshold and turns',49,graphite,'m')
    else:
        plate(remap([(35.5,23),(38.7,25.6),(41,31.5),(46,41),(52,44)]))
        rect(0,0,1920,281,white)
        text(92,79,'Installed pair' if t>39 else 'After an alternative rack route is verified',59,dark)
        text(92,188,'8,000 lb  +  7,000 lb  =  15,000 lb' if t>39 else 'Separate deliveries',66,ink)

def s24():
    fresh()
    if t<22:
        text(134,105,'Structural load footprint' if t<9.5 else 'Space in the row',64,dark)
        text(1799,105,'§4.1' if t<9.5 else 'Table 1',50,graphite,'r')
        if t<9.5:
            x,y=431,269;w,h=336,576
            rect(x,y,w,h,gray,8,ink,5)
            for i in range(9):
                rect(x+32,y+34+56*i,w-64,30,graphite,5)
                for j in range(8):rect(x+49+j*30,y+40+56*i,13,18,edge,2)
            rect(x+5,y+h-32,w-10,27,leaf,1)
            rect(x,y,w,h*smooth(1,2),None,4,green,8)
            dim(x-65,y,x-65,y+h,'48 in',x-102,y+h/2,'r')
            dim(x,y+h+65,x+w,y+h+65,'28 in',x+w/2,y+h+119)
            text(990,399,'Single rack',61,ink)
            text(990,531,'8,000 lb',105,dark)
            text(990,670,'Load design target',50,graphite,'l',False)
        else:
            rect(349,249,454,640,fog,2,edge,4)
            depth=454-148*smooth(19.5,2)
            rect(349,249,depth,640,'#879392',5,graphite,4)
            for j in range(15):
                rect(378,274+39*j,depth-57,24,'#636C6D',3)
                line(395,283+39*j,349+depth-51,283+39*j,edge,3)
            rect(349,249,24,640,dark)
            dim(349,933,803,933,'71 in',576,995)
            dim(277,249,277,889,'100 in',231,569,'r')
            text(1018,350,'Row envelope',66,dark)
            text(1018,473,'Minimum dimensions in Table 1',47,ink,'l',False)
            text(1018,570,'Cabinet depth can vary',48,ink,'l',False)
            if t>19.6:text(1018,703,'Keep the fronts aligned',48,leaf)
    else:
        text(96,79,'Plan view    /    Rack fronts aligned to the cold aisle' if t<38 else 'Transport access    /    Verify the loaded route',57,dark)
        x=408;y=160;w=125;h=213
        rect(402,378,889,236,'#E7EFF8');rect(402,839,889,162,'#F8EBE8')
        for k in range(7):
            xx=x+k*126
            for row in [0,1]:
                short=80 if row and k==3 else 0
                yy=y if row==0 else 619
                rect(xx,yy,w-5,h-short,'#869190',4,ink,2)
                for j in range(4):rect(xx+15,yy+39+j*21,w-35,9,graphite,1)
                rect(xx,yy if row else yy+h-14,w-5,14,dark)
        text(844,496,'Cold aisle',51,blue,'m')
        dim(1344,373,1344,619,'82 in',1383,495,'l')
        text(842,922,'Hot aisle',51,red,'m')
        if t>=27.5:dim(1344,832,1344,994,'54 in',1385,913,'l')
        if t>=30.8:
            rect(785,752,123,80,None,3,amber,5)
            if t<38:
                line(919,793,1508,793,amber,4)
                text(1527,793,'Filler panel' if t>=34 else 'Gap',49,leaf if t>=34 else amber)
            if t>=34:rect(788,755,117,74*smooth(34,1.1),green)
        if t>=38:
            rect(52,156,323,844,fog,5)
            for side in [60,358]:line(side,166,side,990,edge,4)
            sy=197+527*smooth(38,6)
            rect(122,sy,171,239,graphite,12)
            rect(136,sy+23,143,193,edge,8)
            for j in range(5):line(159,sy+65+25*j,255,sy+65+25*j,graphite,7)
            text(1590,204,'12 ft',70,dark,'m')
            text(1590,286,'§4.2 recommendation',43,graphite,'m')
            text(1590,349,'Table 1 minimum',43,graphite,'m')
def s26():
    fresh()
    text(90,80,'Tenant request',54,graphite)
    text(1820,80,'1,000 kW',65,dark,'r')
    for j,(lab,n,yy) in enumerate([('First space',10,411),('Row B',8,804)]):
        xx=352;w=n*142
        text(77,yy-135,lab,51,dark)
        slab(xx-23,yy-37,w+15,67)
        for i in range(n-1):rack(xx+14+i*w/(n-1),yy,108,175)
        dim(xx,yy+52,xx+w,yy+52,str(n*4)+' ft',185,yy+51)
        if j==0 or t<23:
            text(xx,yy-247,'25 kW/ft',46,graphite)
        if j==0 and t>=11:text(1764,yy-247,'40 × 25  =  1,000 kW',54,leaf,'r')
        if j and t>=15:
            if t<23:
                text(1486,yy-247,'32 × 25  =  800 kW',54,leaf,'r')
                if t>18:
                    rect(1508,yy-186,269,184,fog,4,edge)
                    text(1644,yy-119,'200 kW',53,amber,'m')
                    text(1644,yy-60,'gap',45,amber,'m')
            elif t<35:
                text(352,yy-247,'1,000 kW  ÷  32 ft',51,dark)
                if t>26.6:text(1489,yy-247,'31.25 kW/ft',58,leaf,'r')
                rect(352,yy+46,1136*smooth(23,2),13,green,4)
                if t>29:text(1672,yy-95,'+25%',76,dark,'m')
            else:
                text(353,yy-247,'800 kW here',51,leaf)
                text(1670,yy-247,'200 kW',50,leaf,'m')
                slab(1503,yy-32,279,66)
                for i in range(2):rack(1533+i*132,yy+87*(1-smooth(35.1,1.5)),101,182)
    text(971,974,'Compare the same allowance per foot' if t<18 else 'Where will 200 kW go?' if t<23 else 'Option 1    /    Check higher power and cooling density' if t<35 else 'Option 2    /    Verify capacity in a second row',51,ink,'m')
def s33():
    fresh()
    text(106,87,'Row B    /    32 ft',62,dark);text(1815,87,'800 kW allocated',58,ink,'r')
    slab(140,488,1574,81)
    for i in range(7):
        x=190+220*i
        rack(x,521,158,239 if i!=2 else 270)
    if t>=10:
        rect(648,220,113,319,None,4,green,7)
        text(702,167,'2 ft  ×  350 kW/ft',48,leaf,'m')
    dim(164,580,1732,580,'32 feet',946,643)
    if t<10:
        text(946,797,'800 kW  ÷  32 ft  =  25 kW/ft',78,dark,'m')
        text(946,934,'Would each foot draw the same power?',52,graphite,'m',False)
    else:
        x=164;w=1568
        rect(x,765,w,67,gray,5)
        k=smooth(13.9,2.6)
        rect(x,765,w*.875*k,67,green,5)
        if t>=20.9:rect(x+w*.875,765,w*.125*smooth(20.9,.7),67,dark,4)
        text(x,709,'700 kW in 2 ft' if t>=15 else 'Power used by the peak section',50,leaf)
        if t>=17.8:text(1730,709,'100 kW for 30 ft' if t>=20.9 else 'Remaining power?',49,dark,'r')
        text(957,951,'One short section can use most of the power budget' if t<26 else 'Blended baseline   25 kW/ft      ·      Local peak   350 kW/ft' if t<39 else '2027 expectation   125 kW/ft     ·     Peak target   350 kW/ft',52,ink,'m')
def s35():
    fresh()
    if t<30.5:
        for side,x in enumerate([490,1430]):
            text(x,84,'Shared source' if side==0 else 'Two sources',59,dark,'m')
            for j in range(1+side):
                cx=x if not side else x-201+j*402
                off=t>=(11 if not side else 20.6) and j==0
                col=graphite if off else leaf
                rect(cx-141,175,282,112,fog,13,col,4)
                text(cx,229,('A' if not j else 'B')+('   OFF' if off else '   ON'),50,col,'m')
            for i in range(4):
                px=x+(i-1.5)*201
                cx=x if not side else x-201+(i//2)*402
                dead=t>=(11 if not side else 20.6) and (not side or i<2)
                path=[(cx,290),(cx,388),(px,388),(px,552)]
                trace(path,edge,1,16)
                if not dead:
                    trace(path,leaf,smooth(.3+side*.5,2),16)
                    if t>=2.8:pulse(path,0,2.6)
                rect(px-71,547,142,219,fog,7,graphite,4)
                rect(px-55,565,110,53,graphite,4)
                circ(px,591,14,gray if dead else green)
                for level in range(4):line(px-41,647+level*24,px+41,647+level*24,edge,8)
                text(px,823,'B'+str(i+1),45,graphite,'m')
            text(x,951,('0 of 4 energized' if not side else '2 of 4 energized') if t>=(11 if not side else 20.6) else '4 of 4 energized',51,amber if (t>11 and not side) else leaf,'m')
        line(960,149,960,968,gray,3)
        if t>=24:text(1430,1034,'Remaining capacity unknown',41,ink,'m')
    else:
        text(99,86,'Hall minimum    /    4 power blocks',60,dark)
        text(1820,88,'Row distribution',51,graphite,'r')
        slab(283,822,1282,104)
        for i in range(7):rack(336+i*177,859,139,336)
        for j in range(4):
            if j>1 and t<37.5:continue
            y=405-j*65
            rect(270,y,1333*(1 if j<2 else smooth(37.5+.25*j,1.2)),38,'#B6BFBA',6,graphite,3)
            line(279,y+16,279+1310*(1 if j<2 else smooth(37.5+.25*j,1.2)),y+16,green,8)
        for k in range(7):
            x=402+177*k
            line(x,433, x,500,graphite,8)
        text(955,990,'Two busways' if t<37.5 else 'Four busways    /    Same upstream supply',54,ink,'m')

def s36():
    if t<13.3:
        plate(t+1.2)
        rect(0,0,1920,159,white);rect(0,135,825,74,white)
        text(83,76,'CDU    /    Coolant distribution unit',56,dark)
        text(1830,76,'Follow the heat',54,graphite,'r')
        return
    fresh()
    if t<28.6:
        text(105,92,'Mixed cluster    /    2028',65,dark)
        text(1800,95,'Two cooling capabilities',50,graphite,'r')
        for i in range(7):
            x=419+154*i
            rack(x,500,118,239 if i!=4 else 192)
            path=[(x+38,252),(x+38,200),(x+120,200)]
            if i<4:line(x+38,188,x+38,252,blue,11)
            else:line(x+38,188,x+38,310 if i==4 else 252,graphite,11)
        line(238,185,964,185,blue,16)
        line(1072,185,1647,185,graphite,16)
        for i,(name,num,col,mark) in enumerate([('Liquid',25,blue,15.2),('Air',15,graphite,18.2)]):
            y=635+137*i
            text(102,y,name,59,col)
            meter(355,y-30,947,60,num/25*smooth(mark),None,col)
            if t>mark:text(1413,y,f'Up to {num} kW/ft',52,ink)
        text(960,944,'How much can each system handle?' if t<23.5 else 'The equipment load still needs to be measured',51,ink,'m')
    else:
        text(100,87,'Row B    /    Local peak',66,dark)
        text(1814,87,'Heat from one foot of row',50,graphite,'r')
        rack(211,780,253,487)
        for j,(value,col) in enumerate([('Liquid',blue),('Air',graphite)]):
            y=369+j*266
            path=[(530,y),(712,y),(794,y)]
            trace(path,col,smooth(30+j),20)
            if t>32:pulse(path,31,1.5)
            text(846,y-41,value,52,col)
            if t>=35+3*j:
                text(1658,y-41,'335 kW' if j==0 else '15 kW',62,ink,'r')
                meter(850,y+27,804,44,(335 if j==0 else 15)/350*smooth(35+3*j),None,col)
        if t>32:text(355,211,'350 kW',70,dark,'m')
        xx=169;w=1580
        if t>=39.5:
            rect(xx,848,w,54,gray,5)
            rect(xx,848,w*335/350*smooth(39.5),54,blue,5)
            rect(xx+w*335/350,848,w*15/350*smooth(40.7,.55),54,graphite,4)
            text(960,982,'335 liquid  +  15 air  =  350 kW/ft',64,dark,'m')
        else:text(960,946,'Where does this heat go?',57,ink,'m')
def cold_loop():
    fresh()
    text(102,95,'Two cold plates in series',66,dark)
    text(1816,95,'Example cooling loop',45,graphite,'r')
    for j,x in enumerate([575,1345]):
        rect(x-221,285,442,438,'#394145',28)
        rect(x-208,278,416,425,'#858e85',26)
        rect(x-191,295,382,392,'#c2cbc5',17)
        for dx in [-163,163]:
            for dy in [325,656]:
                circ(x+dx,dy,13,graphite)
                line(x+dx-9,dy,x+dx+9,dy,white,3)
        rect(x-145,326,290,327,'#f3f5f4',16,'#909999',4)
        for k in range(18):
            line(x-135+16*k,340,x-135+16*k,640,gray,5)
        text(x,798,'Chip '+str(j+1),54,ink,'m')
    text(175,393,'Supply',49,blue,'m')
    text(1743,393,'Return',49,red,'m')
    def bends(x):
        return [(x-114,487),(x-114,371),(x-38,371),(x-38,604),(x+38,604),(x+38,371),(x+114,371),(x+114,487)]
    first=bends(575);second=bends(1345)
    pieces=[([(76,487),first[0]]+first[1:4],blue),([first[3]]+first[4:]+second[:4],'#A24749' if t>=27 else '#6B7092'),([second[3]]+second[4:]+[(1842,487)],red)]
    for points,c in pieces:
        trace(points,white,1,43)
        trace(points,c,1,31)
    for x in [192,960,1739]:
        poly([(x-12,459),(x+24,487),(x-12,515)],white)
    route=[(76,487)]+first+second+[(1842,487)]
    for k in range(14):pulse(route,23.5+.42*k,5.88)
    if t>=26:
        text(960,355,'Warmer water',46,red,'m')
        line(960,392,960,455,red,4)
    if t>=29:
        rect(1107,255,476,503,None,32,green,8)
    text(960,956,'Water picks up heat at each chip' if t<29 else 'The second chip receives water warmed by the first',56,dark,'m')
def water_rise():
    fresh()
    text(100,89,'Same heat into water',63,dark)
    text(1818,89,'300 kW per rack',59,ink,'r')
    for j,at in enumerate([34.6,39.4]):
        if t<at:continue
        y=360+j*337
        text(105,y-35,'Rack '+('B' if j else 'A'),63,ink)
        text(105,y+46,'+9.6°C' if j else '+14.3°C',62,red)
        x=478
        rect(x,y-85,942,170,'#f1f4f4',14,edge,3)
        for k in range(6):
            xx=x+54+k*166
            rect(xx,y-132,115,43,graphite,6)
            for i in range(5):
                u=xx+11+23*i
                line(u,y-125,u,y-95,edge,6)
        # Equal volume packets in equal length pipes. B transports 50% more per second.
        speed=1.5 if j else 1
        for k in range(9):
            f=(k/9+(t-34.6)*.154*speed)%1
            color='#%02x%02x%02x'%tuple(round(a+(b-a)*f/speed) for a,b in zip((36,116,196),(200,69,61)))
            circ(x+44+854*f,y,33,color)
            circ(x+34+854*f,y-11,7,white)
        if j==0:
            text(477,188,'Inlet',43,blue)
            text(1420,188,'Outlet',43,red,'r')
        if t>=45:
            text(1818,y-37,'450 L/min' if j else '300 L/min',61,dark,'r')
            text(1818,y+44,'1.5 L/min/kW' if j else '1 L/min/kW',47,graphite,'r')
    text(960,920,'Smaller rise per liter   →   More liters per minute' if t>=42 else 'How much can the water warm up?',58,dark,'m')
    text(960,1013,'Water example   ·   Temperature rises are illustrative',42,graphite,'m',False)
def s37():
    if t<5:
        fresh()
        text(960,99,'Same heat into water',63,dark,'m')
        for i,x in enumerate([552,1368]):
            rack(x-140,746,239,420)
            text(x,255,'Rack '+('B' if i else 'A'),58,ink,'m')
            text(x,838,'300 kW',70,dark,'m')
        text(960,990,'Why would one rack need more flow?',59,ink,'m')
        return
    if t<15.8:
        plate(remap([(5,0),(7.1,5.77),(10.1,9.69),(15.8,19.6)]));return
    if 23.5<=t<34.6:cold_loop();return
    if 34.6<=t<56.2:water_rise();return
    fresh()
    if t<77.8:
        text(100,79,'One 2-inch path   ·   3 m/s',61,dark)
        if t>20.5:text(1815,79,'Flow limit  ≈ 365 L/min',62,ink,'r')
        if t<23.5:
            bore(438,519,218)
            for i in range(3):
                y=401+i*118
                line(819,y,1628,y,blue,22)
                pulse([(819,y),(1628,y)],i/3,2)
            text(1224,267,'Fixed speed',50,blue,'m')
            text(1224,794,'Fixed bore',52,graphite,'m')
            text(954,966,'How much flow does the equipment need?',56,ink,'m')
            return
        x=141;w=1638
        for j,at in enumerate([56.2,63]):
            if t<at:continue
            y=256+358*j;rate=['1','1.5'][j]
            text(x,y,'Rack '+('B' if j else 'A')+'     300 kW  ×  '+rate+' L/min/kW',53,ink)
            if t>at+2.85:text(1770,y,('450' if j else '300')+' L/min required',52,dark,'r')
            meter(x,y+69,w,75,(.9 if j else .6)*smooth(at+1.4,2.1),.73,green if not j else dark)
            if t>at+4.15:text(x,y+218,'85 L/min short' if j else '65 L/min spare',56,amber if j else leaf)
            text(1770,y+218,'Water rise ≈ 9.6°C' if j else 'Water rise ≈ 14.3°C',48,graphite,'r')
        if t>=71.2:text(962,966,'Rack B    /    365 L/min  ÷  1.5 L/min/kW  ≈  243 kW',56,dark,'m')
        elif t>63:text(962,966,'Same heat. Smaller water temperature rise. Higher flow.',52,ink,'m')
        else:text(962,966,'The marker stays at 365 L/min',52,ink,'m')
        return
    text(90,81,'Open area    /    Same velocity',60,dark)
    text(1812,81,'Ideal circular bores',47,graphite,'r')
    bore(474,476,206)
    for x in (1252,1551):bore(x,476,103)
    text(474,795,'One 2-inch path',54,ink,'m')
    text(1402,795,'Two 1-inch paths',54,ink,'m')
    if t>=81.2:
        text(474,907,'≈ 365 L/min',69,leaf,'m')
        text(1402,907,'≈ 182 L/min combined',66,dark,'m')
        text(956,1021,'Check actual bore and pressure losses',43,graphite,'m')
def s43():
    plate(remap([(0,0),(9.5,7.5),(15.7,20),(31.4,26.3),(35.8,35),(46.79,46.64)]))
    rect(0,0,1920,145,white)
    if t<32.9:rect(0,110,1900,103,white)
    if t<9.5:
        text(88,75,'Rear fanwall',63,dark);text(1825,75,'7 IT positions',60,leaf,'r')
    elif t<15.8:
        text(88,75,'In-row cooling',61,dark);text(1825,75,'How many positions remain?',52,ink,'r')
    elif t<31.4:
        text(88,75,'5 IT positions   +   2 coolers',58,dark)
        text(1828,75,'≈ 29% fewer IT positions' if t>=18.2 else '7 positions total',54,leaf,'r')
    else:
        text(88,75,'More overhead distribution',54,dark)
        text(1828,75,'Still 5 IT positions',54,ink,'r')
    if t<7.8 or t>=15.8:
        for j in range(7):
            x=446+j*188
            cooling=t>=15.8 and j in (1,4)
            text(x,947,'Cooler' if cooling else 'IT',42,leaf if cooling else ink,'m')
        if t>=25.5:text(964,1034,'Verify power, cooling and access in the second row' if t<31.4 else 'Recheck height and service access',42,graphite,'m')
def s44():
    fresh()
    text(955,82,'300 kW into liquid per proposal',62,dark,'m')
    line(959,156,959,895,gray,3)
    for j,x in enumerate([480,1440]):
        text(x,199,'System A' if j==0 else 'System B',59,ink,'m')
        slab(x-300,553,556,85)
        rack(x-95-89*j,591,152,298)
        if j:rack(x+10,591,147,291,1)
        if t>=5.8+3.7*j:text(x,696,'One rack position' if not j else 'Rack + power cabinet',47,graphite,'m')
        if t>=7.3+5.4*j:
            meter(x-305,818,610,41,(.6 if not j else .9)*smooth(7.3+5.4*j),.73 if t>=21 else None,green if not j else dark)
            text(x,761,'300 L/min' if not j else '450 L/min',55,ink,'m')
        if t>=24.7+2*j:text(x,919,'Flow check passes' if not j else 'Revise flow and space',50,leaf if not j else amber,'m')
    if t>15.6:
        choice='One 2-inch path each at 3 m/s' if t<21 else 'Each path has an ideal limit of about 365 L/min' if t<31 else 'Request branch flows and pressure losses' if t<35.5 else 'Both decisions open   /   Verify delivery, power and responsibilities'
        text(964,1022,choice,48,dark,'m')
def s46():
    if t<10.8 or t>=53.7:
        fresh()
        text(106,107,'§7    /    Future trends',66,dark)
        line(110,203,110,909,green,13)
        rect(110,308,157*smooth(.4),9,green)
        text(301,297,'§7.1     Power interfaces',64,ink)
        text(302,412,'“must”     ·     100–500 A taps',54,graphite,'l',False)
        if t>5:
            rect(110,612,157*smooth(5),9,green)
            text(301,600,'Scope of Section 7',62,ink)
            text(301,718,'Informative guidance for future planning',55,graphite,'l',False)
            text(301,872,'Current review    /    Apply Sections 4–6',60,leaf)
        return
    plate(remap([(10.8,0),(18.6,12.42),(31.7,25.36),(40,36.62),(47.4,47),(53.7,52.65)]))
    if 18.6<t<31.7:
        rect(632,124,630,86,white,12)
        text(947,168,'Recheck usable space',54,dark,'m')



# The timing plan is in seconds against the approved paced narration.
plans={13:('m1_facility_system_motion',25,[9,14.8,20.5,27,31.8]),
23:('m2_moving_load_motion',22,[7.8,13,18.8,20.6,24.45,26.2,29,30.3,35.5,39]),
24:('m2_rack_dimensions',35,[9.5,20,22,27.5,31,34,38]),
26:('m2_modular_rows_motion',32,[11,15,18,23,27,35]),
33:('m3_row_budget',23,[10,15,20.9,26,39]),
35:('m3_power_busway_motion',23,[5.5,11,15,20.6,24,30.5,37.5,41]),
36:('m3_cooling_split_motion',41,[13.3,16,19,23.5,28.6,33,36,38.5,43]),
37:('m3_manifold_capacity_motion',69,[5,7.1,10.1,15.8,20.5,23.5,26,29,34.6,39.4,42,45,56.2,63,71.2,77.8,81.2]),
43:('m4_appendix_options_motion',23,[6.6,9.5,15.8,18.2,25.5,31.4,36,39]),
44:('m4_interface_flexibility_motion',30,[5.8,9.5,15.6,21,24.7,27,31,35.5,41]),
46:('m4_future_row_motion',25,[5,10.8,18.6,31.7,40,53.7])}
def run():
    global t,source,index,decoder,labels
    parser=argparse.ArgumentParser()
    parser.add_argument('scene',type=int,choices=plans)
    parser.add_argument('--plates',type=Path,required=True)
    parser.add_argument('--audio',type=Path,required=True)
    parser.add_argument('--review',type=Path,required=True)
    parser.add_argument('--preview',action='store_true')
    a=parser.parse_args()
    key=a.scene
    name,poster,cuts=plans[key]; source=a.plates/(name+'.mp4')
    slide=C['modules'][key//10-1]['slides'][key%10-1]
    with wave.open(str(a.audio/slide['audio']['wav_file'])) as wav:
        dur=wav.getnframes()/wav.getframerate()
    fps=30; n=round(dur*fps); assert dur>cuts[-1]
    samples=sorted(set([0,n//4,n//2,3*n//4,n-1,n-30,int(poster*fps)]+[int(sec*fps)+delta for sec in cuts for delta in (-2,4,36) if 0<=int(sec*fps)+delta<n]))
    a.review.mkdir(parents=True,exist_ok=True)
    if not a.preview:
        proc=subprocess.Popen([os.getenv('FFMPEG_BIN','ffmpeg'),'-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1920x1080','-r',str(fps),'-i','-','-an','-c:v','libx264','-threads','3','-preset','veryfast','-crf','12','-pix_fmt','yuv420p','-movflags','+faststart',str(out/(name+'.mp4'))],stdin=subprocess.PIPE)
    index=-1;decoder=None;labels={};fn=globals()['s'+str(key)]
    sheet=Image.new('RGB',(1600,225*math.ceil(len(samples)/4)),white)
    for i in samples if a.preview else range(n):
        t=i/fps;fn()
        if i in samples:
            j=samples.index(i);sheet.paste(im.resize((400,225),Image.Resampling.LANCZOS),(j%4*400,j//4*225))
        if not a.preview:
            if i==int(poster*fps):im.save(out/(name+'_poster.png'))
            if i==n-1:im.save(a.review/(str(key)+'-last.png'))
            proc.stdin.write(im.tobytes())
    if decoder is not None:decoder.close()
    if not a.preview:
        proc.stdin.close();assert not proc.wait()
        (a.review/f'{key}.json').write_text(json.dumps(dict(duration=dur,name=name,cuts=cuts,text=labels),ensure_ascii=False,indent=2))
    sheet.save(a.review/f'{key}.png')
    print(key,round(dur,3),name,flush=True)
if __name__=='__main__':run()
