# Data Centers: From Digital Services to Physical Infrastructure

Follow a shared document from a laptop into a data center. Then see how a camera and a nearby computer can check caps on a juice line, even when the factory loses its internet connection. The course connects these examples to AI factories, power, cooling, rack installation and day-to-day operations.

[Open the Academy course](https://academy.opencompute.org/learn/courses/90/data-center-basics-from-digital-services-to-physical-infrastructure/) · [Build instructions](authoring/BUILDING.md) · [Glossary](authoring/Glossary.md) · [Teaching sources](authoring/Research.md)

**Matty Bakkeren, Founder of Momenthesis**, contributed the original course and the ten recordings. His portrait and credit appear on the second slide of Module 1. The [source crosswalk](authoring/provenance/source_lesson_crosswalk.json) records the original lessons.

## English edition · December 2026

| Module | Slides | Estimated time | Example |
| --- | ---: | ---: | --- |
| 1 · The Digital World | 20 | 20 min | [Where a bottle-cap check runs](authoring/films/M1S10/README.md) |
| 2 · Data Center Physical Infrastructure | 18 | 30 min | [Where AC becomes DC](authoring/films/M2S7/README.md) |
| 3 · Inside the Rack | 16 | 15 min | [When a cable blocks a service tray](authoring/films/M3S10/README.md) |
| 4 · Management and Trends | 24 | 30 min | [Checking a warm rack after a change](authoring/films/M4S8/README.md) |

Allow about **95 minutes** including practice and reading. The 68 narrated slides and ten original recordings run for about 72 minutes 37 seconds. The twelve silent 3D films follow the slide narration clock. The original recordings use their own playback controls, English captions and transcripts.

Each module includes an ungraded practice activity and a pair of questions. The two cards appear side by side when space allows. Saved responses restore the selected radio buttons and checkboxes alongside feedback. Modules 1 and 4 also have a separate matching exercise. Three rewritten questions have new identifiers so old responses cannot answer a different question.

## Tracking and review

The SCORM 1.2 syllabus starts with Course Home, followed by four independently tracked modules. The manifest retains the existing item and resource identifiers. Home completes on launch. Each module saves its own bookmark, attempts and completion within the SCORM 1.2 suspend data limit. The checks require an attempt and allow retries.

Open the rebuilt `index.html` for normal playback. For silent editorial review, open `module1.html?review=1&slide=9`. Review mode keeps practice separate from learner progress. Green next-module buttons work locally and in the LMS. Use the LMS syllabus to launch a specific tracked module.

[Catalog text](lms-catalog.md) and [structured catalog fields](lms-catalog.json) are separate from the SCORM package. [Measured media times](LMS_DESCRIPTION.md) exclude concurrent animation time. The [build notes](authoring/BUILDING.md) explain how to reuse the delivered WAV files and run the course checks.

## Catalog poster

Edit `poster.json` for wording and artwork. The shared Academy template fixes typography, gradients, logo and pill positions, and the white emblem dimensions. Rebuild from the repository root:

```sh
node skills/academy-wizard/scripts/render_lms_posters.mjs --repo-root . --course courses/data-center-basics
```

See [the poster standard](../../skills/academy-wizard/references/lms_poster_style.md) for dependency setup, title-fitting rules and full-catalog checks.

## Translated editions

The seven independently editable editions retain the earlier 78-slide syllabus, 13 questions, translated films and five-SCO SCORM 1.2 structure. The December 2026 English changes have not been applied to them. Each has translated learner text, native narration scripts, localized teaching media, subtitles/transcripts for the ten original recordings, and formal LMS catalog copy.

| Language | Editable source | LMS information |
|---|---|---|
| Chinese (Simplified) | [zh-CN](locales/zh-CN/README.md) | [LMS copy](locales/zh-CN/lms-catalog.md) |
| Chinese (Traditional) | [zh-TW](locales/zh-TW/README.md) | [LMS copy](locales/zh-TW/lms-catalog.md) |
| Japanese | [ja-JP](locales/ja-JP/README.md) | [LMS copy](locales/ja-JP/lms-catalog.md) |
| Korean | [ko-KR](locales/ko-KR/README.md) | [LMS copy](locales/ko-KR/lms-catalog.md) |
| Portuguese (Brazil) | [pt-BR](locales/pt-BR/README.md) | [LMS copy](locales/pt-BR/lms-catalog.md) |
| Spanish (Latin America) | [es-419](locales/es-419/README.md) | [LMS copy](locales/es-419/lms-catalog.md) |
| Vietnamese | [vi-VN](locales/vi-VN/README.md) | [LMS copy](locales/vi-VN/lms-catalog.md) |

Use the course-specific [translation rebuild command](authoring/build_translation.py) with a locale's extracted delivery MP3s; it verifies the recorded hashes and reuses the pinned locale renderer without TTS or recompression. For example, from the repository root:

```sh
python3 courses/data-center-basics/authoring/build_translation.py ko-KR --audio-dir /path/to/ko-KR/audio
```

Build output stays under ignored `build/`; add `--zip` for an LMS package. Generated narration, masters and ZIPs are not source-controlled. All editions share the English catalog poster. See [translation QA and review limits](TRANSLATION_QA.md).
