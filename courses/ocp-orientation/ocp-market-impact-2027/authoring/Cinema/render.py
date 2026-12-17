"""Render two original films with the Academy's First Snow renderer and rack models."""
from pathlib import Path
from PIL import Image, ImageFont, ImageDraw
import json, struct, subprocess, sys, shutil, os, tempfile
import imageio_ffmpeg

ROOT=Path(__file__).resolve().parent
AUTHOR=ROOT.parent
OUT=AUTHOR.parent/'figures'
# Local snapshot of the Open DC for AI second cut's renderer.
ORIGIN=ROOT/'Source'
BUILD=Path(sys.argv[1]).resolve()
WORK=BUILD/'work'
WORK.mkdir(parents=True, exist_ok=True)
ff=imageio_ffmpeg.get_ffmpeg_exe()
FPS=24
TEXT={
4:[
 ('arrival','DELIVERY DAY',0),('fit','Will it fit?',3.23),('late','Too late at',7.76),('dock2','the dock?',7.95),
 ('early','Review the plans',11.37),('together2','together.',12.28),('clearance','Clearances',18.1),
 ('tested','Tested connections',19.43),('support','Service support',21.33),
 ('study','SG STRATEGY',23.76),('deployment','Faster deployment',24.31),('upTo','Up to',29.74),
 ('percent','15%',30.44),('plan','Before delivery',36.9),('which','What would you ask?',40.72)],
5:[
 ('helios','AMD Helios',0),('wide','Open Rack Wide',4.48),('shelves','Power shelves',13.52),
 ('management','Equipment management',14.98),('mgx2','NVIDIA MGX 1.2',17.84),
 ('tray','Rack and tray',20),('reach','Access for service',27.31),('roles','One drawing, two perspectives',31.34),
 ('sources','Which suppliers can build to it?',35.48),('service','How would you service it?',38.81),
 ('market','Explore the racks in the Marketplace',43.58)]
}
def compile_renderer():
    src=ORIGIN
    for name in ['film.cpp','finish.h','sets.h','export.h','night.h','arrival.h','plant.h','rackworld.h','snow.h']:
        shutil.copyfile(src/name,BUILD/name)
    # The original film's two-line title layers are absent from this course.
    sets = BUILD / 'sets.h'
    sets.write_text(sets.read_text().replace('auto& p=masks.at(k+"1");',
        'if (!masks.count(k+"1")) return; auto& p=masks.at(k+"1");'))
    # Suppress the deliberate film grain so flat areas compress well for LMS delivery.
    finish = BUILD / 'finish.h'
    finish.write_text(finish.read_text().replace('(post[j]+grain)*fade', 'post[j]*fade'))
    shutil.copyfile(ROOT/'sequence.h', BUILD/'sequence.h')
    font=ImageFont.truetype(os.environ['INTER_FONT'],205)
    font.set_variation_by_axes([32,600])
    with (WORK/'titles.bin').open('wb') as file:
        file.write(struct.pack('<i',sum(len(v) for v in TEXT.values())))
        for labels in TEXT.values():
            for key,label,at in labels:
                img=Image.new('L',(int(font.getlength(label))+100,340))
                ImageDraw.Draw(img).text((20,20),label,font=font,fill=255)
                l,t,r,b=img.getbbox()
                img=img.crop((l-4,t-5,r+4,b+5))
                file.write(struct.pack('<i',len(key))+key.encode()+struct.pack('<ii',*img.size)+img.tobytes())
    subprocess.run(['clang++','-std=c++17','-O3','-ffast-math','-mcpu=native','-Wno-narrowing','-pthread','film.cpp','-o','film'],cwd=BUILD,check=True)
def preview():
    times=[0,5,9,14,19,23,26,34,44,62,67,76,80,86,90,94,97,101,105.8]
    subprocess.run(['./film','768','preview',*map(str,times)],cwd=BUILD,check=True,stderr=subprocess.DEVNULL)
    sheet=Image.new('RGB',(4*400,5*225))
    for i,t in enumerate(times):
        img=Image.open(WORK/f'p{t}.ppm')
        sheet.paste(img.resize((400,225)),(i%4*400,i//4*225))
    sheet.save(WORK/'preview.jpg',quality=93)
def encode(n):
    elapsed=json.loads((AUTHOR/f'Recordings/slide_{n:02}/receipt.json').read_text())['final_seconds']
    frames=round(elapsed*FPS)
    start=0 if n==4 else 60*FPS
    scene=OUT/f'scene_{n:02}'
    output=WORK/f's{n}.mp4'
    with (WORK/f's{n}.log').open('w') as logger:
        # Supersample the fine vent mesh and horizontal rack edges in motion.
        render=subprocess.Popen(['./film','2560',str(start),str(start+frames),str(FPS),'4','1'],cwd=BUILD,stdout=subprocess.PIPE,stderr=logger)
        subprocess.run([ff,'-loglevel','error','-nostdin','-y','-f','rawvideo','-pix_fmt','rgb24','-s','2560x1440','-framerate',str(FPS),'-i','-','-vf','scale=1920:1080:flags=lanczos:out_color_matrix=bt709,format=yuv420p','-an','-c:v','libx264','-threads','3','-preset','fast','-crf','17','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(output)],stdin=render.stdout,check=True)
        render.stdout.close()
        if render.wait():raise RuntimeError('3D renderer error')
    shutil.copyfile(output,scene.with_suffix('.mp4'))
    subprocess.run([ff,'-v','error','-y','-ss',str(5 if n==4 else 33),'-i',str(output),'-frames:v','1',str(scene.with_suffix('.png'))],check=True)
    labels=[{'text':label,'at_seconds':at}for key,label,at in TEXT[n]]
    (AUTHOR/f'Scenes/slide_{n:02}_labels.json').write_text(json.dumps(labels,indent=2,ensure_ascii=False))
    print('Finished slide',n,frames,flush=True)
if __name__=='__main__':
    compile_renderer()
    if len(sys.argv)==2: preview()
    else:
        for n in sys.argv[2:]: encode(int(n))
