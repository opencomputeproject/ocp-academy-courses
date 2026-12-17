"""Build the optional English captions for the opening from the original aligned takes."""
import json
from pathlib import Path
import re

HERE = Path(__file__).resolve().parent
TAKES = HERE.parent / "Recordings"
VTT = HERE.parents[1] / "figures/opening.en.vtt"

# Each entry is a full cue. A bar marks a chosen line break. Small advances
# or delays in seconds share space between fast phrases and their neighbors.
FIRST = [
    (0, "How many roofs does it take|to cover one computer?"),
    (0, "At Meta, the team building|an AI training cluster"),
    (-.09, "started with|a reasonable assumption."),
    (0, "All those machines could|work together under one roof."),
    (0, "Then came Prometheus."),
    (0, "More than 30 structures,|spread across different locations."),
    (-.25, "Suddenly you need someone|who understands fiber,"),
    (-.05, "someone who knows the buildings,"),
    (.03, "and someone who can get|all those people talking."),
    (-.03, "You hear those conversations|in the halls"),
    (.24, "of the Open Compute Project|Global Summit."),
    (-.07, "And the people you meet there"),
    (.22, "are just a small part|of the growing OCP community."),
    (0, "In 2023, the Summit drew"),
    (-.05, "4,400 people."),
    (0, "More than 7,000 the next year."),
    (0, "Nearly 11,000 in 2025."),
    (0, "In 2026, 15,000 people|came to San Jose."),
    (0, "Some design chips.|Some run facilities."),
    (-.12, "Some ask who’s going|to pay for it all."),
    (-.14, "As you meet a few of them,|keep one seat at the table in mind."),
    (-.12, "Who would you bring?"),
]

SECOND = [
    (-.07, "I’d bring the technician|who gets the call at 2 a.m."),
    (-.25, "One look at that rack drawing,|and they might ask,"),
    (.00, "“Could we move this connector|to the front, where I can reach it?”"),
    (.14, "Imagine the team tests the change"),
    (.15, "and shares the new drawing|through OCP."),
    (-.05, "Now that simple question"),
    (.12, "has become a contribution|other teams can build on."),
    (.02, "In 2026, the OCP Community"),
    (0, "made a record 142 contributions."),
    (-.21, "Want to see what companies|build with open designs?"),
    (0, "Take a look at the OCP Marketplace."),
    (-.10, "That same year, it added|147 new product listings."),
    (-.12, "To everyone who shared a design,|tested it,"),
    (-.10, "or brought a product to life,"),
    (0, "thank you."),
]

# Expand the display forms to verify that every word still agrees with the
# spoken take. The Summit numbers are rounded as spoken by the narrator.
PRONUNCIATIONS = {
    "AI": "A I", "OCP": "O C P", "30": "thirty", "4,400": "forty-four hundred",
    "2023": "twenty twenty-three", "7,000": "seven thousand",
    "11,000": "eleven thousand", "2025": "twenty twenty-five",
    "2026": "twenty twenty-six", "15,000": "fifteen thousand", "2 a.m.": "two in the morning.",
    "142": "one hundred and forty-two", "147": "one hundred and forty-seven",
}

def take(n, cues, offset):
    folder = TAKES / f"slide_{n:02}"
    aligned = json.loads((folder / "timing.json").read_text())
    receipt = json.loads((folder / "receipt.json").read_text())
    raw = "".join(aligned["characters"])
    if n == 2:
        raw, stop, _ = raw.partition("Picture a purchase")
        assert stop, "Recheck where the opening ends on take 2"
    # Mask acting directions without moving any character timestamps.
    raw = re.sub(r"\[[^]]*\]", lambda m: " " * len(m[0]), raw)
    words = list(re.finditer(r"\S+", raw))
    i = 0
    for adjustment, display in cues:
        spoken = display.replace("|", " ")
        for short, long in PRONUNCIATIONS.items():
            spoken = spoken.replace(short, long)
        tokens = spoken.split()
        actual = [m[0] for m in words[i:i + len(tokens)]]
        if tokens != actual:
            raise ValueError(f"Recheck take {n} at {actual}: expected {tokens}")
        start = aligned["character_start_times_seconds"][words[i].start()] / receipt["tempo_factor"]
        yield round(1000 * (offset + start + adjustment)), display.replace("|", "\n")
        i += len(tokens)
    assert i == len(words), f"Uncaptioned words in take {n}"

def clock(ms):
    minutes, rest = divmod(ms, 60000)
    seconds, milliseconds = divmod(rest, 1000)
    return f"{minutes // 60:02}:{minutes % 60:02}:{seconds:02}.{milliseconds:03}"

def main():
    cut = json.loads((HERE / "cut.json").read_text())
    first = json.loads((TAKES / "slide_01/receipt.json").read_text())
    fps = cut["fps"]
    answer = round(fps * first["final_seconds"]) + cut["answer_lead_frames"]
    closing = answer + cut["thank_you_end_frame"] - cut["fade_frames"]
    cues = list(take(1, FIRST, 0)) + list(take(2, SECOND, answer / fps))
    ends = [t for t, _ in cues[1:]] + [round(1000 * closing / fps)]
    output = ["WEBVTT", ""]
    for (start, text), end in zip(cues, ends):
        lines = text.splitlines()
        assert 1 <= len(lines) <= 2 and all(0 < len(s) <= 40 for s in lines), text
        assert start >= 0 and 1000 <= end - start <= 5500, text
        assert len(text) / ((end - start) / 1000) <= 22, text
        output.extend([f"{clock(start)} --> {clock(end)}", text, ""])
    VTT.write_text("\n".join(output) + "\n", encoding="utf-8")
    print(f"{VTT.name} · {len(cues)} English cues · {clock(ends[-1])}")

if __name__ == "__main__":
    main()
