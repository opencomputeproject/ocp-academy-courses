# Publishing prepared SCORM packages

## Destination and authorization

For the OCP Academy workflow, store SCORM packages in the **Training Materials Library** at `/tmrepo/manage`, then import or assign those library items to the course. Do not infer that a course-edit URL authorizes direct course-only uploads.

Before uploading, identify the intended library folder and its parent path. **Ask which library folder to use if the user has not specified one and the current session has not established it.** Reuse an already specified destination without asking again. A matching course title is a useful candidate, not sufficient evidence to choose a destination silently. Verify the live folder and existing materials before writing. Preserve unrequested English packages. For a compatible English refresh, preserve the existing material identity, version and course associations.

For example, the destination for the Intro to OCP editions is `Docebo / Intro to OCP (101)` (folder ID 11 when inspected on 2026-11-09). That library folder is distinct from course 96's language folders. Resolve current IDs from the live API inventory, or the UI when no suitable API is available, rather than assuming the example remains current.

## Choose the transport per operation

Inspect the tenant's current documented schemas before choosing an upload or assignment route. Use an available authorized API client for supported inventory, folder lookup, content-language settings, uploads, versioning, course assignments and readback. Confirm that the operation preserves the required SCORM type, library backing, version and course language-folder placement. A browser-only upload does not make the browser necessary for assignment or metadata updates.

On OCP Academy on 2026-11-10, public `tmrepo` create/upload schemas allowed only xAPI (`tincan`), so native library SCORM upload was required. Recheck this rather than treating it as a permanent limitation. Do not submit SCORM as xAPI or use guessed/private upload endpoints. For each unsupported operation, use the native UI fallback below and briefly explain why it is needed. Authentication or permission failures follow the skill's stopping rules, not automatic UI retries.

## SCORM overwrite preflight

Compare the replacement ZIP's root `imsmanifest.xml` with the live Docebo syllabus for the exact linked material and, when available, the manifest of the deployed ZIP. Check the SCORM edition and organization, ordered entry count, item and resource identifiers, launch paths, and every learner-visible syllabus title. Record the number of instructional modules and the number of tracked entries separately. For example, Course Home plus four modules is five entries. If a required comparison is unclear, identify what could not be verified before changing the live material.

- **Same structure and same syllabus titles.** Use **Overwrite current version** for a compatible content refresh. Verify the delivered revision and the retained syllabus, associations, version and tracking.
- **Same structure with a renamed syllabus title.** An overwrite can refresh the course files while Docebo retains the previous title. This happened to Module 4 of OCP Academy course 69 in December 2026. Flag the exact old and new titles before publishing. An overwrite is appropriate only if the user accepts the retained label or a supported, verified in-place edit can update it. For a fresh import, verify the replacement's imported titles in the **Training material preview** before changing the live association. Use an authorized test course if the preview cannot verify the required behavior.
- **Different count, organization, item identifiers, launch structure or SCORM edition.** Treat this as a migration. Docebo documents creating a new library version for structural changes within the same SCORM edition. Verify with a test that it imports the expected syllabus and explain the effect on in-progress learners before using it live. A SCORM edition change requires a fresh library item.

## Swap training material and compare course statistics

