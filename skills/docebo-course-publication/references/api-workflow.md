# Verified Docebo course-summary API

Verified against OCP Academy's tenant schema and live course 90 on 2026-11-09, and course 67 on 2026-11-10. Recheck the tenant schema for future workflows; avoid assuming every tenant exposes the same endpoints.

## Transport selection

Use a documented API through an available authorized client before considering the browser. Read the public tenant schema directly when possible. Apply the same preference to content-language settings, library inventory and course assignments, independently of how packages are uploaded. Check that an endpoint supports the actual material type, destination folder and language placement before using it.

Use the API-browser workflow below only when no authorized direct client is available or interactive authentication is needed. Browser-only authentication does not make UI editing the default for the remaining work. Keep credentials in memory or the client's existing secure credential mechanism; never copy tokens or cookies out of browser storage or page fields. If no direct client is available after authentication, execute supported calls through the API-browser forms.

Verify saved data with the documented GET endpoints and the local verification helper. A successful API-only update does not require opening the editor for a visual check. Use the editor only for verification the API cannot provide or an explicitly requested visual review.

## Endpoints and semantics

- `GET /course/v1/courses/{id}` returns the course's `data.id`, `language`, `multi_languages`, default summary fields and other settings.
- `GET /course/v1/courses/{id}/translations` returns `data` as an array of `{lang_code, name, short_description, description, source}`.
- `PATCH /course/v1/courses/{id}/translations`, documented as **Update Course Translations in append mode**, adds or updates supplied locales while retaining the others. Its body is:

```json
{
  "course_information_translations": [
    {
      "lang_code": "japanese",
      "name": "Prepared translated title",
      "short_description": "Prepared translated short description",
      "description": "<p>Prepared translated HTML description</p>",
      "source": "manual"
    }
  ]
}
```

The locale row requires `lang_code`. When uploading all three fields, require all three prepared values; never use partial/missing input to erase data. The API limits `name` to 255 characters and `short_description` to 130. `source` accepts `as_default`, `manual`, or `ai`; external catalog imports use `manual`, retaining the existing default row's source untouched.

The general `PUT /course/v1/courses/{id}` also accepts `course_information_translations`, but uses a complete final translation set. An incomplete set can remove other translations. The append-only helper is not a PUT payload generator.

### Updating the default-language description

Read the live default summary and retain the original HTML. Use a documented update only if its field and omission semantics support preserving unrelated course settings and translations. Never send `course_information_translations` for a default-description-only update. If no suitable documented update is available, edit the default-language description in **Properties → Summary and languages**, keeping the selected default language and all other fields intact. Verify the saved description, including the actual destination of any links. Preserve existing custom HTML that is outside the requested copy change.

### Observed language mapping

These codes were verified in the course's live `multi_languages` records. Use them as examples, then confirm on the target tenant. Summary-only languages need not already be enabled for training materials; obtain the platform's actual language inventory when necessary.

| Academy catalog locale | Docebo internal code | Observed browser code |
|---|---|---|
| en / en-US | english | en |
| ja-JP | japanese | ja |
| ko-KR | korean | ko |
| pt-BR | portuguese-br | pt-br |
| zh-CN | simplified_chinese | zh |
| es-419 | spanish_latam | es-419 |
| zh-TW | traditional_chinese | zh-Hant |
| vi-VN | vietnamese | vi |

Do not blindly derive `lang_code` from the browser code: `zh` and `zh-Hant`, and the Portuguese/Spanish regional variants, differ from their internal API keys.

For this Academy workflow, the Spanish and Portuguese rows above are required regional targets, not interchangeable examples: use `spanish_latam`, never `spanish`, and `portuguese-br`, never `portuguese`. Match the **Spanish LATAM** and **Portuguese BR** UI labels and catalogs. Do not turn a generic or European source locale into regional copy merely by changing its language code.

### Correcting an existing general-language summary

