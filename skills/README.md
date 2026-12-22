# Skills

These Codex skills cover course authoring and publication. Building a course does not publish it.

## AcademyWizard

`skills/academy-wizard` is the OCP Academy SCORM course authoring and rendering skill. It supports both `Slides` and `Scrolling` course sources and includes:

- the `SKILL.md` workflow playbook
- course schema and writing/design references
- SCORM rendering, validation, audio, and zip scripts
- the OCP Academy runtime assets and templates

Install it into Codex with:

```bash
./scripts/install-academy-wizard-skill.sh
```

The course build script can also use it directly from this repository without installation.

## Course styles

AcademyWizard's `Slides` style is the narrated slide-by-slide format. Its `Scrolling` style is the lesson-based format with a persistent table of contents, vertical flow, Continue gates, and block interactions. See [Course styles](../docs/course-styles.md) for the complete source and output contract.

## Docebo Course Publication

[Docebo Course Publication](docebo-course-publication/SKILL.md) publishes prepared SCORM packages and requested catalog changes through an authorized Docebo account. It does not translate or rebuild courses. To install it separately, place the `docebo-course-publication` folder under `~/.codex/skills/`.

For existing materials, start with the [overwrite preflight](docebo-course-publication/references/training-material-library.md#scorm-overwrite-preflight). A full replacement does not transfer SCORM attempts. Follow the [swap and reporting procedure](docebo-course-publication/references/training-material-library.md#swap-training-material-and-compare-course-statistics) before changing the live assignment.
