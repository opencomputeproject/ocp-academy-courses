# Hardware Management teaching videos

These three silent, single-pass films use the DC Basics and High Bandwidth Flash studio. Camera, depth rasterizer, lighting and finishing code derive from the HBF English release of 19 December 2026, particularly the memory wall and serving pattern sequences. The fan and console geometry originated in DC Basics M1S4. The populated management board, status indicators, controller, processor, memory modules, logical channel markers, rack models and motion sequences are specific to this course. No recordings or finished frames from the other courses appear in the video.

| Slide | Film | Narration | Picture | Final hold starts |
| --- | --- | ---: | ---: | ---: |
| M1S4 | m1_controller | 59.392 s | 1,782 frames | 58.54 s |
| M2S4 | m2_channels | 43.866 s | 1,316 frames | 42.63 s |
| M3S3 | m3_fleet | 41.833 s | 1,255 frames | 40.64 s |

## Tray reference and interpretation

All three films use the same open tray in [tray.h](tray.h). The reference is the 295 mm by 365 mm host processor board in [OCP AI Native Edge-MHS v1.0.0, Figure 14](https://www.opencompute.org/wp-content/uploads/2026/11/AI-Native-Edge-MHS-Base-Specification_V1.0.0.pdf#page=35). With the service edge facing the viewer, the first processor sits on the left of the pair and the compact DC-SCM stands along the left edge. [Figure 35](https://www.opencompute.org/wp-content/uploads/2026/11/AI-Native-Edge-MHS-Base-Specification_V1.0.0.pdf#page=63) shows the connector regions. The [compact module drawings](https://www.opencompute.org/documents/ocp-dc-scm-rev2-2-ver1-0-pdf/#page=44) inform the card shape. A [published example](https://www.opencompute.org/marketplace/it-infrastructure/flex-secure-control-module-scm203a-dc-scm-2-2-type-1-compact/) pairs compact DC-SCM hardware with OpenBMC.

The cutaway omits the lid. Each scene unit represents 50 mm. The floor, spacers, main board, heat sinks and folded rim are separate geometry. The host board sits on supports above the floor. The chassis surrounds it and the tallest heat sink clears the rim. The visible package location, memory population, air cooling and power bays are illustrative. Other servers can integrate the controller directly on the main board. MGX is a separate Academy reference for comparison.

The first film highlights the memory banks, points to the card, then frames the BMC chip as the narration explains firmware. The cyan arc in Module 2 represents traffic over the shared path. The clock and serial symbols distinguish logical channels and do not specify message formats or wiring. The final side-by-side view in Module 3 compares the scope of two questions at different scales. The illuminated server count is illustrative.

## Editing

The recorded audio belongs to the slide. The player uses the narration clock for playback, seeking, replay and speed. Videos hold their completed picture and contain no sound. If narration changes, retime the events in `timelines.json` to the newly paced performance. The cue times follow measured pauses and spoken phrases. These cues and `labels.json` feed the C++ rendering step. The text files here mirror the spoken scripts for each video. The audio folder contains pronunciation-adjusted scripts.

Keep this directory together. Each film uses `film.cpp`, `export.h`, `studio.h`, `finish.h`, `scene.h`, `devices.h`, `tray.h` and its own scene header. Rebuilding requires Clang with C++17 support, Python 3 with Pillow, the Inter variable font and FFmpeg with libx264. If needed, set `INTER_FONT` and `FFMPEG_BIN`.

Run these commands from this course folder with the final paced WAVs available. Inspect the preview frames before encoding. The default output folder for stills is `authoring/film-qa/`. Pass `--out` with a different directory for temporary files.

```sh
python3 ../../skills/academy-wizard/scripts/check_svg_arrows.py course.json --fail-on-flags
python3 animations/render.py m1_controller --frames 0 7.8 13 16 18.9 24 28 35 40 46 54.4 59 --out ../../build/tray-proofs
python3 animations/render.py m1_controller
python3 animations/render.py m2_channels
python3 animations/render.py m3_fleet
```

The renderer emits native 1920 × 1080 frames at 30 fps and encodes H.264 with BT.709 color. It writes each silent MP4 and matching poster to `figures/`. If a paced WAV is present, the renderer checks the duration against the timeline. Recheck the full film and its final hold, then update the visible text inventory and media hash in `course.json` whenever a film changes.
