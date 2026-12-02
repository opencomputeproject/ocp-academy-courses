# Open Switch Platform Architecture (OSPA) v0.8.0 — Onboarding a Switch Platform

This 32-minute narrated OCP Academy course follows a team onboarding a switch, from first power through inventory discovery and a simulated firmware recovery. The single SCORM 1.2 package presents Course Home and three modules in the Docebo syllabus. Each module ends with a knowledge check.

| Syllabus entry | Scope | Estimated time |
| --- | --- | ---: |
| Course Home | Course navigation | 1 min |
| Who manages the switch, and what resets? | BMC and Host roles, first power, and reset scope. | 10 min |
| Discover hardware and verify telemetry | Platform identity, hot-plug inventory, telemetry, and autonomous thermal and leak protection. | 11 min |
| Recover firmware and review security scope | Firmware updates, independent recovery, and the security scope of v0.8.0. | 10 min |

The course bases technical claims on the [OSPA v0.8.0 Base Specification](https://www.opencompute.org/wp-content/uploads/2026/12/OCP_OSPA_Spec_v_0.8.0-FINAL.pdf). The [OCP Global Summit presentation](https://www.youtube.com/watch?v=ldBNxQeHbv8) gives design context. The [OSPA workstream](https://www.opencompute.org/projects/networking/open-switch-platform-architecture/) is part of the OCP Networking Project. [Browse OSPA contributions](https://www.opencompute.org/contributions/?project=Networking%2FOpen%20Switch%20Platform%20Architecture).

## Editable source

- [Course definition](course.json) defines the slides, transcripts, knowledge checks, and specification links.
- `audio/module*/` contains the narration scripts. The source records the ElevenLabs voice, model, and pacing. The scripts specify how to pronounce ASIC.
- `figures/` contains the diagrams, three silent animations, and matching posters. [Animation cues](animation-cues.md) record the narration timings. The generators in `authoring/` use Pillow and FFmpeg.
- `render_course.py` renders the small hover Easter egg in the inventory module.
- [Catalog fields](lms-catalog.md), [poster source](poster.json), and [course outline](outline.md).

## Build

From the repository root, point the build to the approved narration. Its audio directory contains `module1/`, `module2/`, and `module3/`.

```sh
EXISTING_AUDIO_DIR=/absolute/path/to/approved/audio \
  ./scripts/build-course.sh open-switch-platform-architecture
```

The script stages the runtime in `build/open-switch-platform-architecture/` and creates a SCORM ZIP and catalog fields alongside it. For a visual preview, run `SKIP_AUDIO=1 ./scripts/build-course.sh open-switch-platform-architecture`. If narration changes, realign the three teaching animations to the revised audio before packaging.
