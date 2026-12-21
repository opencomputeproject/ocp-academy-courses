# Inside the OCP Storage Project

[Take the course on OCP Academy](https://academy.opencompute.org/learn/courses/104/inside-the-ocp-storage-project/lessons) · [Catalog description](lms-catalog.md) · [Course poster](thumbnail.png)

Why did an overnight backup start running late? How can a drive report a quick read while a person waits for a file to open? These two cases introduce the [OCP Storage Project](https://www.opencompute.org/projects/storage/) and the practical choices people make when they use storage systems. No experience installing drives is required.

## Learning path

Allow about 22 minutes, including a minute for orientation. Optional recordings and related courses take additional time.

| Module | Learner activity | Time |
| --- | --- | ---: |
| How the Storage Project Works | Find the right workstream, compare sound measurements from two drive bays and connect the result to shared testing methods. Explore 46 catalog records and identify a question for a public meeting. | 13 minutes |
| Deploying SSDs in Practice | Follow a pilot on one server. Compare two measures of latency, investigate a separate diagnostic timeout and decide whether the service is ready for a wider rollout. | 8 minutes |

The 32 slides include six narrated films and five knowledge-check questions. The first module links to the separate OCP L.O.C.K. and High Bandwidth Flash courses. The second offers three optional short films on drive settings, firmware activation and signed evidence.

## Using the references

The [Datacenter NVMe SSD Specification v2.8](https://www.opencompute.org/wp-content/uploads/2026/12/Datacenter-NVMe-SSD-Specification-v2.8-FINAL.pdf) supplies examples for the pilot. Consult the published document for exact requirements. The course is an introduction for people using storage systems. Participating suppliers can use the [NVMe SSD Feedback workstream](https://www.opencompute.org/projects/semi-private-workstreams/nvme-ssd-feedback/) for proposed specification changes.

- The example on slide 5 of Module 2 distinguishes the time the application waits from the interval measured by the drive. Learners can replay it from the knowledge check.
- The two-second deadline and the entries in the Admin Command History exercise are simulated. The history is about a request for a diagnostic log. It cannot establish the cause of the slow file.
- The rollout decision depends on opening the same file under similar conditions. The delay began before the firmware update.
- The viewing guide includes OCP Summit sessions and Storage Project Tech Talks. The contribution explorer is a historical selection. Refer to the [Storage contributions catalog](https://www.opencompute.org/contributions/?project=Storage) for current records.

[Share course feedback](https://opencomputeproject.github.io/ocp-academy-courses/feedback/) or [open an issue](https://github.com/opencomputeproject/ocp-academy-courses/issues/new). Please include the module, slide and suggested correction.

## Source and maintenance

[Course data](course.json) contains the slides, narration transcripts, glossary, sources, quiz answers and LMS metadata. The spoken scripts are in [audio](audio/). The [animation sources](animations/README.md) include timing and rendering instructions. The standard build uses the reviewed videos in [figures](figures/) and [resources/videos](resources/videos/).

Edit the [offline resource templates](resource-templates/) for the drive-bay activity, contribution explorer and viewing guide. [The resource builder](scripts/build_resources.py) stages those pages and creates the optional film page with inline captions, transcripts and source links. The Open Sans files in [assets/fonts](assets/fonts/) are distributed under the [SIL Open Font License](assets/fonts/OFL.txt).

This standalone course uses three SCORM 1.2 entries in order, Course Home followed by Modules 1 and 2. Course 104 was verified on 21 December 2026 in DC Technologies → Memory and Storage and the OCP Data Center Technologies catalog. The course slug in the source is also the local bookmark key.

## Build and verify

Run these commands from the repository root with the reviewed WAV files in the corresponding module1 and module2 folders under the audio directory. The repository build encodes MP3 delivery files. For a new recording, follow the [Academy Wizard narration guidance](../../skills/academy-wizard/SKILL.md) and recheck timing for every affected film.

~~~sh
course=inside-the-ocp-storage-project-workstreams
source_file="courses/$course/course.json"
python3 skills/academy-wizard/scripts/course_delivery_summary.py "$source_file" --check
python3 skills/academy-wizard/scripts/slides_course_qa.py "$source_file" --repo-root . --fail-on-flags
node skills/academy-wizard/scripts/render_lms_posters.mjs --repo-root . --course "courses/$course" --check
EXISTING_AUDIO_DIR=/absolute/path/to/reviewed/audio ./scripts/build-course.sh "$course"
~~~

Open the generated index.html in the build folder. Check that the quiz resources appear below the questions, that the replay leaves the learner’s answer intact and that the closing slide offers Share Feedback.
