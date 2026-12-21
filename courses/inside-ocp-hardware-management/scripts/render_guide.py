"""Rebuild resources/participation-guide.pdf from course.json and this layout.

Run from the course root with Python 3, ReportLab and Node. Install the
Academy Wizard Node dependencies in the repository or set ACADEMY_WIZARD_SKILL_DIR
to a prepared installation. OPEN_SANS_DIR can override the shared Open Sans fonts.
"""
from pathlib import Path
from tempfile import TemporaryDirectory
import json
import os
import subprocess

from reportlab.pdfgen import canvas
from reportlab.lib.colors import HexColor
from reportlab.pdfbase import pdfmetrics as fm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.utils import simpleSplit

root = Path(__file__).resolve().parents[1]
out = root / 'resources'
out.mkdir(parents=True, exist_ok=True)
wizard = Path(os.getenv('ACADEMY_WIZARD_SKILL_DIR', root.parents[1] / 'skills/academy-wizard')).resolve()
fonts = Path(os.getenv('OPEN_SANS_DIR', root.parent / 'ocp-project-brazos-liquid-to-air-cooling/assets/fonts'))
for f, i in [('Reg', 400), ('Med', 600), ('Bold', 700), ('Black', 800)]:
    fm.registerFont(TTFont(f, str(fonts / f'open-sans-{i}.ttf')))
urls = {r['id']: r['url'] for r in json.loads((root/'course.json').read_text())['sources']}

N='#19194D'; B='#343895'; G='#8DC63F'; D='#354057'; GRAY='#525E75'
SOFT='#EFF1F9'; LINE='#D9DFEB'; WHITE='#FFFFFF'
W,H=612,792
def rect(x,t,w,h,fill):
    c.setFillColor(HexColor(fill)); c.rect(x,H-t-h,w,h,fill=1,stroke=0)
def link(k,x,t,w,h):
    c.linkURL(urls[k],(x,H-t-h,x+w,H-t),relative=0,thickness=0)
def text(x,y,s,size=11,f='Reg',col=D,width=None,align='left',key=None):
    l=fm.stringWidth(s,f,size)
    assert not width or l<=width+.1, (s,l,width)
    if align=='right': x-=l
    assert 0<=x<=W-l and y>=0 and y<H, (s,x,y,l)
    c.setFillColor(HexColor(col)); c.setFont(f,size)
    c.drawString(x,H-y,s)
    if key:
        rect(x,y+2.1,l,.48,col); link(key,x-1,y-size-1,l+3,size+5)
    return l
def para(x,y,w,s,size=11,lead=15,f='Reg',col=D,key=None):
    rows=simpleSplit(s,f,size,w)
    for r in rows:
        text(x,y,r,size,f,col,w,key=key)
        y+=lead
    return y
def inline(y,sections,x=36,size=10):
    for label,k in sections:
        x+=text(x,y,label,size,'Med' if k else 'Reg',B if k else D,key=k)
    assert x<=576,(sections,x)
def start(name,title,subtitle):
    global c,path
    path=out/(name+'.pdf')
    c=canvas.Canvas(str(path),pagesize=(W,H),pageCompression=1,invariant=1)
    c.setTitle(title); c.setAuthor('OCP Academy'); c.setSubject(subtitle)
    rect(0,0,W,69,N); rect(0,69,W,3,G)
    c.drawImage(str(logo),35,H-57,91,45,mask='auto',preserveAspectRatio=True)
    text(576,30,subtitle,10,'Bold',WHITE,440,'right')
    text(576,48,'HARDWARE MANAGEMENT     /     DECEMBER 2026',8.6,'Med','#C5C9F3',430,'right')
def finish(stamp):
    rect(36,749,540,.7,LINE)
    text(36,768,stamp,8.5,'Med',GRAY,300)
    text(576,768,'OCP Academy',9,'Bold',N,220,'right')
    c.showPage(); c.save()
