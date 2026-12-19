# OCP NVMe SSD Qualification and Operations

**Academy beta.** The specification authors have not vetted this independent learning guide. The published specification governs requirements. Use your existing supplier process to validate a device. The certificate records course completion only.

In this [18-minute course](https://academy.opencompute.org/learn/courses/104/ocp-nvme-ssd-qualification-and-operations/lessons), two drives arrive with different factory settings. Can both meet the same customer’s requirements? Start with the five-minute introduction. Two further cases explore a slow read and a proposed firmware update.

| Tracked entry | What learners do | Estimate |
| --- | --- | ---: |
| Course Home | Find the modules and Academy feedback channel. | 1 min |
| 1. Qualifying a Drive Against v2.8 | Read a customer profile row by row. Compare the Admin Command History and telemetry requirements with v2.7. | 5 min |
| 2. Health, Latency, and Recovery | Separate host delay from device latency. Find a command in a simulated history log, preserve the evidence and interpret selected recovery checks. | 7 min |
| 3. Firmware Change and Device Security | Follow an update through activation. Compare signed measurements, check rollback protection and distinguish two sanitization outcomes. | 5 min |

The 24 slides include six narrated 3D films and six questions. The estimate includes reading and practice. Optional Summit viewing adds time. The release retains the four SCORM 1.2 entry identifiers, titles, order and launch paths. Individual slide positions changed and the new questions use separate identifiers.

## Review and feedback

- [Original course audit](review/original-audit.md) identifies risks in the earlier examples, films and explanations.
- [Slide-by-slide worksheet](review/rebuilt-check.md) maps claims and answer keys to [v2.8](https://www.opencompute.org/wp-content/uploads/2026/12/Datacenter-NVMe-SSD-Specification-v2.8-FINAL.pdf) and [v2.7](https://www.opencompute.org/documents/datacenter-nvme-ssd-specification-v2-7-final-pdf-1/). The course excludes the data-loss procedure with a conflicting log identifier on page 43.
- [Summit recording notes](review/summit.md) explain the three time links. The October sessions precede the final November text.
- [Film contact sheet](animations/proof/films.jpg) and [timing checks](animations/proof/validation.json) show the six sequences and their alignment with the narration.

Please send [course feedback to Academy](https://opencomputeproject.github.io/ocp-academy-courses/feedback/) or [open a course issue](https://github.com/opencomputeproject/ocp-academy-courses/issues/new). Include the module and slide, the wording in question and a page or requirement ID when available. Leave out private device logs and customer data.

## Editable source

[Course data](course.json) includes the slide text, cases, citations, glossary, transcripts and assessments. Narration scripts are in `audio/module*/`. [Film source and instructions](animations/README.md) accompany the finished films and poster frames in `figures/`. [Catalog copy](lms-catalog.md), [poster source](poster.json) and the [800 × 400 catalog image](thumbnail.png) are separate from the SCORM runtime.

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
