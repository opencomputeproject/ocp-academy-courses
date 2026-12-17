"""Silent check of motion + audio. python3 check_motion.py film.mp4 [--detail]"""
import subprocess,sys,os,math,shutil
import audioop
from collections import deque
from statistics import mean
from PIL import Image,ImageChops
import imageio_ffmpeg
ff=os.getenv('FFMPEG_BIN',shutil.which('ffmpeg') or imageio_ffmpeg.get_ffmpeg_exe())
args=[ff,'-nostdin','-loglevel','error','-threads','3','-i',sys.argv[1]]
fps=24; sr=24000; delay=5
pcm=subprocess.check_output(args+['-vn','-ar',str(sr),'-ac','1','-f','s16le','-'])
wh=(480,270); pixels=wh[0]*wh[1]
reader=subprocess.Popen(args+['-an','-vf',f'fps={fps},scale={wh[0]}:{wh[1]}:flags=area,format=gray','-f','rawvideo','-'],stdout=subprocess.PIPE)
tail=deque(maxlen=delay)
def difference(a,b):
    hist=ImageChops.difference(a,b).histogram()
    return sum(i*n for i,n in enumerate(hist))/pixels,sum(hist[12:])/pixels*100
stats=[]
while True:
    b=reader.stdout.read(pixels)
    if not b:break
    assert len(b)==pixels
    pic=Image.frombytes('L',wh,b)
    if tail:
        d1,c1=difference(pic,tail[-1])
        d5,c5=difference(pic,tail[0])
    else:d1,c1,d5,c5=(20,20,20,20)
    j=len(stats); block=pcm[j*sr*2//fps:(j+1)*sr*2//fps]
    level=20*math.log10(max(1,audioop.rms(block,2))/32768)
    stats.append((d1,c1,d5,c5,level))
    tail.append(pic)
assert reader.wait()==0
print('duration picture / audio (s)',round(len(stats)/fps,3),round(len(pcm)/2/sr,3))
def runs(label,mask,limit,back=0,join=0):
    ranges=[]
    for i,yes in enumerate(mask):
        if not yes:continue
        if ranges and ranges[-1][1]+join>=i:ranges[-1][1]=i+1
        else:ranges.append([i,i+1])
    print(label)
    count=0
    for j,k in ranges:
        if k-j<limit:continue
        count+=1
        start=max(0,j-back)
        da1,ca1,da5,ca5,a=[mean(q) for q in zip(*stats[j:k])]
        low=sum(r[4]<-46 for r in stats[start:k])/fps
        print(f"  {start/fps:5.2f}–{k/fps:5.2f}  {(k-start)/fps:5.2f}s   move/5f={ca5:6.3f}%  L1/5f={da5:6.3f}   quiet={low:4.2f}s")
    return count
stuck=[d5<.064 and c5<.006 for d1,c1,d5,c5,lev in stats]
still=[d5<.45 and c5<.50 for d1,c1,d5,c5,lev in stats]
quiet=[lev< -46 for *_,lev in stats]
freeze_count=runs('Frozen picture for >=0.29s',stuck,3,delay-1,1)
runs('Little motion for >=0.46s',still,7,delay-1,1)
runs('Quiet >=0.29 s',quiet,7)
pause_count=runs('Little motion + quiet >=0.13 s',[x and y for x,y in zip(still,quiet)],3)
if '--detail' in sys.argv:
    for j in range(0,len(stats),6):
        m=[mean(q) for q in zip(*stats[j:j+6])]
        print(f'{j/fps:.2f}',*['%.3f'%v for v in m])

if freeze_count or pause_count:
    raise SystemExit(f'Review {freeze_count} freezes and {pause_count} quiet, low-motion intervals')
print('PASS: No frozen shots or quiet, low-motion intervals.')