def guide():
    start('participation-guide','Find your Hardware Management group','OCP ACADEMY     /     PARTICIPATION GUIDE')
    text(36,110,'Find your Hardware Management group',24.1,'Black',N,540)
    text(36,135,'Start with a question you could discuss in public. Select a group name for its OCP page.',11,'Reg',D,540)
    rect(36,153,540,77,SOFT)
    for i,(label,k,desc) in enumerate([('Join the project list','list','On Groups.io, select Join This Group or sign in.'),('Open the project page','project','Choose a group and check its topics and participation rules.'),('Find a project call',None,'Use the calendar near the bottom of the project page.')]):
        y=174+i*21
        text(48,y,str(i+1).zfill(2),10.4,'Bold',B)
        text(72,y,label,10.6,'Bold',B if k else N,134,key=k)
        text(216,y,desc,10.3,'Reg',D,350)
    text(36,256,'WHAT ARE YOU TRYING TO DO?',9.1,'Bold',GRAY)
    text(288,256,'START WITH',9.1,'Bold',GRAY)
    text(576,256,'NEXT STEP',9.1,'Bold',GRAY,90,'right')
    rows=[
        ('Compare what each supplier supports through the Redfish interface.','Manageability Profile','profile','Profiles','profiles'),
        ('Follow work on managing graphics processors.','GPU Management','gpu','Mailing list','gpulist'),
        ('Coordinate management of different devices in a rack.','OpenRMC','rmc','Mailing list','rmclist'),
        ('Collect management data across a large data center.','Scalable Cloud Infrastructure Management','scim','Mailing list','scimlist'),
        ('Define how a system should respond to hardware faults.','Hardware Fault Management','fault','Mailing list','faultlist'),
        ('Identify which diagnostic details would help isolate one server’s problem.','System Debug','debug','Mailing list','debuglist'),
        ('Compare memory error reports across suppliers and machines.','Fleetscale Memory Fault Management','fmfm','Mailing list','fmfmlist'),
        ('Exchange hardware error records and requests for action.','RAS API','rasgroup','Access rules','rasgroup')]
    for i,(q,g,k,act,a) in enumerate(rows):
        t=264+i*39.4
        rect(36,t,540,.6,LINE)
        for x,w,s,f,sz,col,key in [(36,229,q,'Reg',10.2,D,None),(288,188,g,'Bold',10.1,B,k)]:
            lines=simpleSplit(s,f,sz,w)
            assert len(lines)<=2
            para(x,t+(23 if len(lines)==1 else 16.5),w,s,sz,13.5,f,col,key)
        text(576,t+23,act,9.5,'Med',B,90,'right',a)
    rect(36,579,540,.6,LINE)
    text(36,596,'OpenRMC and Hardware Fault Management are subprojects. The other six are workstreams.',9.5,'Med',GRAY,540)
    text(36,621,'Where the specifications come from',12.4,'Bold',N)
    text(576,621,'OCP semi-private directory',9.8,'Bold',B,200,'right','semi')
    text(36,640,'The directory lists five semi-private workstreams under Hardware Management.',10.3,'Reg',D,540)
    inline(658,[('Hyper-scaler GPU','hypgpu'),('    /    ',None),('Hyperscaler CPU','hypcpu'),('    /    ',None),('Open Boot and Management Framework','obmfgroup')])
    inline(675,[('Server Base Manageability Requirements','sbmr'),('    /    ',None),('Server Component Resilience','scr')])
    inline(697,[('The ',None),('Hyperscale GPU team','gpuwiki'),(' develops the GPU & Accelerator RAS Requirements.',None)])
    inline(712,[('The ',None),('RAS API workstream','raswiki'),(' is also semi-private. It defines a common way to report errors and request actions.',None)])
    text(36,735,'You can read the specifications publicly. Semi-private meetings require a signed agreement.',10.0,'Bold',N,540)
    finish('Project and group links checked on 21 December 2026')
if __name__=='__main__':
    with TemporaryDirectory() as tmp:
        logo = Path(tmp)/'academy.png'
        subprocess.run(['node','-e',"""
const fs = require('fs'), {Resvg}=require(process.argv[1]+'/node_modules/@resvg/resvg-js');
fs.writeFileSync(process.argv[2],new Resvg(fs.readFileSync(process.argv[1]+'/assets/ocp_academy_white.svg'),{fitTo:{mode:'width',value:520}}).render().asPng())
""",str(wizard),str(logo)],check=True)
        guide()