When the user authorizes removing a duplicate or incorrect general summary, save fresh course and translation snapshots and confirm that the regional row contains the approved title and both descriptions. On the verified OCP Academy schema, `DELETE /course/v1/courses/{id}/translations` accepts `{"lang_codes":["spanish"]}` to remove only the general Spanish summary. The analogous Portuguese cleanup targets only `portuguese`, never `portuguese-br`. Recheck the current schema before use. Do not include the default language or unrelated codes, and do not use the full-state course PUT as a deletion shortcut.

Re-read immediately before removal and reconcile intervening edits. After one removal request, read both endpoints and verify that the targeted general row is absent, the regional row and every other summary are unchanged, and all protected course settings remain intact. This is summary-only cleanup: do not disable multilingual content, change the default language, remove language folders, unlink materials, or alter catalogs. If the general language is the default or the regional copy is missing or unverified, stop and resolve that conflict first. Keep the removed row's saved copy so it can be restored through the ordinary append-mode translation API if needed.

## API browser fallback

Open `<tenant>/api-browser/`, select **course** in SERVICES, then find Courses' translation GET/PATCH forms. The service selector's option values are schema URLs, not service names; select by the visible label if using native select helpers.

Use the form's **Oauth** button. The displayed uppercase label is CSS; the DOM button text was `Oauth`. In the scope dialog choose Authorize, then handle the account-access consent according to the active browser policy. A signed-in session shows SIGNOUT. Do not print or screenshot the populated TOKEN field.

Fill the course ID and, for PATCH, the JSON body. **Try** executes a real call. Save the visible response body and status rather than the whole page, which may expose a token. Form-response dialogs must be closed before interacting with another endpoint. DOM selectors and container IDs are implementation details: inspect the current rendered page instead of treating captured IDs as a permanent API contract.

If an editor check is needed after readback, use **Properties → Summary and languages**. Its count includes the default language, so seven new locales plus English shows eight. Select a language from the **Course summary** dropdown to inspect the saved fields. Changing this viewing selection is separate from changing the course's default language. Do not toggle **Enable content management in multiple languages** as part of a summary edit; disabling it can remove localized training materials.

### Response normalization

OCP Academy returned `<br />` for catalog `<br>` elements, with the words, paragraph order, bold headings and line breaks unchanged. Verify HTML element/text equivalence, not raw HTML bytes alone. Untargeted existing translations, particularly a custom English photo/credit block, must still match their saved before-state exactly.

### Enabling training-material languages

For an authorized content-language change, the general course PUT accepts `language_code` and `multilanguage_codes`. OCP Academy required `language_code` in the live request on 2026-11-10 even though the published schema did not mark it required. Read the current default and additional languages first, then submit the unchanged default code plus the union of existing and requested additional codes. Do not send summary fields or `course_information_translations` in this settings-only request; do not send an empty additional-language array, which disables multilingual content. Read back the default, all additional languages, summary translations and protected course settings before linking materials.

If OAuth has completed but clicks do not reach the underlying API form, check for a remaining authorization dialog/backdrop. Use normal dismissal or refresh an agent-owned API tab and reconnect through the unchanged approved scope; do not modify the page's DOM or copy credentials. A cleared tab and a single normal click through the OAuth controls avoided duplicate leftover backdrops in the verified workflow.

## Course thumbnail upload and assignment

