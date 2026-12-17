# M4S11 · Less energy, higher PUE

The opening tracks six green groups of work across three racks. Two groups move and the third rack goes idle. The markers represent work. Their size and count do not measure energy. This is an illustrative consolidation with fixed service targets, equal periods and a common measurement boundary. It does not predict how much energy a particular equipment change will save.

The comparison uses a common left edge and 0.9 pixels per energy unit. At full width the IT segments are 900 and 720 pixels. Both overhead segments are 180 pixels. Total energy falls from 1,200 to 1,000 units. PUE rises from 1,200 ÷ 1,000 = 1.20 to 1,000 ÷ 800 = 1.25. The rightmost column is a dimensionless ratio.

## Rebuild on macOS

Use Python 3 with Pillow and imageio-ffmpeg, Apple Clang with C++17 support and the local Inter variable font. Set `FILM_FONT` to the absolute path of another suitable font if needed. The included CPU renderer is adapted from the Academy Cinema source in Market Impact. `sequence.h` contains this film’s rack geometry, camera, lights and work markers.

From this folder, run these commands to generate the silent picture master and a still of its final state. If a narrated edit already exists in Media, preserve it separately before regenerating the English master.

```sh
BUILD="$(mktemp -d)"
python3 racks.py "$BUILD" full
python3 render.py "$BUILD"
python3 render.py "$BUILD" full
```

The first `render.py` call makes a preview contact sheet named `sheet.jpg` in the temporary build folder. The final command writes `../../Media/M4S11.mp4` and `../../Media/M4S11.jpg`.

## Timing and localization

The English clock in `timing.en.json` comes from the original `authoring/qa/approved-content-build/timeline-m4-s11.json`. The 39.523537-second narration maps to 1,186 frames at 30 fps with the hold in place by 34.66 seconds. No sound is included in this rendering step.

All learner-facing labels and numeric formatting are in `strings.en.json`. For another language, make matching `strings.<code>.json` and `timing.<code>.json` files and set `FILM_LANGUAGE` to that code. Use the new narration's measured phrase starts. The compositor retimes the opening to the first chart beat and exports a language-suffixed movie. Review opening labels, equation order, translated widths and the final hold before release. The English version alone has been rendered and checked.
