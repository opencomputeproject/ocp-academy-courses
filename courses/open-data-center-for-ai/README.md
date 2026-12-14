# Open Data Center for AI

A standalone, four-module OCP Academy Slides course applying Open Data Center Specification Revision 1.0. Follow a rack from loading dock to row, interpret facility and rack cooling targets, and decide what the site needs for the next equipment cycle.

The course uses the published specification as its technical baseline, with the Open Data Center for AI Strategic Initiative whitepaper and OCP EMEA Summit panel for context. The collaboration discussion includes AMD, Google, Meta, and NVIDIA.

## Modules

| Module | Title | Narration | Learner focus |
|---|---|---:|---|
| 1 | Why Open Data Center for AI, Why Now | 5:01 | Recognize deployment blockers, follow the specification's evolution, and preserve supplier choice through common interfaces. |
| 2 | The Facility Compatibility Envelope | 4:38 | Check moving and installed loads, dimensional references, overhead clearance, and modular row density. |
| 3 | Power and Cooling at AI Density | 6:12 | Apply capacity at the right scale, trace parallel rack loops, and screen a cooling path against the required flow ratio. |
| 4 | Apply the Specification Without Freezing Innovation | 5:18 | Evaluate design examples and current acceptance evidence, then record options for future power, cooling, and controls. |

There are 37 slides, four narrated two-question knowledge checks, and twelve silent teaching videos. Measured narration is about **21:10**. The **45-minute** learner estimate includes interaction and reference review. See [LMS catalog metadata](lms-catalog.md).

## Row B case

A fictional neocloud operator has seven positions in a 32 ft row and an illustrative 800 kW allowance. A customer requests seven racks and 1 MW. The same case connects delivery, site capacity and supplier decisions. The example numbers belong to the case. For normative text use the linked specification.

The optional practice page includes the brief, lift, row length, peak load, flow, rack space and source interpretation. It stores no answers or learner state. The worksheet prints expanded answers and two sample records. Each module retains one single-choice question with specific feedback for each incorrect answer and one multi-select question with a common explanation. Learners can retry after submitting.

### Teaching animation source

The delivered MP4s and posters are course assets. Rebuilding learner pages uses these files directly. For video editing, use `animations/row_b.py` for M1S3, M2S3, M2S4, M2S6, M3S3, M3S5–7, M4S3–4 and M4S6. M2S5 retains the previous overhead animation. To regenerate a scene you need Pillow, PyAV, FFmpeg with libx264, Franklin Gothic Book and Demi, and the corresponding paced WAV master. Set `COURSE_FONTS` to the font directory and `FFMPEG_BIN` to the encoder when needed. The earlier animation sources remain available for physical reference scenes.

For M2S3, M3S6, M3S7, M4S3 and M4S6, supply the earlier video with the same file name as a source plate. The example below retrieves the correct original from repository history. Use a separate folder so re-encoding cannot overwrite the input. From the repository root with the approved master directory containing `audio/moduleN` and its WAVs, run the following for M3S7.

```bash
plates=$(mktemp -d)
asset=m3_manifold_capacity_motion.mp4
git show "0b7faa9474:courses/open-data-center-for-ai/figures/$asset" > "$plates/$asset"
python3 courses/open-data-center-for-ai/animations/row_b.py 37 \
  --audio "$MASTER_DIRECTORY" --plates "$plates" --review "$REVIEW_OUTPUT"
```

Use `--preview` for a contact sheet only. A full render writes a poster and movie into the course figures directory. Update the media inventory with visible text from the scene and retained source frames, refresh the SHA-256 in `course.json`, then check narration alignment and rerun course validation.

## Editable source

- `course.json`: slide content, glossary evidence, source links, transcripts, media assignments and explicit narration settings.
- `audio/moduleN/*.txt`: narration scripts. Keep the associated `transcript` in `course.json` synchronized when editing narration; scripts use pronunciation spelling while transcripts use conventional acronyms.
- `figures/`: editable SVG diagrams, twelve 1080p H.264 silent videos and posters, and 15 attributed source-figure extracts.
- `animations/`: editable HTML/SVG/CSS and Python teaching scenes. The course player follows the narration clock and holds the final picture. Review the scene cues and media text inventory after editing a video.
- `scripts/build_resources.py`: builds the Row B practice page from `scripts/row_b.html.in`, the compatibility worksheet, requirements ledger, full transcript and source-figure gallery in the staged package. The gallery reserves source-image dimensions for reliable initial fragment navigation.
- `thumbnail.png`, `LMS_Open_DC_800x400.svg`, `open_dc_course_mark.svg`: approved LMS art and simplified rack-row course mark.
- `lms-catalog.json`, `lms-catalog.md`: formal versionless course title, short description, and module-by-module LMS overview.

Keep generated narration, rendered course pages, SCORM ZIPs and credentials outside Git. Public source URLs retain provenance.

## Build

From the repository root, with an authorized ElevenLabs key in the environment:

```bash
./scripts/build-course.sh open-data-center-for-ai
```

The course uses the approved Leo voice with full `eleven_v4` and **1.18×** pitch-preserving pacing. Deliver **44.1 kHz, 96 kbps CBR mono MP3** and retain authoring masters outside SCORM. A fresh synthesis can have different timings. Check all video cues against that narration before delivering.

To verify with already generated narration without paid synthesis or audible playback:

