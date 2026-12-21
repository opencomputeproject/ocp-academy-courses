# High Bandwidth Flash: Bridging SSD Capacity and HBM Performance

English OCP Academy course based on the OCP HBF Architecture Specification v0.7.0. One serving example ties the course together: 64 GiB of weights and a KV cache that grows from 8 to 24 GiB have to share an 80 GiB HBM budget.

## Modules

| Module | Narration | Estimated learner time | Decision |
|---|---:|---:|---|
| 1. Why AI Needs a New Memory Layer | 7:34 | 10 min | Which data belongs in HBM, HBF or an SSD, and why might a model that fits still be slow? |
| 2. How HBF Connects Capacity to the xPU | 7:54 | 14 min | How much of the link rate is usable, where does a segment land, and does the read fit within a page? |
| 3. Programming HBF for AI Serving | 9:01 | 13 min | Should we move weights or cache entries, and how do we test for delays, wear and write failures? |

Total: 24:30 of narration, rounded from the combined recordings. The [37-minute estimate](lms-catalog.md) includes working through diagrams, decisions and knowledge checks.

The [HBF specification, §5.1.2](https://www.opencompute.org/documents/ocp-hbf-architecture-specification-v0-7-0-final-pdf#page=29) limits Grade 1 to eight host channels and Grades 2 and 3 to sixteen. Module 2 works through the fully populated Grade 3 case. Module 3 compares model switching, simultaneous requests and expert routing.

## Course source and maintenance

- The English edition is here. The [Korean edition](locales/ko-KR/README.md) has its own scripts, graphics, films and narration timing. Both editions use the same three-module syllabus.
- The source of truth for slides, transcript text, knowledge checks, glossary placements, media inventories and catalog metadata is [course.json](course.json). Narration scripts are in `audio/moduleN/`. Pronunciation notes are not spoken. Use “Nand” in spoken text and “NAND” on screen.
- All 28 recordings were made with ElevenLabs full `eleven_v4`, Leo. The authoring tempo is 1.18, with pitch preserved. The learner speed starts at 1.0. The learner audio is 96 kbps mono MP3. Retain the original provider audio, WAV masters and receipts outside the review folder.
- Use the shared AcademyWizard tools to check the sources, generate or reuse verified audio, encode delivery clips, render the modules and Course Home, and validate the SCORM package in a separate staging directory. Generated audio, runtime HTML, build receipts and ZIPs do not belong in the source tree.
- Three silent, one-pass 1080p films follow the narration clock at 30 fps. The player pauses and seeks with the audio, then holds each final frame. [M1S3](figures/m1_memory_wall.mp4) shows the memory shortfall, [M2S6](figures/m2_address_interleaving.mp4) maps a 4 KiB weight buffer, and [M3S6](figures/m3_serving_patterns.mp4) compares serving patterns.
- The editable scenes in `animations/` share the C++ renderer in `m1_memory_wall/`, adapted from the DC Basics 3D service journey. Keep all three folders together. Each has its own `timeline.json`, `scene.h`, `labels.json` and `render.py`. Use Clang, Python 3 with Pillow, the Inter variable font (`INTER_FONT`) and FFmpeg with libx264 (`FFMPEG_BIN`). From the scene folder run `python3 render.py /path/to/proofs --wav /path/to/slide.wav` with the final paced WAV. Add `--frames 0 12 30` for stills only. After a narration change, retime cues to the new performance before encoding. Check transitions, final hold and the refreshed on-screen text inventory before rebuilding.
- The 800 × 400 [LMS poster](thumbnail.png) and its editable definition are separate from the learner files.

## Public references

- OCP HBF Architecture Specification v0.7.0 - https://www.opencompute.org/documents/ocp-hbf-architecture-specification-v0-7-0-final-pdf
- OCP Storage Project - https://www.opencompute.org/community/storage
- SK hynix, "HBF at FMS 2026" - https://news.skhynix.com/en/hbf-at-fms-2026/
- Sandisk, "Scaling Beyond the Wall: Inside Sandisk's High Bandwidth Flash for AI" - https://www.sandisk.com/company/newsroom/blogs/2025/scaling-beyond-the-wall-inside-sandisks-high-bandwidth-flash-for-ai
- Sandisk HBF Fact Sheet - https://documents.sandisk.com/content/dam/asset-library/en_us/assets/public/sandisk/collateral/company/Sandisk-HBF-Fact-Sheet.pdf

The Sandisk fact sheet is used only as background context and is not quoted directly in the course.
