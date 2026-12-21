# Inside OCP Hardware Management

Two servers report a memory warning. Only one identifies the affected part. Before sending a technician to the rack, what would you ask each server to tell you?

This introductory OCP Academy course follows that question from a single machine to a fleet. Learners choose a group, locate a public discussion and prepare one question they can share.

[Take the course on OCP Academy](https://academy.opencompute.org/learn/courses/108/inside-ocp-hardware-management)

## Course outline

| Module | Learner time | Activity |
| --- | ---: | --- |
| What can we learn from a remote server? | 8½ min | Look inside an Edge-MHS tray, locate the controller on a management card and trace an out-of-band request. |
| What needs to work across vendors? | 10 min | Compare Redfish capabilities, shared connections and error reports. Identify the teams behind two related specifications. |
| Where will you take your question? | 11 min | Match a question to a group, find a call and prepare a first contribution. |

The 30-minute estimate includes a half-minute introduction on Course Home, 28 narrated slides, three synchronized 3D films, six questions and a three-minute exercise. No prior firmware or programming experience is required.

## Take part

Start with the [Hardware Management Project](https://www.opencompute.org/projects/hardware-management/). Its call calendar is near the bottom of the page. Join the [project mailing list](https://ocp-all.groups.io/g/ocp-hwmgt) or use the [participation guide](resources/participation-guide.pdf) to find a subproject or workstream.

Module 2 introduces the [semi-private workstreams](https://www.opencompute.org/projects/semi-private-workstreams/) so learners can identify the sources of published specifications. The [Hyperscale GPU workstream](https://github.com/opencomputeproject/OCP-HM-Hardware_Management/wiki/Wiki-%E2%80%90-Hyperscale-GPU-Management-Workstream) develops the GPU & Accelerator RAS Requirements. A separate [RAS API workstream](https://github.com/opencomputeproject/OCP-HM-RAS_API/wiki) publishes the interface specification. Learners can use a fictional example and complete the course without signing up for a meeting.

## Maintaining the course

- [course.json](course.json) contains the slides, transcripts, quizzes, glossary, sources, media inventories and LMS metadata. Keep the narration scripts under `audio/moduleN/` aligned with the transcripts. Preserve pronunciation guidance when revising individual scripts.
- [Animation notes](animations/README.md) cover the shared 3D model and the timing of the three silent 1080p films. The slide player synchronizes each film with its narration. Recheck camera cues and labels after changing a recording.
- The English recordings use Leo with ElevenLabs full v4 and pitch-preserving pacing at 1.18×. The learner speed starts at 1.0×. The delivery format is 96 kbps mono MP3.
- The course-owned [participation guide](resources/participation-guide.pdf) is ready to use. To edit it, update [the guide script](scripts/render_guide.py) and regenerate the PDF using the dependencies listed there.
- The [catalog description](lms-catalog.md), [machine-readable export](lms-catalog.json), [poster definition](poster.json) and [English poster](thumbnail.png) accompany the course source.

Follow the [repository build instructions](../../README.md#build-a-course). The SCORM 1.2 syllabus has one entry for Course Home and one for each module. Keep generated narration, HTML and ZIP files in the build directory.
