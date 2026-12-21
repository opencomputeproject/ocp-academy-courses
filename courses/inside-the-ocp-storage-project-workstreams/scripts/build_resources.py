"""Build offline activities and captioned film cards in a staged Academy course."""
import base64
from html import escape
import json
from pathlib import Path
import shutil
import sys


SOURCE = Path(__file__).resolve().parents[1]
TEMPLATES = SOURCE / "resource-templates"


def timestamp(seconds):
    minutes, ms = divmod(round(seconds * 1000), 60000)
    hours, minutes = divmod(minutes, 60)
    return f"{hours:02}:{minutes:02}:{ms // 1000:02}.{ms % 1000:03}"


def caption_track(times, lines):
    if len(times) != len(lines) + 1 or any(a >= b for a, b in zip(times, times[1:])):
        raise ValueError("Each caption needs an increasing start and end time.")
    cues = "".join(
        f"{timestamp(start)} --> {timestamp(end)}\n{line}\n\n"
        for start, end, line in zip(times, times[1:], lines)
    )
    # Inline WebVTT keeps captions available in local file previews and in SCORM.
    encoded = base64.b64encode(("WEBVTT\n\n" + cues).encode()).decode("ascii")
    return "data:text/vtt;base64," + encoded


def film_card(template, number, film, specification):
    links = "".join(
        f'<a target="_blank" rel="noopener noreferrer" href="{escape(specification)}#page={page}">'
        f"{escape(label)}</a>"
        for page, label in film["references"]
    )
    fields = {name: escape(text) for name, text in film.items() if isinstance(text, str)}
    return template.format(
        **fields, n=number, refs=links, duration=round(film["times"][-1]),
        track=caption_track(film["times"], film["captions"]),
    )


def stage_resources(course_file):
    target = course_file.resolve().parent / "resources"
    if target.parent == SOURCE:
        raise ValueError("Pass the staged course.json in the build directory.")
    target.mkdir(exist_ok=True)
    for activity in ("bay-lab", "contributions", "watch"):
        shutil.copyfile(TEMPLATES / f"{activity}.html.in", target / f"{activity}.html")

    data = json.loads((TEMPLATES / "films.json").read_text(encoding="utf-8"))
    card = (TEMPLATES / "film-card.html.in").read_text(encoding="utf-8").rstrip("\n")
    page = (TEMPLATES / "drive-questions.html.in").read_text(encoding="utf-8")
    cards = []
    for number, film in enumerate(data["films"], 1):
        # Keep the published paths relative to the optional film page.
        name = film["key"] + ".mp4"
        video = target / "videos" / name
        if video.exists():
            video.replace(target / name)
        if not (target / name).is_file():
            raise FileNotFoundError(name)
        cards.append(film_card(card, number, film, data["specification"]))
    output = page.replace("<!-- film cards -->", "\n".join(cards))
    (target / "drive-questions.html").write_text(output, encoding="utf-8")


if __name__ == "__main__":
    stage_resources(Path(sys.argv[1]))