1. Locate the canonical course or series `thumbnail.png` and verify that it measures 800 × 400. Read `GET /course/v1/courses/{id}` and confirm the target title and the current `thumbnail` value.
2. On new course creation, send the poster as `image` in `POST /learn/v1/courses` or supply `image_id` for an existing asset. The OCP Academy tenant accepted `data:image/jpeg;base64,<encoded JPEG>` in `image` on 2026-12-08. It rejected bare PNG base64 with HTTP 400, `Invalid parameter 'image'`. Keep the canonical `thumbnail.png` as source and encode a JPEG copy for this request. For an existing course, assign a known asset using `PUT /course/v1/courses/{id}` and `{"thumbnail_id": <id>}`. The course thumbnail is independent of the header cover and of training-material thumbnails.
3. For an existing course and a brand-new image, recheck the tenant for a direct public upload route. When none is available, an API-only workflow was verified on OCP Academy course 104. Create one uniquely named unpublished staging course with the poster in `image`, read its confirmed asset ID and image, and assign that ID to the target course. Keep the staging course outside catalogs and confirm it has no enrollments or materials. Once the target shows the right thumbnail, clear the staging course's thumbnail and remove only the staging course created for this operation via `DELETE /course/v1/courses/batch` with `{"items":[{"id":<staging_course_id>}]}`. Verify the staging course is gone and the target still uses the poster. When staging is unavailable and browser use is authorized, use **Properties → Thumbnail**, upload the prepared image, apply the crop, and save.
4. Verify `thumbnail.id`, the image URL, and 800 × 400 dimensions through the target course readback. Compare the returned picture or its verified asset ID with the prepared poster. Include the asset ID and verification result in the publication receipt. Preserve the target course ID, visibility, and SCORM material.

[Docebo thumbnail management guide](https://help.docebo.com/hc/en-us/articles/360020080680-Managing-thumbnails-and-header-images)

## Language catalog placement

In the OCP Academy publishing workflow, a localized multilingual course also belongs in each existing language-specific LMS catalog that matches its foreign-language editions. This is separate from summary translations, training-material language folders and local `lms-catalog.json` sidecars. Assign the same course ID to those catalogs; do not create separate language courses or new catalogs as a shortcut.

1. Inspect the current tenant's Catalog-management schema (the API-browser service selector exposes its URL). Inventory existing catalogs with `GET /catalogmanagement/v1/catalogs`, including all pages, and the course's current memberships with `GET /course/v1/courses/{id}/catalogs`. Match the catalog title, code and description to the actual course locales, distinguishing Simplified/Traditional Chinese and regional Spanish/Portuguese. Use live IDs rather than hard-coded IDs. If a matching catalog is absent or ambiguous, report it and ask before creating a catalog or choosing an unrelated one.
2. Preserve all existing catalog memberships, catalog settings, users, groups, visibility and enrollment rules. When full publishing or catalog placement is authorized, add only missing course memberships using documented `POST /catalogmanagement/v1/catalogs/{id}/courses` with `{"items":[<course_id>]}`. This is an additive assignment, not a replacement catalog update. Skip already assigned courses. Do not treat a metadata-only request as permission for unrelated catalog changes.
3. Read back each affected catalog with `GET /catalogmanagement/v1/catalogs/{id}/courses` or re-read the course's complete catalog memberships. Verify the exact numeric course ID in every requested catalog, and that previous memberships remain. A success response alone is insufficient. Save a credential-free locale-to-catalog mapping, added/already-present results and verification evidence. Keep catalog placement and actual localized training-material availability separate in the completion report.

On OCP Academy, the seven existing catalogs were explicitly labeled Japanese, Korean, Chinese (Simplified), Portuguese (BR), Spanish (LATAM), Vietnamese and Chinese (Traditional). Their bilingual names and descriptions establish the intended locale; re-inventory them for future work rather than assuming names or IDs remain fixed.

## Sources

- [Docebo API browser and OAuth workflow](https://developer.docebo.com/docs/get-started-with-the-docebo-api-browser)
- [Current course properties and summary languages](https://help.docebo.com/hc/en-us/articles/360020128759-Managing-properties-for-courses)
- [API general information and tenant-specific schemas](https://developer.docebo.com/docs/api-general-information)
- [Product updates: full-state course PUT translation behavior](https://help.docebo.com/hc/en-us/articles/19807231971474-Product-updates)
- The tenant's current `/course/v1/swagger?version=v1` is authoritative for available PATCH schemas; the course 90 test confirmed append preservation and all 21 imported field values.
