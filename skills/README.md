# Skills

This directory contains the Codex skill used to build and maintain the course source in this repository.

## AcademyWizard

`skills/academy-wizard` is the OCP Academy SCORM course authoring and rendering skill. It supports only `Slides` and SCORM 1.2 and includes:

- the `SKILL.md` workflow playbook
- course schema and writing/design references
- SCORM rendering, validation, audio, and zip scripts
- the OCP Academy runtime assets and templates

Install it into Codex with:

```bash
./scripts/install-academy-wizard-skill.sh
```

The course build script can also use it directly from this repository without installation.

See [Course format](../docs/course-styles.md) for the source structure and the single-SCO and multi-SCO options.
