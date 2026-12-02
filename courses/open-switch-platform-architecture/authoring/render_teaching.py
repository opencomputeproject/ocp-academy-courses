"""Render the three silent OSPA teaching animations from the measured narration cues."""

import argparse
from functools import lru_cache
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from PIL import Image, ImageDraw, ImageFont


ROOT = Path(__file__).resolve().parents[1]
SIZE = (1920, 1080)
FPS = 30
FONT_PATH = Path('/System/Library/Fonts/Supplemental')
NAVY = '#181b45'
GREEN = '#366618'
SOFT_GREEN = '#ecf6e1'
INDIGO = '#343895'
PALE = '#f1f2fb'
MUTED = '#4a5264'
BORDER = '#cbd0e1'
GHOST = '#f5f6fa'
WHITE = '#ffffff'
AMBER = '#8a5310'
PALE_AMBER = '#fff2da'


@lru_cache
def font(size, bold=False):
    return ImageFont.truetype(str(FONT_PATH / ('Arial Bold.ttf' if bold else 'Arial.ttf')), size)


def label(draw, at, words, size=33, color=NAVY, bold=False, anchor='la'):
    draw.text(at, words, fill=color, font=font(size, bold), anchor=anchor)


def card(draw, box, title, detail='', tone='neutral'):
    x, y, w, h = box
    fill, edge, ink = {
        'neutral': (GHOST, BORDER, NAVY), 'ready': (SOFT_GREEN, '#92b87b', GREEN),
        'accent': (PALE, '#aeb4db', INDIGO), 'caution': (PALE_AMBER, '#d9ac61', AMBER),
    }[tone]
    draw.rounded_rectangle((x, y, x+w, y+h), radius=27, fill=fill, outline=edge, width=3)
    title_font = font(47, True)
    assert draw.textlength(title, font=title_font) <= w-76, title
    if detail:
        label(draw, (x+37, y+29), title, 47, ink, True)
        for line, row in enumerate(detail.split('\n')):
            assert draw.textlength(row, font=font(34)) <= w-76, row
            label(draw, (x+38, y+92+42*line), row, 34, MUTED)
            assert 92 + 42*line + 40 <= h-9, (title, detail)
    else:
        label(draw, (x+w/2, y+h/2), title, 47, ink, True, 'mm')


def arrow(draw, points, color=INDIGO):
    """End the shaft at the back of the head and the tip at the target boundary."""
    tip_x, tip_y = points[-1]
    prior_x, prior_y = points[-2]
    span = ((tip_x-prior_x)**2+(tip_y-prior_y)**2)**0.5
    dx, dy = (tip_x-prior_x)/span, (tip_y-prior_y)/span
    x, y = tip_x-25*dx, tip_y-25*dy
    draw.line([*points[:-1], (x,y)], fill=color, width=8, joint='curve')
    draw.polygon([(tip_x,tip_y),(x-13*dy,y+13*dx),(x+13*dy,y-13*dx)], fill=color)


def strip(draw, left, right=''):
    label(draw, (104, 52), left, 31, INDIGO, True)
    if right:
        label(draw, (1816, 52), right, 31, MUTED, False, 'ra')


def power(draw, cues):
    def shown(name):
        return name in cues

    activated = shown('first_activation')
    if shown('host_already_on'):
        note = 'If Host is already on, an expired watchdog leaves it on.'
    elif shown('power_good'):
        note = 'At Host power-good, BMC software disables the watchdog.'
    else:
        note = ''
    strip(draw, 'INPUT POWER APPLIED', note)
    card(draw, (100,124,830,161), 'BMC', 'Powers on automatically', 'ready')
    card(draw, (990,124,830,161), 'Host', 'First activation reached' if activated else 'Initially off or held in reset', 'ready' if activated else 'neutral')
    if shown('normal_trigger'):
        card(draw,(100,345,830,162),'BMC software','Usual Host power-on trigger','accent')
    if shown('watchdog_fallback'):
        description = 'Five-minute default · time compressed' if shown('default_timeout') else 'Alternate trigger if BMC software fails'
        card(draw,(990,345,830,162),'Hardware watchdog',description,'caution')
    if shown('normal_trigger'):
        arrow(draw,[(510,507),(510,555),(735,555),(735,620)])
        card(draw,(500,620,920,128),'First Host activation',tone='ready' if activated else 'accent')
    if shown('watchdog_fallback'):
        arrow(draw,[(1400,507),(1400,555),(1185,555),(1185,620)],AMBER)
    if activated:
        arrow(draw,[(735,748),(735,790),(510,790),(510,842)],GREEN)
        card(draw,(100,842,830,173),'Switching ASIC','Hardware releases reset','ready')
    if shown('optics_held'):
        arrow(draw,[(1185,748),(1185,790),(1400,790),(1400,842)],AMBER)
        card(draw,(990,842,830,173),'Optics','Held in reset until Host software acts','caution')


