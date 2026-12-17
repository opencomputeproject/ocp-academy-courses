# OCP Market Impact: What We’re Building in 2027

[Take the course on OCP Academy](https://academy.opencompute.org/learn/courses/101/ocp-market-impact-what-were-building-in-2027/)

This 22-minute OCP Orientation course follows an idea from a Summit conversation to a contribution and an equipment purchase. Learners make a forecast, explore design decisions, answer two questions and find a project to join. The final slide offers a different starter question and link for each of 12 projects.

## Playback and tracking

The December 2026 edition opens with the captioned film *A seat at the table*. At the end of the film, the Academy animation leads into the narrated title slide. Learners can replay the film with Home, the title slide’s back arrow or the replay button. Returning learners resume at their bookmark. If the browser blocks autoplay or the learner prefers reduced motion, the player offers a play button.

One SCORM 1.2 syllabus entry launches `module1.html` directly. The film and 12 slides share that entry. This course has explicit approval to omit `index.html` entirely. The November edition had a separate Course Home entry. The change required a new training material in the existing course. Verify the live syllabus before replacing a package.

## Build from the repository root

Use Python 3.9 or newer, rsync and FFmpeg. Point `EXISTING_AUDIO_DIR` at the approved narration folder containing `module1/slide_01.wav` through `module1/slide_12.wav`. Set `FFMPEG_BIN` if FFmpeg is outside the executable search path. The Academy production team keeps the narration masters separately.

```sh
export EXISTING_AUDIO_DIR=/path/to/approved/audio
./scripts/build-course.sh ocp-orientation/ocp-market-impact-2027
```

Use a fresh build folder when switching from the November edition. The normal build selects the [course-specific toolchain](authoring/toolchain/provenance.json) from [course.json](course.json). It uses the published player, verifies the single launch entry, checks narration tails and packages only the declared files. The player source is in [assets/player](assets/player) and [render_course.py](render_course.py). The course poster is [thumbnail.png](thumbnail.png). Catalog copy is in [lms-catalog.json](lms-catalog.json) and [lms-catalog.md](lms-catalog.md).

To compare a rebuild with the published December edition, run

```sh
python3 courses/ocp-orientation/ocp-market-impact-2027/authoring/verify_release.py \
  build/ocp-orientation/ocp-market-impact-2027.zip
```

The check compares individual file hashes so ZIP timestamps can vary. For interaction tests with Node, Playwright and Chrome installed, run

```sh
MARKET_IMPACT_BUILD_DIR="$PWD/build/ocp-orientation/ocp-market-impact-2027" \
  node courses/ocp-orientation/ocp-market-impact-2027/authoring/check_course.cjs
```

## Editing the films and narration

The [performance script](authoring/Narration.md) separates the opening film from the title narration. Learner transcripts omit delivery directions. The public references are embedded in the course data. Private analyses are attributed in narration only. Keep the 2024 study’s forecast horizon of 2028 distinct from the later forecasts for 2029. Community and Academy totals reflect the December 2026 update.

For a player change, reuse the finished videos under [figures](figures). For a new recording, use [record.py](authoring/record.py) only for the affected sections. It requires ElevenLabs credentials in the environment and consumes credits. Review the timing data and update any affected edit points before rebuilding the films.

The following paths are relative to this course directory. Media production uses the original takes, Clang, Pillow, imageio-ffmpeg, Node with `@napi-rs/canvas`, and a variable Inter font supplied through `INTER_FONT`.

| Material | Editable sources |
| --- | --- |
| Opening and handoff to the purchase | [Opening](authoring/Opening), including the [edit points](authoring/Opening/cut.json), [captions](authoring/Opening/captions.py) and [chair sequence](authoring/Cinema/bridge.py) |
| Forecast, energy and Academy | [Motion graphics](authoring/Cinema/motion.cjs) |
| Rack comparisons | [Cinema renderer](authoring/Cinema/render.py) |
| Network, connector and factory | [Lab films](authoring/LabFilms/render.py) |

After media edits, run `python3 authoring/assemble.py` to update the course data, transcripts and media timings. Rebuild with the corresponding narration and verify the film handoff, forecast pause and final project choices.
