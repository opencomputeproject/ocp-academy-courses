# OCP NVMe SSD Qualification and Operations

## Reviewer worksheet for the Academy beta

The 24-slide course and six answer keys agree with the cited requirements within the stated scope. One inconsistent identifier in the source is isolated below. This independent review covers instructional accuracy. It conveys no author endorsement, device qualification or authorization to operate on hardware.

Use [OCP Datacenter NVMe SSD Specification v2.8, final, November 17, 2026](https://www.opencompute.org/wp-content/uploads/2026/12/Datacenter-NVMe-SSD-Specification-v2.8-FINAL.pdf) for all page references except those explicitly marked [v2.7, final, January 8, 2026](https://www.opencompute.org/documents/datacenter-nvme-ssd-specification-v2-7-final-pdf-1/). Each row separates the source rule from the course scenario or advice. **Film** includes the script, caption and alternative text. Answer letters refer to source IDs. The player varies their order.

Reviewer ____________________  Date __________  Build ____________________

For each issue, record the module, slide, disputed wording, source page, ID and proposed correction. Leave out device records and personal information.

## Module 1 · Qualifying a drive

| Slide | Source check | Example or teaching choice | Evidence |
|---|---|---|---|
| 1, 7 | Applicable requirements depend on device and customer. | Two deliveries frame the case. The beta notice and supplier process are Academy guidance. | §§2–3, pp. 7–8 and §13, p. 265 |
| 2 · Film | Scope covers single-port PCIe NVMe SSDs. Some material can guide multiport designs. SSDs can retain data without power. | The server acts as host. The rack is illustrative. No indefinite retention guarantee is implied. | §3 and NVMe-1, p. 8. RETC-1, p. 228 |
| 3 | Base 2.2, NVM Command Set 1.1 and PCIe Transport 1.2 or later apply with OCP overrides. Vendor compliance report required. Customers can mix per-row A/B choices. | Start with the factory setting, check the customer section and compare the delivered drive. | §2 and NVMe-1, pp. 7–8. §13, pp. 265–267. MS-CONF-1–2, p. 287 |
| 4 · Film | Microsoft selects B, 512 bytes per logical block, for E1.S and A, 4,096 bytes, for E1.L. The names denote short and long forms. | Customer rules are real. The paired delivery is fictional. Other customers may choose differently. | FFE1S-1 and FFE1L-1, pp. 235–236. DP-CFG-1, p. 266. MS-CONF-1–2, p. 287 |
| 5 | The v2.7 log table ends at CAh. v2.8 adds CBh for fetched in-band Admin commands. Feature CCh sets the capacity in descriptors. | The earlier checklist is hypothetical. Distinguish log IDs from feature IDs. | v2.7 §4.8.4, pp. 26–27. v2.8 §§4.8.4, 4.15.2, pp. 29, 165. ADMR-3, p. 97. ACHSF-13, pp. 209–210 |
| 5 | TEL-14 keeps the OCP plugin requirement for telemetry Areas 1 and 2. The nvme-cli floor rises from 2.10 to 2.16. | These are two selected changes. The lesson makes no claim of a complete revision comparison. | v2.7 TEL-14, p. 83. v2.8 TEL-14, p. 100 |
| 6 · Quiz | **B** matches MS-CONF-2 for that setting. **C** locates history in CBh. | One observation cannot certify a drive. CAh is latency debug telemetry. CCh configures history. | DP-CFG-1, p. 266. MS-CONF-2, p. 287. §§4.8.4, 4.15.2, pp. 29, 165 |

## Module 2 · Health, latency and recovery

| Slide | Source check | Example or teaching choice | Evidence |
|---|---|---|---|
| 1, 9 | Host wait, device timing and Admin history answer different questions. | A slow read and a timeout share a fictional report. No causal link is assumed. | §22.2, p. 287. ACLD-5–8, pp. 95–96 |
| 2 | 02h Percentage Used depends on actual average program/erase cycles. C0h physical writes include metadata. Most fields refresh in the background. | Align byte deltas by interval and keep collection context. A read need not refresh counters. | STD-LOG-2–4, p. 21. SLOG-6–8 and SMART-1, pp. 30–31 |
| 2 | 07h is host-initiated. New 08h captures arise only from errors. Snapshots may differ in time. | Check generation time. A read of 07h can retrieve an earlier capture. | STD-LOG-7–8, p. 21. §4.9.2, p. 97. TEL-21, 28, pp. 101–102 |
| 3 · Film | Active measured latency spans submission-queue fetch through completion-queue update. Configuring Feature C5h resets the C3h active and static buckets. | The example includes host waiting before and after the measured interval. Save readings before reconfiguration. | LMLOG-5–6, p. 54. §§22.2, 22.2.2.5, pp. 287, 291 |
| 4–5 · Film | CBh is newest first. For Get Log Page 07h, in-progress 1 and valid 0 leave completion unknown. The zero duration is invalid here. CTO-1 allows ten seconds from submission to completion for this command. | All IDs, durations and the two-second host deadline are simulated. Controller 0012h fetched 004Dh. Neither a timeout violation nor failure is established. Zero alone is ambiguous because asynchronous event requests also report zero. | CTO-1–2, p. 20. ACLD-1, 3–8, pp. 95–96. ADMR-2–3, p. 97 |
| 6 | Finite CBh history persists across resets and power cycles. It includes fetched incomplete commands and excludes out-of-band NVMe-MI. Any accepted CCh limit setting clears descriptors. Zero also disables logging. | Preserve CBh and the host trace, even before rewriting the same limit. A missing row cannot settle submission. | ADML-3–5, p. 94. ADMR-1–3, pp. 96–97. ACHSF-13, pp. 209–210 |
| 7 | META-CONF-4 prohibits C1h on covered devices. In applicable notification or fatal-status flows, step 13 recommends RAE=1 on the extra C1h read. Step 14 retrieves 08h before Device Recovery Action 1. | Selected checkpoints only. Earlier reset steps may apply. A timeout alone supplies no reset instruction. | META-CONF-4, p. 281. §4.8.7.1, pp. 43–50 |
| 7 | Admin checks include Identify Controller, 03h, active-slot reactivation with 011b, short self-test when appropriate and C1h. All submitted checks must succeed. Any I/O abort with SCT 00h and SC 06h fails the I/O test. | One successful Identify falls short. The I/O criterion tests error mode, without establishing application performance. | EREC-FUNC-2–3, p. 42. Steps 18–19, pp. 46, 49 |
| 7 | After recovery, the first C1h read with RAE=0 archives and clears a nonzero Error ID. An unrecovered device retains it. | Distinguish evidence collection from the later clear. | EREC-FUNC-5, pp. 42–43. Step 20, pp. 46, 50 |
| 8 · Quiz | **C** preserves evidence and leaves outcome open. **A** identifies a failed I/O recovery test. | Both scenarios are hypothetical. A same-limit write would clear history. The abort pair cannot identify the original cause. | ACLD-6–8, pp. 95–96. ACHSF-13, pp. 209–210. EREC-FUNC-2–3, p. 42 |

## Module 3 · Firmware change and security

| Slide | Source check | Example or teaching choice | Evidence |
|---|---|---|---|
| 1–2 | Verify both CNSA 1.0 classical and CNSA 2.0 post-quantum signatures before image commit completes and before activation, during updates and on every reboot. C0h SMART-22, bytes 151–144, reports running SVN. A lower SVN bars commit and activation. A lower-SVN Commit returns 13h. | Running 7 and candidate 6 are examples. Equal or higher passes only the SVN comparison. The product revision is separate. | SMART-22, p. 36. FWUP-8, 32, pp. 159, 162. SEC-1, 3, p. 249 |
| 3 · Film | Download stages the image. Support for all four Commit actions includes immediate activation without reset, 011b. An unavoidable reset requires a vendor waiver request. Slot 1 is read-only to the host. At least two slots are writable. | Example uses unchanged SVN, active slot 2 and target slot 3. Check the slot and revision after activation. | STD-LOG-5, p. 21. FWUP-3–4, 6, 15, 20, pp. 158–160. FWUP-30–31, p. 162 |
| 4 | Interruption must leave a usable old or new revision. Corruption triggers same-image backups. Another writable slot requires matching revision and identical signatures. On exhaustion, fall back to slot 1 unless SVN would fall. Successful writable-slot activation that raises SVN also updates slot 1. | Separate failure cases. The higher-SVN case differs from the film’s unchanged SVN. | FWUP-18, 20, 22, p. 160. SEC-3, p. 249 |
| 5 · Film | SPDM supports signed current firmware measurements. A manufacturer signs the CoRIM reference for a product family. Instance identifiers stay outside that manifest. | Authenticate and compare. The team’s pause on mismatch is a rollout decision. Keep serial identity separately. | SPDM-1, p. 255. CERT-1, SFM-1–9, pp. 259–260 |
| 6 | In-band Lockdown is required for A and prohibited for B. Sanitize Status is 81h. Crypto Erase must meet Purge. If Block Erase or Overwrite cannot alter media holding user data, permanent logical inaccessibility is required and the result is Clear. | The organization decides whether Clear suffices. Access restrictions cannot demonstrate erasure. | NVMe-AD-7, 14–16, p. 11. SEC-43–44, p. 252. DP-CFG-11, pp. 266–267 |
| 7 · Quiz | **A** rejects the attempted lower-SVN Commit with 13h despite valid signatures. **B** pauses to investigate. | A reset cannot bypass rollback protection. Pausing applies to the example. Adding a serial number violates the family-manifest rule. | FWUP-8, p. 159. SEC-3, p. 249. SFM-2, 4, 6–8, p. 260 |
| 8 | No additional technical requirement. | Completion and feedback directions are Academy instructions. | Course Home and completion slide |

## Disposition of earlier findings

| Original topic | Result in this build |
|---|---|
| Scope, factory timing and acceptance record | Single-port scope and baseline added. The generic mixed timing example was replaced by the two Microsoft sector sizes. No Identify-ready timing test, C4h/C5h disclosure review, exception process or full qualification plan is taught. |
| Revision comparison and telemetry | Two deltas retained. Personality, detailed format flags for optional Areas 3–4, C9h decoding, detailed latency bins and CAh triggers are outside this introduction. The health, timing and evidence distinctions remain. |
| Incident and recovery | Simulated host deadline, descriptor validity, same-limit clearing, customer exception, tests and Error ID transition clarified. Detailed fallback and reset branches remain in the linked workflows. |
| Update and retirement | Mandatory immediate activation, slot roles, failover, rollback, signed family reference and Clear/Purge conditions corrected or expanded. Detailed event correlation, secure boot implementation, Opal locking ranges and broader rollout testing are omitted. |
| Assessments and duration | Six revised questions cover the cases. The 18-minute estimate includes Home, reading and activities. Optional recordings add time. |

### Source question for reviewers

[EREC-FUNC-6 item 1, p. 43](https://www.opencompute.org/wp-content/uploads/2026/12/Datacenter-NVMe-SSD-Specification-v2.8-FINAL.pdf#page=43) prints C0h for Error Recovery in a data-loss case. The [log table, p. 29](https://www.opencompute.org/wp-content/uploads/2026/12/Datacenter-NVMe-SSD-Specification-v2.8-FINAL.pdf#page=29) assigns C0h to extended health and C1h to Error Recovery. [§4.8.7.2 and EREC-3, pp. 50–51](https://www.opencompute.org/wp-content/uploads/2026/12/Datacenter-NVMe-SSD-Specification-v2.8-FINAL.pdf#page=50) locate Device Recovery Action 1 in C1h. The lesson follows the table and excludes EREC-FUNC-6. Seek specification-owner clarification before teaching that data-loss procedure.

### Review limits

Checked slide text, six glossary entries, quiz options and feedback, the six film scripts, and all 24 narration masters by listening. The spoken material totals about 7 minutes 24 seconds. Technical claims use the final specifications. Optional Summit material is context. Final video rendering, LMS operation, author review and hardware validation are separate checks.

Reviewer decision ____________________  Open items ______________________________________
