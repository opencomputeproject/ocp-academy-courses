"""Decode every video, compare the measured narration durations and create a review sheet."""
from pathlib import Path
import argparse, hashlib, json, os, shutil, subprocess as sp, wave
from PIL import Image, ImageDraw, ImageFont, ImageStat, ImageChops

root=Path(__file__).resolve().parent
out=root/'out'
proof=root/'proof'
proof.mkdir(exist_ok=True)
parser=argparse.ArgumentParser()
parser.add_argument('--audio',type=Path,help='Course audio folder with module subdirectories')
parser.add_argument('--out',type=Path,default=out,help='Input folder for encoded media')
args=parser.parse_args()
ff=os.getenv('FF') or shutil.which('ffmpeg')
if not ff:
    import imageio_ffmpeg
    ff=imageio_ffmpeg.get_ffmpeg_exe()
timing=json.loads((root/'source/timing.json').read_text())
inventory=json.loads((root/'inventory.json').read_text())
samples={
  'm1s2':('Inside the server',[.12,2.26,5.21,11.65,17.77]),
  'm1s4':('Factory sector size',[.32,5.8,10.5,14.16,19.41]),
  'm2s3':('Application wait and drive latency',[.41,5.57,9.1,13.47,17.92]),
  'm2s5':('Admin Command History',[.32,4.58,7.62,12.13,19.97]),
  'm3s3':('Firmware activation',[1.42,6.41,10.72,13.66,19.84]),
  'm3s5':('Signed firmware measurements',[1.57,6.75,8.65,12.23,18.71])
}
sheet=Image.new('RGB',(1936,6*278+6),'#0b1321')
painter=ImageDraw.Draw(sheet)
fontfile=os.getenv('INTER_FONT',str(Path.home()/'Library/Fonts/Inter-VariableFont_opsz,wght.ttf'))
font=ImageFont.truetype(fontfile,22)
font.set_variation_by_axes([24,550])
results={}
for row,(name,(desc,keys)) in enumerate(samples.items()):
    clock=timing[name]
    end=clock['beats'][-1]
    frames=round(end*30)
    if args.audio:
        wav=args.audio/f'module{name[1]}'/clock['narration']
        assert hashlib.sha256(wav.read_bytes()).hexdigest()==clock['wav_sha256'],str(wav)
        with wave.open(str(wav)) as w:
            assert abs(end-w.getnframes()/w.getframerate())<.00001
    assert all(0<=e['at_seconds']<end and e['text'].strip() for e in inventory[name])
    video=args.out/(name+'.mp4')
    poster=video.with_suffix('.jpg')
    with Image.open(poster) as image:
        assert image.size==(1920,1080)
        image.verify()
    head=sp.run([ff,'-hide_banner','-i',str(video)],stderr=sp.PIPE,text=True).stderr
    line=next(l.strip() for l in head.splitlines() if 'Video:' in l)
    assert all(word in line for word in ('Video: h264','1920x1080','30 fps','yuv420p')) and 'Audio:' not in head,line
    first=video.read_bytes()
    assert 0<first.find(b'moov')<first.find(b'mdat')
    paint_y=278*row+4
    painter.text((14,paint_y+7),f'{name.upper()}     {desc}     ·     {end:.2f} s',font=font,fill='#d6e7f7')
    target=[round(k*30) for k in keys]
    stamps=[round(e['at_seconds']*30) for e in inventory[name]]
    panels=Image.new('RGB',(1440,((len(stamps)+2)//3)*300),'#101c2b')
    counter=0
    last=None
    contrast=1000
    motion=0
    pictures=0
    with sp.Popen([ff,'-loglevel','error','-xerror','-nostdin','-i',str(video),'-map','0:v','-vf','scale=480:270:flags=lanczos','-fps_mode','passthrough','-f','rawvideo','-pix_fmt','rgb24','-'],stdout=sp.PIPE) as video_stream:
        while True:
            rgb=video_stream.stdout.read(480*270*3)
            if not rgb:break
            frame=Image.frombytes('RGB',(480,270),rgb)
            if counter in target:
                sheet.paste(frame.resize((380,214),Image.Resampling.LANCZOS),(10+384*target.index(counter),paint_y+48))
                pictures+=1
            if counter in stamps:
                index=stamps.index(counter)
                panels.paste(frame,(index%3*480,index//3*300))
                ImageDraw.Draw(panels).text((index%3*480+10,index//3*300+271),f'{counter/30:.2f} s',fill='#d6e7f7',font=font)
            luma=frame.resize((96,54),Image.Resampling.BOX).convert('L')
            contrast=min(contrast,ImageStat.Stat(luma).stddev[0])
            if last is not None:
                mean=ImageStat.Stat(ImageChops.difference(last,luma)).mean[0]
                motion+=mean>.15
            last=luma
            counter+=1
        assert not video_stream.wait(),name
    assert counter==frames and pictures==len(keys) and contrast>5 and motion>40,(name,counter,frames,contrast,motion)
    panels.save(proof/f'{name}-inventory.jpg',quality=95,subsampling=0)
    results[name]=dict(file=video.name,codec='h264',pixel_format='yuv420p',resolution=[1920,1080],frames_per_second=30,audio_tracks=0,frames_decoded=counter,narration_seconds=end,video_seconds=frames/30,difference_ms=round(1000*(frames/30-end),3),minimum_frame_luma_stdev=round(contrast,2),frames_with_visible_change=motion,bytes=len(first),movie_sha256=hashlib.sha256(first).hexdigest(),poster_sha256=hashlib.sha256(poster.read_bytes()).hexdigest(),wav_sha256=clock['wav_sha256'])
    print(name,counter,'frames',results[name]['difference_ms'],'ms',flush=True)
sheet.save(proof/'films.jpg',quality=95,subsampling=0)
(proof/'validation.json').write_text(json.dumps(results,indent=2)+'\n')
