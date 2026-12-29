# OCP Operating Structure and Policy

This English orientation course follows the [OCP Operating Structure and Policy](https://docs.google.com/document/d/1QqnYxeuEmiArED-H50pV6lsjC5MgEf2Z/edit) v3.3, effective December 14, 2026. Participants practice selecting agreements, routing proposals, responding to conduct concerns and identifying the person responsible for each decision.

Allow approximately 42 minutes for 74 slides in eight modules. The first seven modules each require two practice attempts. The final module requires eight correct answers out of ten and permits full retries. Configure the LMS to require Course Home, the seven completed teaching modules and a passing result in module eight.

## Rebuild

From the repository root, supply a directory of unpaced WAV masters arranged as module1/slide_01.wav through module8/slide_14.wav.

```sh
EXISTING_AUDIO_DIR=/path/to/audio ./scripts/build-course.sh ocp-orientation/ocp-operating-structure-and-policy
```

For fresh, billable narration use the repository's ElevenLabs setup and omit EXISTING_AUDIO_DIR. Keep credentials, audio and generated packages outside Git. The player applies 1.18× playback to unpaced recordings.

## Maintain and review

Edit course.json and the corresponding audio/moduleN text scripts together. Update Coverage.csv when section references or answers change. The course-owned renderer uses assets/player.template for the decision guides, transcripts and assessment. The repository supplies Course Home, the SCORM wrapper, manifest and packaging.

Check section 5 routing, section 9.1 Academy approval and the final assessment with Foundation reviewers. Verify bookmarks, retries and module completion in Docebo before release.
