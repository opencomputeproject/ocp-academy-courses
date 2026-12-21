# Data Center Basics translation checks

The seven editions follow the English 3D revision merged in [#174](https://github.com/opencomputeproject/ocp-academy-courses/pull/174). Their existing localized SCORM syllabus titles are retained so the refresh can use the same LMS entries.

| Area | Release checks per edition |
| --- | --- |
| SCORM 1.2 | Course Home first, then four module SCOs. Compare the organization, identifiers, titles, order and launch files to the previous edition. The resource lists include the new films, posters and stills. |
| Lesson structure | 78 slides across four modules. Check slide types, reference targets, question IDs and answer keys against English. |
| Practice | Four ungraded activities replay the relevant moment on the localized narration clock. The bottling-line simulation explores local inspection and delayed reporting. |
| Assessments | Four pairs of single- and multiple-choice questions and two matching exercises. Submit the correct choices in a muted browser and verify feedback. |
| Narration | 34 new Eleven v4 recordings including revised cooling terminology and 34 unchanged MP3s. Check the 68 script and voice receipts, audio tails and delivery hashes. Retain WAV masters outside the repository. |
| Media | Twelve silent 3D films, localized posters and two follow-up stills. The ten original English recordings retain their audio, translated subtitles and English subtitle option. Compare the originals and VTT tracks byte for byte. |
| Layout | Check all 78 slides at 1440 × 900 and 390 × 844. Verify navigation in local, review and simulated LMS playback. |
| References | Verify the current Meta FBOSS, Open Rack and Intro to OCP destinations and the common feedback page. Check for retired learning plans and Cisco references. |
| Catalog | Each locale includes editable catalog data and a 95-minute learner estimate. The course shares the English thumbnail. |

## Editing

Use [the locale builder](authoring/build_translation.py) with the MP3 directory from the matching release. It verifies the source fingerprint and each MP3 before rendering. The versioned film files support course builds without another render. The [film editing notes](authoring/LOCALIZED_FILMS.md) explain how timing and label data relate to the shared scenes.

Translations were machine-assisted and received targeted technical corrections. Automated tests do not establish native-speaker approval or listening quality. Human language and listening review remain open.
