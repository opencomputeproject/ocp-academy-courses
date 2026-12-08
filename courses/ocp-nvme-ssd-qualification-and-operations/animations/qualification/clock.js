const timing = window.teachingTimings[document.body.dataset.scene];
document.body.dataset.durationMs = Math.round(timing.duration * 1000);
document.body.dataset.posterMs = Math.round((timing.duration - .2) * 1000);
const clamp = value => Math.max(0, Math.min(1, value));
function renderAt(seconds) {
  for (const el of document.querySelectorAll('[data-cue]')) {
    const cue = Number(el.dataset.cue);
    const start = timing.cues[cue][1];
    const end = timing.cues[cue + 1]?.[1] ?? timing.duration;
    const windowLength = end - start;
    const local = seconds - start - Number(el.dataset.delay || 0) * windowLength;
    const ratio = clamp(local / Math.min(.65, windowLength * .10));
    const ease = 1 - (1-ratio)**3;
    el.style.opacity = ease;
    if (el.dataset.draw !== undefined) {
      const length = el.getTotalLength();
      el.style.strokeDasharray = length;
      el.style.strokeDashoffset = length * (1-ease);
    } else if (el.dataset.slide !== undefined) {
      el.setAttribute('transform', 'translate(' + ((1-ease)*Number(el.dataset.slide)) + ' 0)');
    }
  }
}
window.renderAt = renderAt;
window.setTeachingTime = milliseconds => renderAt(milliseconds/1000);
renderAt(0);
