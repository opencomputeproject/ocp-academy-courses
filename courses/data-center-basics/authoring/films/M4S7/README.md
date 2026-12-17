# M4S7 · Virtual services and their physical host

This film follows an application in VM A through its hypervisor to the physical resources it uses. Its opening camera, comparison view and overhead detail all use the same generic server model. The two arrangements appear side by side above separate example hosts. One shows guest operating systems and a hypervisor. The other highlights the shared kernel of the containers’ host operating environment. These are simplified examples. Containers can also run inside a virtual machine.

Numbers 1–4 are identifiers, paired to each part of the board. The processor is under a heatsink. Memory banks, local storage caddies and a network adapter light up as the narration names them. Increased demand depends on the workload. The illustration assumes activity that increases power draw and heat output. The colors indicate instructional focus and do not encode measurements.

## Rebuild on macOS

The included CPU renderer is adapted from the Academy Cinema source in Market Impact. The custom camera, transient light and server geometry are in `sequence.h`. The diagrams, physical identifiers and script timing are in `render.py`. Use Python 3 with Pillow and imageio-ffmpeg, Apple Clang with C++17 support and the local Inter variable font. Set `FILM_FONT` to select a different font by absolute path.

Run from this folder. The final command writes `../../Media/M4S7.mp4` and `../../Media/M4S7.jpg`. Save any later narrated edit separately before rebuilding the English picture master.

```sh
BUILD="$(mktemp -d)"
python3 host.py "$BUILD" full
python3 render.py "$BUILD"
python3 render.py "$BUILD" full
```

The first render.py call makes a preview contact sheet named `sheet.jpg` in the temporary build folder. The second writes a silent 1,920 × 1,080 H.264 movie and final still. After a geometry or camera change, check the four physical identifiers against the new overhead view.

## Timing and localization

The English clock in `timing.en.json` comes from the existing `authoring/qa/approved-content-build/timeline-m4-s7.json`. The 31.858549-second narration maps to 956 frames at 30 fps. The final comparison holds from 26.42 seconds.

To localize, add `strings.<code>.json` with new wording and `timing.<code>.json` with the corresponding measured phrase starts, duration and hold time. Set `FILM_LANGUAGE` to the matching code. The compositor maps the board animation and labels to the new narration and writes files with a language suffix. Check the fit of translated labels and the readability of the two examples on smaller screens. Only the English version has been rendered and reviewed.
