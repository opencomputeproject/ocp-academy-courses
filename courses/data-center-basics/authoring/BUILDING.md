# Build the English Data Center Basics course

From the repository root, use the standard build with the English WAVs extracted from the December 2026 release. Point the variable at the directory containing `module1/` through `module4/`. Use a fresh build directory. No voice generation or film rendering is required.

```sh
EXISTING_AUDIO_DIR=/path/to/english/audio bash scripts/build-course.sh data-center-basics
```

Open `build/data-center-basics/index.html` for Course Home. The package is `build/data-center-basics.zip`. Keep the catalog sidecars outside the ZIP. The [translated editions](../README.md#translated-editions) have a separate build path and their own renderer snapshots.

## What to edit

- [course.json](../course.json) owns slide content, transcripts, quizzes, glossary placements, module tracking, media paths and catalog copy. The four narration documents and [glossary](Glossary.md) are readable exports. Edit spoken text under [audio](../audio), including pronunciation spelling.
- The course pins its [renderer](toolchain/academy-wizard/scripts/render_module.py), [practice markup](toolchain/academy-wizard/scripts/extras.py) and [templates](toolchain/academy-wizard/templates/). Keep the manifest organization, SCO order, identifiers and launch paths stable. Course Home is the first of five SCOs. Review mode must leave saved attempts and bookmarks alone.
- Each module ends with two question cards. M1S11 and M4S22 are separate matching exercises. Save choice IDs independent of the order in which answers appear. When the meaning of an answer changes, give the question a new ID. See `english_review.quiz_revision` for changed and retired identifiers.
- The ten original recordings have their own player, captions and transcript. Their slide narration controls stay disabled. The twelve films in [figures](../figures) are silent and follow the WAV clock. Check pause, seek, speed, zoom and the final hold whenever timing changes.
- The [teaching sources](Research.md) distinguish worked examples from actual deployments. The [original lesson crosswalk](provenance/source_lesson_crosswalk.json), earlier HTML animations and older QA reports document earlier releases. Use the scene sources below for the current English films.

## Editing the films

The [film directories](films) contain C++17 geometry, camera and lighting code, Python orchestration, label data, timing and per-scene instructions. The reference environment uses Apple Clang on Apple silicon, Python with Pillow, NumPy and imageio-ffmpeg, FFmpeg and Inter Variable. Use the commands in each scene’s README. Work on a scratch copy of the course. Create `authoring/Media` and copy the delivered WAVs alongside the corresponding text under `audio/moduleN/` before regenerating a scene. Some renderers validate matching scripts and WAVs against recorded hashes.

The [speech timing records](speech) cover 32 full rerecordings. Where a scene uses the speech folder for alignment, copy that slide’s matching WAV and text there as `audio.wav` and `script.txt`. The [M2S7 edit](films/M2S7/README.md) uses a separate timed insert and preserved opening and closing audio. The external recording masters are only needed to reconstruct the splice. The completed English WAV is sufficient for the course build.

| Module | Scene sources |
| --- | --- |
| 1 | [Shared file](films/M1S4/README.md) · [AI factory](films/M1S9/README.md) · [Compute location](films/M1S10/README.md) |
| 2 | [Power continuity](films/M2S6/README.md) · [Power conversion](films/M2S7/README.md) · [Containment](films/M2S11/README.md) · [Liquid cooling](films/M2S14/README.md) |
| 3 | [Rack budgets](films/M3S9/README.md) · [Service access](films/M3S10/README.md) |
| 4 | [Virtual machines](films/M4S7/README.md) · [Warm rack](films/M4S8/README.md) · [Energy ratio](films/M4S11/README.md) |

Check the rendered video against the narration. Update the reviewed MP4 and poster paths declared on the slide. The two later stills on M3S13 and M4S19 come from M3S10 and M4S8. Recheck timing, practice jumps and the hash-bound media text inventory after any change.

## Repeat the checks

Run from the repository root after building. Install the repository’s Playwright dependencies in `skills/academy-wizard` and its Chromium browser first. These checks use the local output, muted Chromium and a simulated LMS. The SCORM test produces saved states needed for the navigation and quiz tests.

```sh
course=courses/data-center-basics
tools="$course/authoring/toolchain/academy-wizard/scripts"
checks="$course/authoring/checks"
export NODE_PATH="$PWD/skills/academy-wizard/node_modules"
python3 "$tools/course_delivery_summary.py" "$course/course.json" --check
python3 "$tools/slides_course_qa.py" "$course/course.json" --repo-root . --fail-on-flags
python3 "$tools/check_svg_arrows.py" "$course/course.json" --fail-on-flags
python3 "$checks/course_links.py"
node "$checks/scorm12_qa.mjs"
node "$checks/navigation_parity.mjs"
node "$checks/quiz-pairs.cjs" chromium
node "$checks/quiz-pairs.cjs" chromium --layout
node "$checks/practice.cjs"
```

The course-specific glossary checker treats the introductory recording as orientation and distinguishes the spelled acronym DCIM from direct current. The shared checker flags these earlier mentions. The repository uses the [shared Academy feedback page](https://opencomputeproject.github.io/ocp-academy-courses/feedback/) on the last slide. The December 17 LMS package still used the original survey URL.