**Link first, but do not promise a tracking transfer.** A fresh library item has its own attempt history. [Docebo's unlink guidance](https://help.docebo.com/hc/en-us/articles/10969644989330-Managing-content-from-the-Training-material-page-in-courses) distinguishes course completion from material tracking. The old item's statistics disappear from this course report when unlinked. Unlinking its last course loses its tracking even if the file stays in the library. Keeping a ZIP or matching the syllabus does not restore attempts.

### Before linking

1. Identify the course ID, language folder, old library ID, version, course organization (row ID), and **all** course associations. Record scoring and playback settings. A same-title upload can have a different ID and different defaults.
2. Capture two baselines for **Active enrollments** using an authorized API or the course's **Reports** tab. Use every page or a complete export.
   - **User statistics:** enrollment and access counts, course status, completion date, displayed Training material time (or Total time in Course Summary), and **Progress** for each learner.
   - **Training material statistics:** open the exact old item. Count first attempts, in-progress attempts, completions and not-started records. Match these users to their course records; finishing one language edition and completing the course are different measures.
3. Match by stable learner identifier, not page position. Keep the mapping and any raw reports private. Check unique row counts and reconcile status totals with the report. Some pages have an extra blank cell next to Progress; verify the time and status fields on each layout. If the baseline is incomplete, stop before the swap and explain the missing comparison and risk.
4. Tell the user how many learners have started or completed the old item and that resume data, attempts and the course Progress percentage can reset even when completion survives. Resolve consent for tracking loss before exposing duplicate entries. Follow the active confirmation policy for irreversible actions. Approval for one migration is not standing authorization.

### Swap and verify

1. Upload a **new** library item, match the original playback and scoring settings, and confirm the new syllabus in preview. Link the verified ID and version to the existing course's intended language folder **while the old item is still linked**. Verify both associations, distinct row IDs, launch and titles. If the new item cannot be verified, leave the old one linked and report the partial state.
2. Unlink only the old row, identified by ID, not title or position. Leave bulk completion unchecked unless explicitly authorized. Do not unenroll, re-enroll or mark learners complete to repair a percentage.
3. Reload the course. Verify only the replacement remains in that folder and other languages are unchanged. Check the old and new library usage records. Permanent library deletion is separate: only delete the retired ID if authorized, its usage is zero and the replacement works. Verify the deletion.
4. Refresh both reports with the same scope, opening the **new** item for the material comparison. Match the same learners, report added or missing rows separately, and compare:
   - Course enrollment and access, status, completion dates and time at the displayed precision.
   - **Progress** transitions, including how many learners stayed Completed but fell from 100% to 0%.
   - Old-to-new material status transitions, especially In progress or Completed to Not started, and whether previous attempts carried over.

Report actual changes and any gaps using aggregate counts only. Unchanged totals alone do not prove individual tracking was preserved. Never put learner records, identifiers, reports or admin screenshots in a public PR.

### Observed outcomes, not guarantees

- **OCP Academy course 52, Traditional Chinese:** after linking first, all 468 active enrollments matched, including 359 with access. All course statuses, 163 completion dates and displayed times were unchanged. One completed learner's Progress fell from 100% to 0%. The new item showed Not started for all five who had used the old one (four in progress, one completed).
- **OCP Academy course 69:** all 117 active enrollments, 93 learners with access, 39 completions, completion dates and displayed times were retained. All 39 completed learners went from 100% to 0% Progress. Check the actual scope of loss on every replacement.

## Upload and link

- Reuse the prepared ZIPs unchanged. Check the root manifest and file integrity, and run the SCORM overwrite preflight for any replacement. Verify any user-specified overwrite condition before uploading. Match each ZIP to its prepared catalog locale; never overwrite the English package with a translated edition.
- Classify each requested edition as a **new material**, **compatible refresh**, or **migration** from the live inventory and the preflight. Avoid duplicates during compatible refreshes.
- For brand-new editions, upload through a suitable documented API; if none is available, select the verified library folder and choose **New → SCORM**. Retain the established playback and scoring settings. Verify the saved title, folder and version before moving on. API assignment records or the library row's **Courses** count distinguish a library item from a course-only upload.
- For the native uploader fallback, **New → SCORM opens the file chooser directly**, before any editor appears. Arm the browser file-chooser event before selecting SCORM. When the chooser supports multiple files, select all brand-new language ZIPs in one batch rather than submitting one at a time. Docebo manages its own concurrency (two uploads at a time in the verified OCP Academy run). A seven-file batch completed successfully on 2026-11-10 and produced seven active SCORM library records in the selected folder, each with one version. Do not interpret the absence of an editor as failed navigation or retry the upload; inspect the file chooser/upload status first. Wait for every file to finish uploading, scanning and processing, then verify each resulting title, folder, status and version. Do not navigate away during the queue or retry an entire uncertain/partially completed batch; inventory the results first and follow the skill's stopping rules.
- For an existing-material refresh, open that exact library material's editor, use **Upload file**, and select the matching ZIP and **Overwrite current version**. Preserve the library material ID, version ID and count, course associations, playback and scoring settings, and learner tracking. Check SCORM and SCO compatibility before replacing the package. If the target or an upload decision is unresolved, including an unexpected structural migration or tracking-reset prompt, ask the user before saving. Verify the replacement and retained identity, version, and associations after saving.
- For an in-place SCORM overwrite, a retained library version date or LMS syllabus label does not prove which package is served. Verify a distinguishing change in the delivered content when the API does not expose a package fingerprint. For a Slides course with a silent Course Home, use that entry without starting a narrated module. Verify the syllabus count, order and displayed titles separately. Report any titles Docebo retained.
- Assign the corresponding library material to each intended course language folder through a documented API that supports this placement. If no suitable API is available, use **Add training material → Training material library** in that folder. Verify the library source/version and one correct package per language, with no duplicate course-only material. Preserve the existing English association and the translated LMS summary fields.
- In OCP Academy's legacy library picker, select the exact material row and its version, then use the active **Confirm link** in the wizard. The picker also exposed a same-named submit input; activating that input dismissed the picker without assigning the selected material in the verified run. Wait for the selected language folder's count and displayed material title to update before continuing. If the result is uncertain, inspect/reload the saved folder before repeating an assignment.
- Save course-material changes sequentially. OCP Academy demonstrated shared session folder state across simultaneous course-edit tabs; selecting a folder in one tab could affect where another tab's upload landed. Inspect each final folder instead of trusting the form's earlier context.

## Replacing course-only copies

Inventory the existing course-only organization IDs and the English library association before replacing anything. Check for a documented API that promotes existing material to the library while preserving its tracking and association. If none is available, **inspect each course-only item's action menu for `Upload to the Training material library` before uploading duplicate ZIPs.** That action opens a destination-folder dialog; select the agreed library folder and upload. When promotion produces the requested library-backed course association, prefer it to deleting and recreating the material. Verify the library item and course source/version, and preserve the original course organization ID and language-folder placement. Explain this equivalent, less disruptive method to the user.

When promotion is unavailable or does not yield the requested result, prepare and verify new library editions before replacing the old associations. Remove only the user-authorized foreign-language associations; never disable multilingual content management, remove language folders, or delete the English material as a shortcut.

Establish the removal and tracking semantics from the documented API or, for UI fallback, the removal dialog. Unlinking a library item is different from permanently deleting a material or its learner tracking. Follow the active confirmation policy if irreversible deletion is required, and do not silently accept a tracking reset. If the product offers a way to promote the existing material into the library while preserving tracking and yielding the requested library association, consider that instead of destructive replacement.

After linking, verify every course language folder and the library usage records through API readback where available; use the UI for any facts the API cannot establish. Confirm unrequested English content is unchanged, or, for an authorized English refresh, that the replacement preserved its identity, version, associations and tracking. When learner-language behavior requires a UI check, inspect the selector without playing audio. Save a credential-free inventory of library IDs, course organization IDs, versions and any unresolved removal step; include screenshots for UI checks actually performed. Do not open the browser solely for a screenshot when API verification establishes the result. Report actual completion separately for library uploads and course replacement.

## Current product guidance

- [Managing the Training materials page](https://help.docebo.com/hc/en-us/articles/360020124619-Managing-the-Training-materials-page)
- [Uploading and managing SCORM as training material](https://help.docebo.com/hc/en-us/articles/360020128479-Uploading-and-managing-SCORM-as-training-material)
- [Managing library content in courses](https://help.docebo.com/hc/en-us/articles/10969644989330-Managing-content-from-the-Training-material-page-in-courses)
- [Creating courses in multiple languages](https://help.docebo.com/hc/en-us/articles/28895168609042-Creating-e-learning-courses-in-multiple-languages)
