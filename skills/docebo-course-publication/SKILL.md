---
name: docebo-course-publication
description: Publish prepared courses, update SCORM in place, or replace library materials and audit learner tracking in Docebo. Update requested LMS descriptions and other course summary fields, verify the required catalog poster, and publish prepared language editions with their language-folder and catalog assignments. Does not translate or rebuild course content.
---

# Docebo Course Publication

Publish prepared course materials and requested LMS summary edits in the default language or additional languages. Reuse the supplied `lms-catalog.json` files or clearly identified equivalent source. Apply explicitly requested copy edits or links and preserve other prepared copy. Do not generate new translations or invoke Docebo AI as part of an upload.

When publishing existing SCORM editions, use the [Training Materials Library workflow](references/training-material-library.md). Summary-field localization and SCORM publishing are separate operations; a metadata-only request does not authorize package uploads or replacing training materials.

For OCP Academy updates, use **Overwrite current version** for a compatible refresh to preserve material identity, version, course associations and learner tracking. First compare the incoming manifest with the live syllabus, including module count and each module title. Use the [SCORM overwrite preflight](references/training-material-library.md#scorm-overwrite-preflight) to choose the publication path. A different count, structure or syllabus title requires a decision before a live overwrite. A request for a “new version” alone does not authorize creating a Docebo version, swapping materials or deleting tracking. Ask the user when the target, migration choice or learner-progress impact is unresolved.

For a **full replacement**, follow the [swap and reporting procedure](references/training-material-library.md#swap-training-material-and-compare-course-statistics) before changing the live course. Linking the new item first protects availability, **not** learner tracking. A learner can remain Completed with the original date and time but show 0% Progress and a new SCORM attempt marked Not started. Explain the risk and obtain confirmation for irreversible tracking loss. Verify the new link before unlinking the old one. Keep enrollments intact and report course and material changes separately.

For full localization publishing, check the tenant's existing language-specific LMS catalogs and ensure the same multilingual course is assigned to each matching catalog for its published foreign languages. Add only missing assignments when publishing/catalog placement is authorized, preserving existing catalog memberships. These LMS catalogs are distinct from local `lms-catalog.json` metadata files. Read [language catalog placement](references/api-workflow.md#language-catalog-placement) for the verified workflow. For a metadata-only task, report missing placement instead of silently expanding the task.

## API first; browser only where needed

Choose the transport separately for each operation, including metadata, poster upload and assignment, content-language settings, library upload, versioning, course assignment, catalog membership, and verification. Use documented APIs through an available authorized client whenever they support the required behavior. Prefer direct requests or a connector over clicking API-browser forms. Inspect current tenant schemas without opening a browser when they are directly accessible.

Use the browser only for an operation that lacks a suitable documented API, cannot be performed through an available authorized API client, or requires interactive sign-in. Explain the concrete fallback briefly. If a SCORM upload requires the browser, keep other supported operations on the API; do not move the entire workflow to the UI. After browser-only authentication, use the authorized API client if available; otherwise the API browser is a fallback for executing supported calls. Do not extract browser tokens or cookies, invent private endpoints, or create persistent API credentials to avoid the UI.

Recheck capability on each tenant: the absence of SCORM support in one observed schema is not a permanent product limitation. An authentication, permission or verification failure is not permission to bypass the failure through another transport; follow the stopping rules below. Verify through API readback where it proves the result. Open a UI for verification only when the needed behavior is not exposed by the API or the user requests visual review; do not open one solely to obtain a screenshot for an otherwise complete API-only task.

## Scope and inputs

Identify the tenant URL, numeric course ID, prepared catalog files and target languages. An admin URL such as `/course/edit/90` and a learner URL such as `/learn/courses/90/...` identify the same course. Verify the live course ID and title before writing. A publishing request plus an identified target authorizes the requested metadata writes; a request to prepare or inspect does not. Do not add redundant approval gates when the user has authorized the updates. Follow the active browser policy for any OAuth app-access consent.

For summary edits, change only the requested fields and languages. A default-language description update leaves the title, short description and all translations intact unless the request also covers them. When a description references a newly published package, verify the package replacement before saving that description. English-only additions such as an author photo/credit stay English-only unless the user asks to propagate them. Preserve course language, status, thumbnail, enrollment settings, SCORM tracking and training materials unless the user separately authorizes changes.

For **Details → Average time**, use the estimated learner time. Below 25 minutes, the exact whole-minute estimate is fine (23 minutes → `00:23`). At 25 minutes or more, round to the nearest five minutes (62 → `01:00`; 63 → `01:05`). Verify the saved field against that value.

In learner-facing **course descriptions**, use whole minutes only, never seconds. Round each module duration and the overall duration up independently from their underlying estimates (8:01 → 9 minutes; exactly 8:00 → 8 minutes). Derive the total before rounding individual modules. Do not apply the five-minute Average time rule to descriptions. Normalize any duration labels in the prepared catalog before import and verify against that copy; leave technical measurements in the course content unchanged.

## Required OCP Academy catalog poster

For a full Academy publication, locate the canonical English 800 × 400 `thumbnail.png` during preflight. Use the same poster for translations. If the prepared poster is missing and course authoring is in scope, produce and inspect it through Academy Wizard's shared template. Otherwise flag the missing input before publishing the new course.

Assign the prepared poster to the Docebo **course thumbnail** field and verify the saved image on the exact course ID before publishing a new course. Record the thumbnail ID in the publication receipt. A full publication is incomplete while this check is pending. For an existing course refresh, verify the current poster and keep it when correct. Handle a missing poster within the authorized publishing scope and leave any already published course's visibility intact. For a standalone summary edit, leave the thumbnail alone.

Use the [course thumbnail API workflow](references/api-workflow.md#course-thumbnail-upload-and-assignment) to choose the upload and assignment steps. If the user requires API-only changes and the available API cannot perform an operation, report the exact blocker and seek an exception before using the browser.

## Spanish and Portuguese variants

Always use **Spanish LATAM** (`es-419` -> Docebo `spanish_latam`) and **Brazilian Portuguese / Portuguese BR** (`pt-BR` -> Docebo `portuguese-br`) in this Academy publishing workflow. Apply the same regional choices to summary translations, content-language folders, and language catalogs. Never substitute general `spanish` or `portuguese`, and do not create both a general and regional summary row for the same prepared translation. If the source catalog has only a general or European locale, request the prepared regional edition rather than silently relabeling its copy.

Inventory existing general Spanish/Portuguese rows before importing regional copy. Explicitly report any such rows alongside the required regional targets; the untargeted-preservation rule must not hide a duplicate. Remove an incorrect general summary row only when the user authorizes that cleanup, after saving its current copy and verifying the correct regional row. Use the documented translation-only removal in [the API reference](references/api-workflow.md#correcting-an-existing-general-language-summary); preserve all other summaries, the default language, content-language settings, training materials, and catalog memberships. Do not delete or re-upload SCORMs as part of this correction.

## API workflow

1. Inspect the tenant's current Course-service schema, typically `/course/v1/swagger?version=v1`, using a direct read where possible. If schema discovery needs the UI, the API-browser service selector exposes the schema URL. Read [the verified API details](references/api-workflow.md) when using a tenant for the first time or adapting the workflow.
2. Use an available authorized API client. Keep access tokens out of source files, plans, screenshots and logs. Use `/api-browser/` only when direct access is unavailable or interactive authentication is necessary. In that fallback, use its OAuth flow and execute calls through the forms without extracting the token.
3. Read and save `GET /course/v1/courses/{id}` and `GET /course/v1/courses/{id}/translations`. For translation edits, resolve each catalog BCP 47 language to the actual Docebo `lang_code` using the live language records or a verified platform-language inventory. For a default-language description update, use the separate [default-summary workflow](references/api-workflow.md#updating-the-default-language-description).
4. Prepare a reviewable, credential-free payload with `scripts/catalog_patch.py plan`. Map catalog `title` to `name`, `short_description` unchanged, and `long_description_html` to `description`. Preserve Unicode and HTML, including the author's blank paragraphs after the overview and overall duration. Academy long descriptions list content modules/lessons only; do not insert Course Home into prepared copy. Titles must fit 255 characters and short descriptions 130. Missing fields are an input problem; do not fill them with a new translation or clear an existing field.
5. Prefer the documented **append-mode** `PATCH /course/v1/courses/{id}/translations` when available. The payload contains only requested locale rows under `course_information_translations`. Use `source: manual` for importing externally prepared copy; this does not invoke platform AI. Re-read the affected translations immediately before writing; if they changed, reconcile against the fresh state rather than overwriting intervening work. Skip already matching values.
6. Save once, then read back both endpoints and run `scripts/catalog_patch.py verify`. Verify all requested fields and the preservation of the default language, other translations and course settings. Docebo may serialize `<br>` as `<br />`; the helper allows equivalent HTML serialization while checking text, element order and attributes. A 200 or `success: true` alone is insufficient.
7. Report the course, languages, verification result and any browser fallback used; link the local payload/report as useful. API readback is sufficient for API-only summary updates. When an admin UI check is needed, reload an agent-owned tab, confirm the translated-language count and inspect one saved language. Do not reload the user's unsaved editing tab. Capture a credential-free screenshot when using that UI and leave the course page ready for review.

Never send this append-only payload to the general course **PUT** endpoint. Its translation array has full-state replacement semantics. Do not fall back to PUT blindly. On a timeout or uncertain write result, read back first; do not repeat the write unless readback proves the requested values were not saved. On an authentication, permission, schema or verification failure, retain the report, stop further writes and explain the concrete issue. Do not keep retrying.

## Local helper

The helper performs no network requests or LMS mutations. Its language map is an explicit JSON object from catalog locale to verified Docebo code. Sources and before/after snapshots remain in the task's working folder; credentials never belong in those files.

```bash
python scripts/catalog_patch.py plan \
  --course-id 90 \
  --course-before course-before.json \
  --translations-before translations-before.json \
  --language-map language-map.json \
  --catalogs locale1.lms-catalog.json locale2.lms-catalog.json \
  --out prepared

python scripts/catalog_patch.py verify \
  --plan prepared/plan.json \
  --translations-after translations-after.json \
  --course-after course-after.json \
  --out verification.json
```

`payload.json` is the request body; `preview.json` summarizes the proposed changes and source hashes; `plan.json` retains the protected before-state and expected values. Only use the generated body with the verified tenant, course ID and append-mode endpoint. If a payload has no changes, do not issue a PATCH.
