"""Compose the acknowledgements panel and the replacement-branch diagram."""

import argparse
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from PIL import Image, ImageChops, ImageDraw, ImageOps

from render_teaching import BORDER, GREEN, MUTED, NAVY, WHITE, arrow, card, label

ROOT = Path(__file__).resolve().parents[1]
MARKS = Path(__file__).parent / 'acknowledgements'
ORGANIZATIONS = [
    ('accton.png', 'Accton'), ('arista.jpg', 'Arista'), ('celestica.png', 'Celestica'),
    ('cisco.png', 'Cisco'), ('dti.svg', 'Data Touch Innovative Technologies'), ('micas.png', 'Micas'),
    ('nexthop.svg', 'Nexthop'), ('nvidia.png', 'NVIDIA'), ('wistron.svg', 'Wistron'),
]


def logo_image(file, resvg, temp):
    source = MARKS / file
    if not source.exists():
        return None
    if source.suffix == '.svg':
        target = temp / source.with_suffix('.png').name
        subprocess.run(['node','-e',
                        'const fs=require("node:fs"); const {Resvg}=require(process.argv[1]);'
                        ' const source=fs.readFileSync(process.argv[2]);'
                        ' fs.writeFileSync(process.argv[3],new Resvg(source,{fitTo:{mode:"width",value:640}}).render().asPng());',
                        str(resvg),str(source),str(target)],check=True)
        source = target
    mark = Image.open(source).convert('RGBA')
    bounds = mark.getchannel('A').getbbox()
    mark = mark.crop(bounds)
    composition = Image.new('RGBA',mark.size,WHITE)
    composition.alpha_composite(mark)
    flat = composition.convert('RGB')
    bounds = ImageChops.difference(flat,Image.new('RGB',flat.size,WHITE)).convert('L').point(lambda x: 255 if x>20 else 0).getbbox()
    if bounds is None:
        return None
    return ImageOps.contain(flat.crop(bounds), (364,77), Image.Resampling.LANCZOS)


def acknowledgement(resvg):
    panel = Image.new('RGB',(1560,573),WHITE)
    draw=ImageDraw.Draw(panel)
    with TemporaryDirectory(prefix='ospa-marks-') as directory:
        temp = Path(directory)
        for index,(file,name) in enumerate(ORGANIZATIONS):
            col,row=index%3,index//3
            x,y=15+col*518,14+row*190
            draw.rounded_rectangle((x,y,x+494,y+165),radius=16,outline=BORDER,width=2,fill=WHITE)
            mark=logo_image(file,resvg,temp)
            if mark is not None:
                panel.paste(mark,(x+(494-mark.width)//2,y+24+(77-mark.height)//2))
                label(draw,(x+247,y+128),name,23,MUTED,False,'mm')
            else:
                label(draw,(x+247,y+82),name,24,NAVY,True,'mm')
    panel.save(ROOT/'figures/acknowledgements.png',optimize=True)


def replacement_branch():
    frame=Image.new('RGB',(1250,554),WHITE)
    draw=ImageDraw.Draw(frame)
    label(draw,(32,25),'ILLUSTRATIVE SWITCH',26,NAVY,True)
    card(draw,(32,89,480,165),'Root APE','Already initialized','ready')
    arrow(draw,[(512,171),(700,171)],GREEN)
    card(draw,(700,89,515,165),'PSU branch','Replace and re-enumerate','caution')
    arrow(draw,[(958,254),(958,362)],GREEN)
    card(draw,(700,362,515,165),'Stable device link','Service verifies telemetry','ready')
    frame.save(ROOT/'figures/replacement-branch.png',optimize=True)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--resvg',type=Path,required=True)
    args=parser.parse_args()
    figure_dir=ROOT/'figures'
    figure_dir.mkdir(exist_ok=True)
    acknowledgement(args.resvg)
    replacement_branch()


if __name__=='__main__':
    main()
