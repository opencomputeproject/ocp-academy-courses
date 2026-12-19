# 2026 OCP Global Summit recording and link audit

Checked 19 December 2026. The [Storage track archive](https://www.opencompute.org/events/ocp-summit/2026-ocp-global-summit/recorded-content/#storage) lists all three recordings and slide decks. The October sessions provide optional industry context. The update panel described publication as pending on slide 3. Use the [final v2.8 specification](https://www.opencompute.org/wp-content/uploads/2026/12/Datacenter-NVMe-SSD-Specification-v2.8-FINAL.pdf), dated 17 November 2026, for requirements and assessment answers.

## Recommended viewing

| Link and suggested range | What to look for |
| --- | --- |
| [Shared testing methods, 1:13–2:18](https://www.youtube.com/watch?v=-_1qUqRO7OU&t=73s) | How does a team turn a requirement into a repeatable device test? The examples cover earlier revisions. [Testing slides 2–5](https://drive.google.com/file/d/1pybGp7p-sVTKjC024V_c3CWYtw2Fv_O7/view?usp=drivesdk) |
| [Latency monitoring, 6:46–7:34](https://www.youtube.com/watch?v=qUMEHhXG_dE&t=406s) | Why might a host check miss a brief stall? Look for the transition to [telemetry slide 8](https://drive.google.com/file/d/1j6nUPKC0umG9lqg1vknzoA46Q_RG2cQd/view?usp=drivesdk). |

For an Admin Command History exercise, [3:50–4:20 in the update panel](https://www.youtube.com/watch?v=DToruxPGhhQ&t=230s) shows [slide 5](https://drive.google.com/file/d/1qJJBxqiiYOG6xguOLDMWkiN5qbnYHNDn/view?usp=drivesdk) at four consecutive 10-second preview points. The slide connects configurable logging to host software debugging. Check final §4.8.17 and the ACHSF requirements for precise behavior.

## Original cues

| OCP recording and duration | Review of the original course links |
| --- | --- |
| [Testing for NVMe SSD compliance](https://www.youtube.com/watch?v=-_1qUqRO7OU) · 20:03 | 1:13 opens on shared testing. [12:07–12:53](https://www.youtube.com/watch?v=-_1qUqRO7OU&t=727s) introduces vendor test settings. The phased qualification example appears later, around 13:10 on slide 19. |
| [Advances in SSD telemetry](https://www.youtube.com/watch?v=qUMEHhXG_dE) · 13:09 | [2:58](https://www.youtube.com/watch?v=qUMEHhXG_dE&t=178s) introduces the Micron and Meta monitoring process. Later examples use illustrative data. 6:46 leads into latency monitoring. [8:46–10:20](https://www.youtube.com/watch?v=qUMEHhXG_dE&t=526s) shows data areas on slide 10. |
| [Storage specifications and customer priorities](https://www.youtube.com/watch?v=DToruxPGhhQ) · 33:26 | [1:16–4:20](https://www.youtube.com/watch?v=DToruxPGhhQ&t=76s) covers the v2.8 preview. [9:23–10:16](https://www.youtube.com/watch?v=DToruxPGhhQ&t=563s) shows Google's security priorities. [22:51–24:13](https://www.youtube.com/watch?v=DToruxPGhhQ&t=1371s) falls within open discussion. The specific exchange about Admin Command History could not be confirmed independently. |

All eight original YouTube links and the proposed 3:50 link returned the expected Open Compute Project video ID and a playable status. The original cue labels in `course.json` and `_outline.md` were compared with public YouTube preview images sampled every 5 or 10 seconds and the session PDFs. Caption requests returned no text. The ranges identify visible topics and approximate viewing windows. Playback continues past the suggested end. No videos were downloaded.

## Other destinations

The [OCP Storage Project](https://www.opencompute.org/projects/storage/) and Summit archive resolve. The archive's `#storage` anchor jumps to the relevant table. The original [L.O.C.K. README](https://github.com/opencomputeproject/ocp-academy-courses/blob/main/courses/ocp-lock-secure-key-management-for-self-encrypting-storage/README.md) is for contributors. For learners, use [L.O.C.K. in OCP Academy](https://academy.opencompute.org/learn/courses/68/ocp-lock-secure-key-management-for-self-encrypting-storage). This route returned HTTP 200 and matches the [Open Systems for AI course source](https://raw.githubusercontent.com/opencomputeproject/ocp-academy-courses/main/courses/open-systems-for-ai/course.json). The [public catalog](https://academy.opencompute.org/learn/public/catalog/view/3?ctldoc-catalog-0=category_id-6) lists the course. Authenticated launch was outside this check.
