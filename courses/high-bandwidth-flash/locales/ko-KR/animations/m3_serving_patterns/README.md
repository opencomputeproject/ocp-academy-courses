# Serving patterns · M3S6

Silent, single-pass animation for the Korean narration. The picture source
uses the DC Basics camera, lighting, rasterization and finishing code shared
with `../m1_memory_wall`. The fan and laptop chassis derive from DC Basics
English 3D M1S4; the accelerator tray, chat displays, service paths, expert
routing and two timing traces are local to this film.

- `timeline.json` records the measured performance, cue times and poster.
- `labels.json` holds the on-screen text, set in Inter and Apple SD Gothic Neo.
- `scene.h` controls the camera and the continuous action. `set.h` and
  `devices.h` supply the equipment.
- `render.py` builds with Clang, renders RGB frames and writes an H.264
  1920×1080 MP4 with no audio plus a lossless PNG poster. Requires Python
  3 with Pillow, the Inter variable font, and FFmpeg with libx264. Set
  `INTER_FONT`, `KOREAN_FONT`, `KOREAN_FONT_INDEX` and `FFMPEG_BIN` if needed.

Run Academy Wizard’s `check_svg_arrows.py course.json --fail-on-flags`
on the source course before rendering. From this directory:

```sh
python3 render.py /path/to/proofs --frames 0 7.5 14 18 31 39 45.1 51 57 67 70 81 85.6
python3 render.py /path/to/masters --wav /path/to/slide_06_serving_patterns.wav --threads 3
```

Green identifies the translation service and blue the coding assistant
when both are visible. In the one-model close-up, the labels identify HBF,
HBM and xPU. The expert sequence is a logical example with two successive
selections. The final traces illustrate timing intervals, not benchmark
results. The complete comparison remains stationary after 85.49 seconds.

The slide uses narration synchronization, muted video, no autoplay and no
loop. Review any re-encode muted at the cue boundaries, check that the
final comparison holds, and refresh the reviewed text inventory only after
checking the actual encoded media.
