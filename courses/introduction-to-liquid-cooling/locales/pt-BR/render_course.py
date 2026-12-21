"""Use the shared Slides renderer with reviewed enlarged-video control styling."""
from pathlib import Path
import json
import os
import sys

source = Path(sys.argv[1]).resolve()
skill = os.environ.get('ACADEMY_WIZARD_SKILL_DIR')
if not skill:
    skill = next(parent / 'skills/academy-wizard' for parent in source.parents
                 if (parent / 'skills/academy-wizard').is_dir())
sys.path.insert(0, str(Path(skill) / 'scripts'))
import render_module

course = json.loads(source.read_text())
assert course['scorm']['include_home_sco'] is True
assert [module['id'] for module in course['modules']] == [1, 2, 3, 4]
base_styles = render_module.load_styles
def course_styles():
    styles = base_styles().replace('.slide .figure-video-control',
                                  ':is(.slide,.lightbox-figure) .figure-video-control')
    return styles + '\n.lightbox-figure.figure-panel--video{position:relative;display:block}.lightbox-figure [data-video-zoom]{display:none}\n'
render_module.load_styles = course_styles

# Reuse the original presenter and frames. Display timed translations of
# diagram labels with the selected caption language, including on file URLs.
from render_scrolling import hydrate_caption_cues
course = hydrate_caption_cues(course, source.parent)
for index, module in enumerate(course['modules']):
    video = next(slide['figure'] for slide in module['slides']
                 if slide.get('figure', {}).get('role') == 'original_video')
    page = render_module.render_module(course, index)
    page = page.replace("preferences.captionLanguage || 'off'",
                        "preferences.captionLanguage || " + json.dumps(course['language']))
    labels = json.dumps(video['translated_labels'], ensure_ascii=False).replace('<', r'\u003c')
    overlay = """
<style>
.lc-key{position:absolute;top:3%;left:50%;transform:translateX(-50%);width:max-content;max-width:94%;border-radius:4px;padding:.2em .62em;background:#172b31ed;color:white;line-height:1.32;font-size:clamp(11px,2.1cqw,19px);pointer-events:none;text-align:center}
</style>
<script>
(function () {
  const cues = %s;
  document.querySelectorAll('video.original-video').forEach(function (media) {
    const player = media.closest('[data-video-player]');
    const key = document.createElement('span');
    key.className = 'lc-key';
    key.hidden = true;
    media.parentElement.append(key);
    function sync() {
      const cc = player.querySelector('[data-video-caption-index="0"][aria-checked="true"]');
      const cue = cc && cues.find(c => c.start <= media.currentTime && media.currentTime < c.end);
      key.textContent = cue ? cue.text : '';
      key.hidden = !cue;
    }
    media.addEventListener('timeupdate', sync);
    media.addEventListener('seeked', sync);
    player.addEventListener('click', () => requestAnimationFrame(sync), true);
  });
})();
</script>""".replace("%s", labels)
    # Only JSON is interpolated here. CSS percentages stay literal.
    (source.parent / f'module{module["id"]}.html').write_text(page.replace('</body>', overlay + '</body>'))
