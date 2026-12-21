# Storage film sources

The normal Academy build uses the reviewed films. Use these sources to change a shot or retime it for a new voice track. Six silent MP4s follow the slide player’s audio clock. The three optional films carry their own audio and use captions supplied by the drive questions page.

| Film | Location | Editable scene |
|---|---|---|
| map | Module 1, slide 2 | Workstreams and four questions in `charts/map.py` and `charts/pictograms.py` |
| bays | Module 1, slide 5 | Server, internal fans and acoustic test device in `bays/` |
| bands | Module 1, slide 7 | Sound measurements from the drive bay activity in `charts/bands.py` |
| server | Module 2, slide 3 | Host and single-port drive in `ssd/figures.h` |
| latency | Module 2, slide 5 | Two clocks in `ssd/operations.h` |
| replay | Module 2, slide 7 | Simulated command history in `ssd/operations.h` |
| profiles | Optional | Two drives configured for one order in `profiles/` |
| activation | Optional | Firmware slots in `ssd/change.h` |
| integrity | Optional | Signed measurements in `ssd/change.h` |

## Rebuild selected films

Run from this directory with Python 3.9 or later, Pillow 11, NumPy, Clang with C++17 and FFmpeg with libx264 and AAC. Set `INTER_FONT` to the variable Inter font file with optical-size and weight axes. Set `COURSE_RUNTIME` to a staged course with the reviewed WAVs in `audio/module1/` and `audio/module2/` and the activity in `resources/bay-lab.html`.

```sh
python3 charts/map.py --render
python3 charts/bands.py
python3 render.py bays --preview 1 12.59 25 33
for film in bays server latency replay
do
  python3 render.py "$film" --audio "$COURSE_RUNTIME/audio" || exit 1
done
```

The renderer writes MP4s and poster frames to `out/` and previews to `proof/`. The course uses 1920 × 1080 video at 30 frames per second. The C++ scenes use a 2400 × 1350 intermediate frame. For visual edits without the original audio, omit the 3D renderer’s optional `--audio` argument to use the published timings. The charts require the staged recordings.

For the optional films, set `COMPANION_AUDIO` to a directory containing paced `profiles.wav`, `activation.wav` and `integrity.wav` recordings of the scripts in [narration](narration/). Voice recordings are separate from the repository. The following commands check their hashes before joining audio and video.

```sh
mkdir -p out/voiced
for film in profiles activation integrity
do
  python3 render.py "$film" --audio "$COMPANION_AUDIO" || exit 1
  ffmpeg -v error -i "out/$film.mp4" -i "$COMPANION_AUDIO/$film.wav" \
    -map 0:v -map 1:a -c:v copy -c:a aac -b:a 128k -ar 44100 \
    -movflags +faststart -shortest "out/voiced/$film.mp4" || exit 1
done
```

## Review before replacing a film

[Timing data](timing.json) gives each 3D scene’s phrase boundaries, final WAV duration, cuts and poster time in seconds. The charts keep cue times in their Python files. If a recording changes, measure the new phrase boundaries and revise the cues and WAV hash together. Recheck the optional captions, transcript and poster. Verify that the last word and image finish within one frame of each other, and watch the transition to the next slide. Different font, compiler and encoder versions can change the output bytes.

Replace only the selected movie and poster in the course's figure or optional video assets. For slide films, update the duration, on-screen text inventory and SHA-256 in `course.json`. Run the course checks and rebuild the package. Keep temporary renders, WAVs and proofs out of source control.

The shared CPU renderer, lighting and frame export build on OCP Academy’s Data Center Basics course. The source is covered by the repository’s MIT license, copyright 2026 Open Compute Project. Inter is a separate build dependency. No font binaries are included here.
