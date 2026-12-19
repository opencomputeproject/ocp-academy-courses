# OCP NVMe SSD Qualification and Operations

## Audit of the original SCORM 1.2 course

**Revise before reuse.** The original already cites the final specification. Its six answer keys are defensible. The largest risks are a missing timer start, incomplete recovery and failover criteria, and a video that presents a required activation mode as optional. Keep the timeout exercise and the decision to pause a rollout on a measurement mismatch.

Page numbers and requirement IDs below refer to OCP’s [final v2.8 specification, November 17, 2026](https://www.opencompute.org/wp-content/uploads/2026/12/Datacenter-NVMe-SSD-Specification-v2.8-FINAL.pdf) unless marked [v2.7, January 8, 2026](https://www.opencompute.org/documents/datacenter-nvme-ssd-specification-v2-7-final-pdf-1/). The cover identifies each edition. The v2.8 change list on pp. 275–281 may omit changes.

**High** means a learner could make a wrong acceptance, recovery or release decision. **Medium** marks an omitted condition or ambiguous explanation. **Keep** identifies sound content. Slide numbers follow the original course. Apply corrections to the visible material and narration together. Video rows also cover the graphic, poster and caption.

## 1. Qualifying a drive

| Slides | Priority | Finding and action | Evidence |
|---|---|---|---|
| 1–2, 8, 10 | Keep | Retain the lifecycle, per-row customer choices and test record. Present the record as a practical method. | §§2–3, pp. 7–8 and §13, pp. 265–267 |
| 3 | Medium | State the boundary of single-port PCIe NVMe SSDs. Multiport use is guidance. Name the Base 2.2, NVM Command Set 1.1 and PCIe Transport 1.2 baselines or later, subject to OCP overrides. Require the vendor report and disclosure of unlisted supported options and vendor features. | §3 and NVMe-1–3, p. 8 |
| 4, video | High | The 4,096-byte A choice and B timing limits are right. With no shutdown underway, time from setting `CC.EN=1` through successful Identify. Allow ≤10 s after normal shutdown or ≤60 s after abrupt shutdown. Keep I/O readiness separate. Azure requires support for A on rows 2–13, so keep Microsoft’s sector-size example distinct from this B timing case. | TTR-1–2, p. 219. DP-CFG-1, 8–9, p. 266. MS-CONF-1, 2, 7, p. 287 |
| 5–6, video | Medium | Keep C4h capabilities and C5h disclosures separate from test results. Label the video’s 4,096-byte result **DP-CFG-1 A**. B specifies 512 bytes. A customer’s accepted exception still records a gap against the requirement. | §§4.8.10, 4.8.12, pp. 69–78. DP-CFG-1, p. 266 |
| 7 | Medium | Keep the five selected changes, with the qualifications below. | §19, pp. 275–281 and controlling clauses below |
| 9 | Keep | Quiz keys are **A** (profile) and **A, C** (evidence). Include the timer start in feedback. An exception decision supports traceability. | TTR-1, p. 219. DP-CFG-1, 8, p. 266. URLP-1, 3, pp. 77–78 |

### What actually changed in slide 7

| Topic | v2.7 baseline | v2.8 qualification action |
|---|---|---|
| Admin history | Absent from the log table, pp. 26–27. | Test CBh in-band fetch records across resets and power cycles. Check CCh configuration separately. ADMR-1–3, pp. 96–97 and ACHSF-13, pp. 209–210. |
| Telemetry | CAh existed. TEL-14 used nvme-cli 2.10+ for Areas 1–2. SEC-22 pointed to vendor tools for Areas 3–4. See pp. 27, 47, 83, 210. | Use the OCP plugin for nvme-cli 2.16+ for Areas 1–2. Check required format support separately from the contents of optional Areas 3–4. TEL-5, 14, pp. 99–100. SEC-22, p. 251. |
| Recovery | C1h and both host workflows already existed, pp. 39–42. | Test explicit Admin, I/O, fallback and Error ID procedures. EREC-FUNC-2–5, pp. 42–43. |
| Personality | Profile table ended at DP-CFG-13, p. 224. | DP-CFG-14 A prohibits Feature 22h. B requires it and personalities 00h, 02h and 03h. Disclose extras. See p. 267. |
| Firmware trust | Dual signing already applied. SBT-4 already referenced CNSA 2.0. SPDM minimum was 1.4. SEC-1, p. 208 and SBT-4, SPDM-1, p. 214. | Verify explicit CNSA 1.0 and 2.0 signatures. Check SPDM 1.4.1+, compatibility back to 1.1 and dual-bank certificate slots. SEC-1, p. 249. SBT-1, 4 and SPDM-1, pp. 254–255. |

## 2. Health, latency and recovery

| Slides | Priority | Finding and action | Evidence |
|---|---|---|---|
| 1–3, 10 | Keep | Keep 02h and C0h distinct. Estimate write amplification from aligned byte deltas with positive host writes. SMART-1 includes metadata. Most counters can lag by ten minutes. | STD-LOG-2–4, p. 21. SLOG-6–8 and SMART-1, 3–4, pp. 30–31 |
| 4, video | Medium | Keep the device interval from queue fetch to completion posting. Each qualifying Read, Write or Deallocate increments one unsaturated bucket. B2 covers C ≤ latency < D. Timestamps need not update on every count. Capture C3h before reconfiguring Feature C5h, which resets both bucket sets. A configured trigger captures one CAh log until discarded. | LMLOG-2, 5–9, pp. 54–55. §4.8.16, pp. 92–94. §§22.2, 22.4, pp. 287–294 |
| 5 | Medium | For 07h, CTHID=1 requests fresh data and 0 retrieves the prior snapshot. Preserve 08h for error context. C9h supplies names. For Area 4, check Identify Controller and set extended Area 4 support in Host Behavior Support before requesting it. C4h DCLP-15 bits 1 and 0 must both be supported. Feature C8h selects the format. In Area 1 byte 34, the full and partial flags for Areas 3–4 cannot both be set. | §4.8.15, pp. 85–92. TEL-21, 26, 28, pp. 101–102. DCLP-15, p. 76. TELDF-69, pp. 145–146. TEL-CFG-SF-18–19, pp. 198–199 |
| 6, video | High | Separate the notification and fatal-status paths. Cache reset guidance at initialization. In the applicable flow, retain the event on the extra C1h read at step 13 (RAE=1 recommended), collect 08h at 14, then follow indicated actions. Respect terminal branches and Base recovery fallback. META-CONF-4 prohibits C1h on covered drives. | §4.8.7.1, pp. 41–50. EREC-FUNC-4, p. 42. META-CONF-4, p. 281 |
| 6, 8 | High | At final verification, require successful Identify Controller, 03h, current-slot reactivation with CA=011b, short self-test when appropriate, and C1h. The I/O test fails on an abort with SCT=00h and SC=06h. After recovery, the first C1h read with RAE=0 moves a nonzero ID into history and clears it. A failed recovery preserves the ID. | EREC-FUNC-2, 3, 5, pp. 42–43. Steps 18–20, pp. 46, 49–50 |
| 7–8 | Medium | Label the two-second deadline as simulated host policy. Get Log Page has a ten-second submission-to-completion limit here. The reset interrupts the observation. CBh establishes fetch of 004Dh, invalid status and an in-progress record. Outcome and cause remain open. Preserve the log before any accepted CCh limit write, even the same value. Zero disables logging. | CTO-1–2, p. 20. ACLD-5–8 and ADMR-1–3, pp. 95–97. ACHSF-13, pp. 209–210 |
| 9 | Keep | Latency **A** and history **A, B, D**. Out-of-band NVMe-MI is excluded. One successful Identify cannot establish full recovery. | §22.2, pp. 287–290. ADMR-3, p. 97. EREC-FUNC-2–3, p. 42 |

## 3. Firmware change and security

| Slides | Priority | Finding and action | Evidence |
|---|---|---|---|
| 1–2, 8, 10 | Keep | Retain baseline, service checks and change records as operational practices. Completion describes the course only. | STD-LOG-5, 9–10, p. 21. FWUP-31, p. 162. SFM-1–9, pp. 259–260 |
| 3, video | High | The video makes immediate activation appear optional and draws the download into slot B. Show controller staging before Commit. Require support for CA 000b, 001b, 010b and 011b, including immediate activation without reset. A vendor must request a waiver for an unavoidable reset. Identify the two example writable slots and separate read-only slot 1. | FWUP-3–4, 6, 15, 20–21, pp. 158–160. FWUP-26, 30–31, pp. 161–162 |
| 4 | High | Keep both valid interruption outcomes. For corruption, exhaust same-image copies. Using another writable slot requires matching revision and identical signatures. Then fall back to read-only slot 1 unless that would reduce the security version. A lower-version Commit returns 13h. | SMART-22, p. 36. FWUP-8, 18, 20, 22, pp. 159–160. SEC-3, p. 249 |
| 5, video and 7 | Medium | Replace singular signature wording with both signatures. Keep the rollout hold. Authenticate the device and signed current measurements, then verify against the manufacturer-signed product-family reference manifest in CoRIM format. Keep serial identity separate from that manifest. | SEC-1, p. 249. SEC-25–26, p. 251. SPDM-1, p. 255. CERT-1–3 and SFM-1–9, pp. 259–260 |
| 6 | High | In-band Lockdown is required for A and prohibited for B. Apply Opal only to TCG devices. Retain 81h for Sanitize. Crypto erase must meet Purge. Block erase or overwrite yields only Clear when user media cannot be altered and is made permanently logically inaccessible. Hold release if policy requires Purge. | NVMe-AD-7, 14–16, p. 11. SEC-43–44, p. 252. §12.5, pp. 261–265. DP-CFG-11, pp. 266–267 |
| 9 | Keep | Rollback **A** and release **A, C, D**. Specify the running image as comparator. For power-cycle activation, compare with the image running just before the cycle. Require authenticated measurements in the release answer. | SEC-3, p. 249. SFM-1–9, pp. 259–260 |

## Checks and limits

- Reviewed all 30 slides, 30 narration scripts, the four glossary entries, six question sets including distractors and feedback, and 35 slide-level PDF references. All HTML transcripts match the course data. Ten scripts use equivalent spoken forms. No glossary correction was identified.
- All 50 original ZIP entries matched the working files. The manifest has Home plus three module SCOs. Catalog estimates total 48 minutes (1 + 15 + 17 + 15), including activities and excluding optional Summit viewing. The 30 decoded MP3 files total about 18 minutes 23 seconds. The delivery format is marked approved. All 30 slide audio flags are false, so the metadata does not establish individual approvals.
- All six MP4 hashes matched the text inventories. Checks covered all posters and eight frames per video. Paired durations differed by at most 0.05 seconds. This review covers scripted wording and sampled visuals. It does not certify spoken pronunciation, every frame, Summit excerpts, LMS behavior, or any drive’s compliance.
