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
    proc=subprocess.Popen(['./film','1920','0','207','30','3','1'],cwd=WORK,stdout=subprocess.PIPE)
    subprocess.run([imageio_ffmpeg.get_ffmpeg_exe(),'-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1920x1080','-r','30','-i','-','-an','-c:v','libx264rgb','-threads','2','-preset','ultrafast','-crf','0','racks.mkv'],stdin=proc.stdout,cwd=WORK,check=True)
    assert proc.wait()==0
else:
    subprocess.run(['./film','960','preview','0','1','2','3.8','5.7','6.8'],cwd=WORK,check=True)
    sheet=Image.new('RGB',(1280,1080))
    for i,s in enumerate(['0','1','2','3.8','5.7','6.8']):
        sheet.paste(Image.open(WORK/f'work/p{s}.ppm').resize((640,360)),(i%2*640,i//2*360))
    sheet.save(WORK/'racks.jpg',quality=94)
