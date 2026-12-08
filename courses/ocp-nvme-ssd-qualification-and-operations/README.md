# OCP NVMe SSD Qualification and Operations

This 48-minute OCP Academy course follows a datacenter NVMe SSD from qualification through fleet operations. The three narrated modules include 30 slides, six teaching animations synchronized to narration, and six knowledge-check questions.

| Module | What learners practice | Estimated time |
| --- | --- | ---: |
| 1. Qualifying a Drive Against v2.8 | Apply requirements and customer profiles, design a repeatable test, and revise a qualification plan using the cited v2.8 delta lesson. | 15 min |
| 2. Health, Latency, and Recovery | Interpret health and tail-latency telemetry, trace a simulated Admin timeout using Admin Command History, and verify recovery. | 17 min |
| 3. Firmware Change and Device Security | Review firmware activation, verify device trust and access controls, and use evidence to make a rollout decision. | 15 min |

The overall estimate includes Course Home orientation. The package has four tracked SCORM 1.2 entries in syllabus order, starting with Course Home. [Published course](https://academy.opencompute.org/learn/courses/104/ocp-nvme-ssd-qualification-and-operations/lessons)

## Sources

The course cites the final [Datacenter NVMe SSD Specification v2.8](https://www.opencompute.org/wp-content/uploads/2026/12/Datacenter-NVMe-SSD-Specification-v2.8-FINAL.pdf) for requirements and the [v2.7 specification](https://www.opencompute.org/documents/datacenter-nvme-ssd-specification-v2-7-final-pdf-1/) for comparisons. Timestamped excerpts from the [2026 OCP Global Summit Storage track](https://www.opencompute.org/events/ocp-summit/2026-ocp-global-summit/recorded-content/) illustrate qualification, fleet telemetry, and Admin Command History. The recordings open at the cited timestamps.

## Editable source

- [Course definition](course.json) contains the slides, references, troubleshooting exercise, glossary, and knowledge checks.
- `audio/module*/` contains the narration scripts.
- `animations/` contains the editable browser scenes and their narration cues. `figures/` contains the six rendered teaching videos and poster frames used by the course.
- [Catalog metadata](lms-catalog.md), [poster source](poster.json), and [catalog poster](thumbnail.png) are separate from the tracked course content.

## Build

From the repository root, use the reviewed narration in an audio directory containing `module1/`, `module2/`, and `module3/`.

```sh
EXISTING_AUDIO_DIR=/absolute/path/to/reviewed/audio \
  ./scripts/build-course.sh ocp-nvme-ssd-qualification-and-operations
```

The course uses the Leo voice with Eleven v4, pitch-preserving base pacing of 1.18×, and 96 kbps mono MP3 delivery. Review the synchronization cues and final holds if the narration changes.

Run the source and catalog checks before rebuilding the package.

```sh
python3 skills/academy-wizard/scripts/slides_course_qa.py \
  courses/ocp-nvme-ssd-qualification-and-operations/course.json --repo-root . --fail-on-flags
python3 skills/academy-wizard/scripts/course_delivery_summary.py \
  courses/ocp-nvme-ssd-qualification-and-operations/course.json --check
node skills/academy-wizard/scripts/render_lms_posters.mjs \
  --repo-root . --course courses/ocp-nvme-ssd-qualification-and-operations --check
```
