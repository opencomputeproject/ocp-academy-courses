# OCP Academy course format

AcademyWizard supports narrated Slides and SCORM 1.2 only. Declare these fields in a new `course.json`:

```json
{
  "style": "Slides",
  "scorm": {"version": "1.2", "organization": "multi-sco"},
  "modules": [{"id": 1, "title": "Introduction", "slides": []}]
}
```

Older sources may omit the style, version or organization and receive these defaults. An incompatible value stops the build before staging or narration. Do not change a version label to convert a package.

## Slides

- Author modules and their slides in order. Learners move backward and forward one slide at a time.
- Keep narration scripts, figures, teaching animations and imported recordings with the editable course source. Preserve WebVTT tracks for offline captions.
- Keep generated HTML, runtime scripts, manifests and ZIPs out of source control.

## Tracking

- **Multi-SCO** normally tracks Course Home first, then one SCO per module. Five content modules produce six syllabus entries. Omitting Home requires an explicit Home-specific approval.
- **Single-SCO** uses one tracked `launch.html` session to host the same pages. Set `scorm.organization` to `single-sco` only when approved.

Preserve the source organization and Home setting when rebuilding or translating. See [SCORM 1.2 packaging](../skills/academy-wizard/references/scorm_packaging.md) for tracking, validation and compatibility requirements.

## Building

```bash
./scripts/build-course.sh <course-folder-or-nested-path>
```

The helper validates the package and creates a manifest-only LMS ZIP under `build/`. Supply existing narration with `EXISTING_AUDIO_DIR` to reuse approved audio. For a render-only preview without audio validation or a ZIP, set `SKIP_AUDIO=1` and leave `EXISTING_AUDIO_DIR` unset.
