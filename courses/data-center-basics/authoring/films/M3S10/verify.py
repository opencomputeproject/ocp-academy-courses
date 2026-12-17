"""Validate the encoded stream, capture two stills and the 12-frame contact sheet."""
from pathlib import Path
import subprocess, os, json, shutil, re
from PIL import Image, ImageChops, ImageStat, ImageDraw, ImageFont
from cues import BASE,digest
from labels import LABELS
FF=os.getenv('FF',shutil.which('ffmpeg') or str(Path.home()/'Library/Python/3.9/lib/python/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1'))
FONT=Path(os.environ.get('INTER_FONT',Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf'))

def sample(out,n):
    data=subprocess.run([FF,'-loglevel','error','-threads','1','-ss',f'{n/30:.8f}','-i',str(out),
        '-frames:v','1','-filter_threads','1','-pix_fmt','rgb24','-f','rawvideo','-'],
        check=True,stdout=subprocess.PIPE).stdout
    assert len(data)==1920*1080*3
    return Image.frombytes('RGB',(1920,1080),data)

def validate(out,timing):
    folder=out.parent
    frames=round(timing['duration_seconds']*30)
    assert timing['fps']==30 and frames==816
    r=subprocess.run([FF,'-hide_banner','-nostats','-threads','1','-i',str(out),'-f','null','-'],
        check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True)
    assert '1920x1080' in r.stderr and 'h264' in r.stderr and 'yuv420p' in r.stderr
    assert '30 fps' in r.stderr and 'Audio:' not in r.stderr and 'bt709' in r.stderr
    assert int(re.search(r'frame=\s*(\d+)',r.stderr)[1])==frames
    stream=out.read_bytes()
    assert 0 < stream.find(b'moov') < stream.find(b'mdat')
    assert abs(frames/30-timing['duration_seconds'])<=1/60
    report={'frames':frames,'fps':30,'size':[1920,1080],'codec':'h264','silent':True,'faststart':True,
        'seconds':frames/30,'audio_seconds':timing['duration_seconds'],
        'rounding_seconds':frames/30-timing['duration_seconds'],'file_bytes':len(stream)}
    for code,key in [('M3S10','poster_seconds'),('M3S13','callback_seconds')]:
        n=round(timing[key]*30)
        pic=sample(out,n)
        pic.save(folder/(code+'.jpg'),quality=95,subsampling=0,optimize=True)
        report[code+'_frame']=n
    ts=[0,5,7.8,10.8,12.1,13.62,14.8,15.8,17.2,20.4,23,27.16]
    sheet=Image.new('RGB',(3*640,4*395),(15,23,31))
    draw=ImageDraw.Draw(sheet)
    f=ImageFont.truetype(str(FONT),20)
    for i,t in enumerate(ts):
        n=round(t*30)
        img=sample(out,n)
        x,y=(i%3)*640,(i//3)*395
        sheet.paste(img.resize((640,360),Image.Resampling.LANCZOS),(x,y))
        draw.text((x+12,y+365),f'{n/30:.2f} s',font=f,fill='white')
    sheet.save(folder/'Filmstrip.jpg',quality=94,subsampling=0)
    for stage,start,end in [('blocked',10.45,11.35),('final',26.00,27.16),('comparison',10.8,20.4)]:
        a,b=sample(out,round(start*30)),sample(out,round(end*30))
        err=ImageStat.Stat(ImageChops.difference(a,b))
        report[stage+'_decoded_mean_absolute_change_rgb']=err.mean
        assert max(err.mean)<1.15 if stage!='comparison' else max(err.mean)>5
    report['sha256']={f:digest(folder/f) for f in ['M3S10.mp4','M3S10.jpg','M3S13.jpg','Filmstrip.jpg']}
    (folder/'validation.json').write_text(json.dumps(report,indent=2)+'\n')
    first={'example':0,'question':0,'overhead':0,'tray':0,'blue':0,'amber':0,'path':0,
        'blocked':10.23,'route':12.00,'clear':14.90,'scope':18.90,
        'drawing':22.2,'check1':22.2,'check2':22.2,'check3':22.2}
    entries=[dict(text=LABELS[n][0],at_seconds=st) for n,st in first.items()]
    inventory=dict(sha256=report['sha256']['M3S10.mp4'],entries=entries)
    (folder/'text_inventory.json').write_text(json.dumps(inventory,indent=2)+'\n')
    print(json.dumps(report,indent=2))
    return report
if __name__=='__main__':
    validate(BASE/'M3S10.mp4',json.loads((BASE/'timing.json').read_text()))