def inventory(draw, cues):
    def shown(name):
        return name in cues

    strip(draw, 'ILLUSTRATIVE SWITCH')
    card(draw,(100,124,760,158),'SMBIOS product name','Read before bus discovery','accent')
    arrow(draw,[(860,203),(1060,203)])
    card(draw,(1060,124,760,158),'Platform configuration','Topology and device settings','accent')
    if shown('initialize_root'):
        arrow(draw,[(1440,282),(1440,324),(480,324),(480,386)])
        card(draw,(100,386,760,166),'Root APE','Read IDPROM on Host I²C/SMBus','ready')
    if shown('parent_ready'):
        arrow(draw,[(860,471),(1060,471)],GREEN)
        description='Present · read type and revision' if shown('initialize_child') else 'Available when the root is ready'
        card(draw,(1060,386,760,166),'Power supply branch',description,'ready' if shown('initialize_child') else 'neutral')
    if shown('optional_idprom'):
        draw.rounded_rectangle((100,608,1820,712), radius=24, fill=GHOST)
        label(draw,(138,657),'IDPROM is optional for APEs without software-managed hardware.',34,MUTED,False,'lm')
    if shown('stable_link'):
        arrow(draw,[(1440,552),(1440,584),(1870,584),(1870,757),(480,757),(480,818)],GREEN)
        card(draw,(100,818,760,170),'Stable device link','Consistent power supply endpoint','ready')
        arrow(draw,[(860,903),(1060,903)],GREEN)
        card(draw,(1060,818,760,170),'Platform service','Uses the same name after discovery','ready')


def recovery(draw, cues):
    def shown(name):
        return name in cues

    host_down=shown('host_boot_failure')
    bmc_active=shown('independent_bmc_path')
    strip(draw, 'SIMULATED FIRMWARE RECOVERY', 'Multiple update paths for critical firmware' if shown('multiple_update_paths') else '')
    card(draw,(100,180,735,188),'Host update path','Host cannot boot' if host_down else 'Primary update authority','caution' if host_down else 'accent')
    draw.rounded_rectangle((1100,124,1820,750),radius=32,fill=GHOST,outline=BORDER,width=4)
    label(draw,(1148,167),'Host boot flash',54,NAVY,True)
    primary_text='Updated image unavailable' if host_down else 'Image used for the routine update'
    card(draw,(1145,266,630,158),'Primary image',primary_text,'caution' if host_down else 'accent')
    if not host_down:
        arrow(draw,[(835,274),(1000,274),(1000,345),(1100,345)])
    if shown('fallback_image'):
        card(draw,(1145,469,630,158),'Fallback image','Validated and available','ready')
        label(draw,(1153,673),'A/B banks or equivalent redundancy',31,MUTED)
    if bmc_active:
        card(draw,(100,543,735,185),'BMC recovery path','Direct hardware access to boot flash','ready')
        arrow(draw,[(835,631),(998,631),(998,658),(1100,658)],GREEN)
    if shown('diagnostic_evidence'):
        card(draw,(100,845,1720,170),'Boot stall evidence','Last captured POST stage  ·  Relevant System Event Log timestamps','neutral')


def render_scene(draw_scene, cues):
    image = Image.new('RGB', SIZE, WHITE)
    draw_scene(ImageDraw.Draw(image), cues)
    return image


def encode(scene, slide, path, ffmpeg):
    timing = slide['audio']['animation_timing']
    frames = round(timing['duration_seconds'] * FPS)
    transition_frames = 7
    folder = path.parent
    folder.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(prefix='ospa-video-') as temp_dir:
        temp = Path(temp_dir)
        seen = set()
        current = None
        starts = []

        def record(image, frame):
            output = temp / f'{len(starts):03d}.png'
            image.save(output, compress_level=1)
            starts.append((output,frame))

        for cue in slide['audio']['animation_cues']:
            seen.add(cue['id'])
            next_image = render_scene(scene, seen)
            time = round(cue['start_seconds'] * FPS)
            if current is None:
                record(next_image,0)
            elif current.tobytes() != next_image.tobytes():
                for index in range(transition_frames):
                    amount = (index+1)/transition_frames
                    eased = amount*amount*(3-2*amount)
                    record(Image.blend(current,next_image,eased),time+index)
            current = next_image
        assert all(a[1]<b[1] for a,b in zip(starts,starts[1:]))
        current.save(path.with_suffix('.png'), optimize=True)
        lines = ['ffconcat version 1.0']
        for (file,frame), end in zip(starts, [f for _,f in starts[1:]]+[frames], strict=True):
            lines.extend([f"file '{file}'", f'option framerate {FPS}', f'duration {(end-frame)/FPS:.10f}'])
        lines.extend([f"file '{starts[-1][0]}'", f'option framerate {FPS}'])
        listing=temp/'frames.ffconcat'
        listing.write_text('\n'.join(lines)+'\n')
        subprocess.run([ffmpeg,'-nostdin','-hide_banner','-v','error','-y','-f','concat','-safe','0','-i',str(listing),
                        '-vf',f'fps={FPS}','-frames:v',str(frames),'-an','-c:v','libx264','-threads','4','-preset','fast',
                        '-tune','animation','-crf','8','-pix_fmt','yuv420p','-color_primaries','bt709',
                        '-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(path)],check=True)
    print(f'{path.name}: {frames} frames, {frames/FPS:.3f} seconds, silent',flush=True)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--ffmpeg', default='ffmpeg')
    parser.add_argument('--module',type=int,choices=(1,2,3))
    args=parser.parse_args()
    course=json.loads((ROOT/'course.json').read_text())
    for module, slide, name, scene in ((1,6,'first-power',power),(2,4,'inventory-discovery',inventory),(3,4,'firmware-recovery',recovery)):
        if args.module is None or args.module==module:
            encode(scene,course['modules'][module-1]['slides'][slide-1],ROOT/'figures'/f'{name}.mp4',args.ffmpeg)


if __name__=='__main__':
    main()