```bash
EXISTING_AUDIO_DIR=/path/to/approved/audio ./scripts/build-course.sh open-data-center-for-ai
python3 skills/academy-wizard/scripts/slides_course_qa.py \
  courses/open-data-center-for-ai/course.json --repo-root . --fail-on-flags
```

Output is a **SCORM 1.2 multi-SCO** package under `build/open-data-center-for-ai/`, plus its strict manifest-only ZIP. It preserves five original syllabus entries and launch identifiers: Course Home plus four modules. There is no single-session `launch.html` shell. The learner-resource builder writes only beneath this output directory. `SKIP_AUDIO=1` permits an incomplete visual preview but not a validated upload package.

For quiet home review, open `index.html?review=1`. The Start button opens Module 1 at slide 1 with narration off and no LMS writes. A module's `?review=1&slide=N` link permits direct editorial review; Home/Next links carry review mode forward. Normal LMS launches retain authored narration defaults. No browser or system audio settings are changed by the build or tests.

### Approved September 23 syllabus-led navigation

Home uses informational numbered tiles without progress labels, inferred completion colors, links or misleading hover effects. Below them it says **Navigate modules in any order using the Syllabus in the left sidebar.** The instruction matches normal tile body text. **Start with MODULE 1**, in OCP indigo, sits left of the same green 46px circular double-chevron control used at non-final module endings.

The source records `scorm.organization: multi-sco` and the approved `navigation: direct`. On September 24 the user explicitly retired the earlier module-only exception and requested the maintained AcademyWizard behavior. The course now uses the shared `learner_features.js` player and `scorm_api.js` wrapper, without a compatibility-profile selection. Unfinished modules resume at their saved slide. Completed modules return to their final slide, retaining quiz answers and feedback even after a backward visit. The existing five syllabus entries, module identifiers and ordinary Start/Next/Home links remain. There are no course-specific LMS IDs, private APIs, deployment mappings or SCORM 2004 conversion.

Use the **LMS Syllabus** to select arbitrary modules. Direct Start/Next/Home links preserve the approved compatibility behavior; they are not standard SCORM 1.2 target-SCO requests and cannot themselves change the LMS tracking context. Actual LMS handoff, module completion and close/reopen behavior still require deployment testing. The final home design was browser-approved; local tests are not new Docebo acceptance. Test a separate upload before changing live training material. No live LMS upload, deletion, reset or progress migration is performed by this contribution.

Run the local regression tests with:

```bash
python3 -m unittest discover -s skills/academy-wizard/scripts -p 'test_*.py'
node skills/academy-wizard/scripts/test_syllabus_home_browser.mjs build/open-data-center-for-ai
node skills/academy-wizard/scripts/test_slide_resume_browser.mjs build/open-data-center-for-ai
node skills/academy-wizard/scripts/test_quiz_resume_browser.mjs build/open-data-center-for-ai
```

The disposable browser tests block external network calls and audio playback. They check informational tiles, exact wording and styling, canonical button parity, keyboard focus, mobile layout down to 320px, first-module review navigation, zero home progress reads, and per-slide bookmarking for all four modules. Resume tests cover abandoning/reopening unfinished modules, independent module bookmarks, completed-module revisits, answers/feedback/Retry, and review-state isolation. The separate single-SCO regression tests remain for courses that explicitly select that organization; they do not describe this course.

Revision 1.0 preserves the existing course slug for manifest and learner-state keys. All eight Row B questions use new identifiers. This keeps earlier responses separate from revised questions. Existing module completion and slide bookmarks retain their identifiers.

## Approved presentation choices

OCP green/gray/white remain the main palette. Blue supply (`#2474C4`) and red return (`#C8453D`) are explicit, course-specific thermal overrides, not new global brand defaults. Source artwork retains its original colors. Narration and Transcript controls sit beside playback speed; fullscreen is at the left. Glossary pills occur only at actual first teaching use, never on quizzes or module opening/closing slides. M4S9 closes with thanks and encouragement, not a spoken branding slogan.

## Sources and review limits

- [Published Revision 1.0 specification](https://www.opencompute.org/wp-content/uploads/2026/12/Open-Data-Center-Specification-V1.0.0-FINAL.pdf), effective November 12, 2026.
- [Revision 0.5 specification](https://www.opencompute.org/documents/open-data-center-spec-version-0-5-0-pdf), used for historical comparison.
- [Open Data Center for AI whitepaper](https://www.opencompute.org/documents/ocp-open-data-center-for-ai-whitepaper-final-pdf).
- [OCP EMEA Summit panel recording](https://www.youtube.com/watch?v=Riz5RgwzUzo).
- [Call for collaboration](https://www.opencompute.org/about/a-call-for-collaboration-on-ai-data-center-infrastructure-standards).

The 1.0 publication was checked against the published 0.7 baseline. All 15 Appendix image streams match the published 0.7 and original draft. The gallery gives the contributors and the authoritative 1.0 pages. Confirm Appendix reuse terms before publication because the specification license excludes its Appendix.

## Catalog poster

Edit `poster.json` for wording and artwork. The shared Academy template fixes typography, gradients, logo and pill positions, and the white emblem dimensions. Rebuild from the repository root:

```sh
node skills/academy-wizard/scripts/render_lms_posters.mjs --repo-root . --course courses/open-data-center-for-ai
```

See [the poster standard](../../skills/academy-wizard/references/lms_poster_style.md) for dependency setup, title-fitting rules and full-catalog checks.
