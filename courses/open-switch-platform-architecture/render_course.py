"""Render the OSPA slides with the inventory card's optional aside."""

from html import escape
import os
from pathlib import Path
import sys


ASIDE_CSS = '''
.tenet-card:has(.ospa-easter-egg) {
  overflow: visible;
}
.tenet-card:has(.ospa-easter-egg)::before {
  inset: 0;
  height: auto;
  border-radius: inherit;
  background: linear-gradient(var(--ocp-green) 4px, transparent 4px);
  pointer-events: none;
}
.ospa-easter-egg {
  position: relative;
  display: inline-block;
  font-size: .85em;
  cursor: help;
}
.ospa-easter-egg-text {
  display: none;
  position: absolute;
  z-index: 3;
  left: 50%;
  bottom: calc(100% + 6px);
  transform: translateX(-50%);
  width: max-content;
  max-width: min(14rem, 80vw);
  padding: 7px 10px;
  border: 1px solid var(--border-color);
  border-radius: 8px;
  background: var(--bg-card);
  color: var(--text-primary);
  box-shadow: var(--card-shadow);
  font-size: .8rem;
  font-weight: 500;
  line-height: 1.35;
  pointer-events: none;
}
.ospa-easter-egg:hover > .ospa-easter-egg-text,
.ospa-easter-egg:focus-visible > .ospa-easter-egg-text {
  display: block;
}
'''


def find_academy_scripts():
    configured = os.environ.get("ACADEMY_WIZARD_SKILL_DIR")
    if configured:
        return Path(configured).expanduser() / "scripts"
    return next(
        (parent / "skills/academy-wizard/scripts" for parent in Path(__file__).resolve().parents
         if (parent / "skills/academy-wizard/scripts/render_module.py").is_file()),
        Path.home() / ".codex/skills/academy-wizard/scripts",
    )


def main():
    sys.path.insert(0, str(find_academy_scripts()))
    import render_module as academy

    base_grid = academy.RENDERERS["content_grid"]
    base_module = academy.render_module

    def render_grid(slide, course, module):
        result = base_grid(slide, course, module)
        for index, card in enumerate(slide.get("cards", []), 1):
            aside = card.get("easter_egg")
            if not aside:
                continue
            title = card["title"]
            prefix, last_word = title.rsplit(" ", 1)
            aid_id = f'ospa-aside-{module["id"]}-{slide["id"]}-{index}'
            trigger = (
                f'<span class="ospa-easter-egg" role="img" aria-label="Banana" '
                f'aria-describedby="{aid_id}" tabindex="0">🍌'
                f'<span class="ospa-easter-egg-text" role="tooltip" id="{aid_id}">'
                f'{escape(aside)}</span></span>'
            )
            heading = f"<h3>{escape(title)}</h3>"
            if result.count(heading) != 1:
                raise ValueError(f"Expected one rendered heading for {title!r}")
            result = result.replace(heading, f"<h3>{escape(prefix)} {trigger} {escape(last_word)}</h3>", 1)
        return result

    def render_module(course, module_index):
        result = base_module(course, module_index)
        if 'class="ospa-easter-egg"' in result:
            result = result.replace("</style>", ASIDE_CSS + "</style>", 1)
        return result

    academy.RENDERERS["content_grid"] = render_grid
    academy.render_module = render_module
    academy.main()


if __name__ == "__main__":
    main()
