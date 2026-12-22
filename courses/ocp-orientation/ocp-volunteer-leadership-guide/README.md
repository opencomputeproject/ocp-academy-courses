# OCP's Volunteer Leadership Guide

English review edition based on the [2026 guidelines](https://docs.google.com/document/d/1NBwqPvqsOpMEb9DG_s0ssnNT7wzEYfJ9tIBxJw4gHdg). One Slides module, 35 slides, 8 questions. Allow about 25 minutes. Learners attempt every question and reach the final slide. No minimum score.

## Rebuild in the Academy repository

Use the repository prerequisites and a clean build directory. The native Slides build uses Leo with Eleven v4 at 1.18× pacing. Set `ELEVENLABS_API_KEY` in the environment for paid synthesis or supply compatible audio masters through `EXISTING_AUDIO_DIR`.

```sh
./scripts/build-course.sh ocp-orientation/ocp-volunteer-leadership-guide
```

Keep generated audio and SCORM packages outside Git. Before publishing, check all four two-question activities, resume behavior and completion in the LMS.

## Language editions

This revision covers English. Existing translations follow the previous edition and need a separate update.

## Catalog poster

Edit `poster.json` for wording and artwork. The shared Academy template fixes typography, gradients, logo and pill positions, and the white emblem dimensions. Rebuild from the repository root:

```sh
node skills/academy-wizard/scripts/render_lms_posters.mjs --repo-root . --course courses/ocp-orientation/ocp-volunteer-leadership-guide
```

See [the poster standard](../../../skills/academy-wizard/references/lms_poster_style.md) for dependency setup, title-fitting rules and full-catalog checks.
