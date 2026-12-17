"""Compile the shared Academy 3D renderer against the custom scene only."""
import os,shutil,subprocess,sys
from pathlib import Path
from PIL import Image
import imageio_ffmpeg
ROOT=Path(__file__).resolve().parent
WORK=Path(sys.argv[1]).resolve()
SRC=Path(os.environ.get('ACADEMY_RENDERER',ROOT/'Renderer'))
(WORK/'work').mkdir(parents=True,exist_ok=True)
for name in ['film.cpp','sets.h','finish.h','export.h']:
    shutil.copyfile(SRC/name,WORK/name)
f=WORK/'finish.h'; f.write_text(f.read_text().replace('(post[j]+grain)*fade','post[j]*fade'))
shutil.copyfile(ROOT/'sequence.h',WORK/'sequence.h')
subprocess.run(['clang++','-std=c++17','-O3','-ffast-math','-mcpu=native','-Wno-narrowing','-pthread','film.cpp','-o','film'],cwd=WORK,check=True)
if len(sys.argv)>2:
    proc=subprocess.Popen(['./film','1920','0','796','30','3','1'],cwd=WORK,stdout=subprocess.PIPE)
    subprocess.run([imageio_ffmpeg.get_ffmpeg_exe(),'-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1920x1080','-r','30','-i','-','-an','-c:v','libx264','-threads','2','-preset','ultrafast','-crf','9','-pix_fmt','yuv444p','host.mkv'],stdin=proc.stdout,cwd=WORK,check=True)
    assert proc.wait()==0
else:
    subprocess.run(['./film','960','preview','0','3','8','16','19','26'],cwd=WORK,check=True)
    sheet=Image.new('RGB',(1280,1080))
    for i,s in enumerate(['0','3','8','16','19','26']):
        sheet.paste(Image.open(WORK/f'work/p{s}.ppm').resize((640,360)),(i%2*640,i//2*360))
    sheet.save(WORK/'host.jpg',quality=94)
