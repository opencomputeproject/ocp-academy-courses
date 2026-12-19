# NVMe film sources

[Review frames from the six finished films](proof/films.jpg) and [check the measured timing and hashes](proof/validation.json). Each silent H.264 film runs at 1920 × 1080 and 30 fps. The renderer uses WAV masters for timing. The player uses each slide’s delivered MP3 as its playback clock. JPG posters are frames from the final encodes.

| Scene | How to read the sequence |
| --- | --- |
| m1s2 | Follow a server tray from the rack to a drive cutaway. The illuminated path represents commands on a single PCIe link. The drawing simplifies the connector and host circuitry. |
| m1s4 | Compare two drives as shipped under Microsoft’s example. E1.S uses setting B and E1.L uses setting A. No format operation occurs. |
| m2s3 | Follow a read into a submission queue, through the drive, and back to the host. The green interval runs from fetch through completion queue update. The blue interval tracks the application’s wait. Neither interval indicates a measured threshold or time scale. |
| m2s5 | Read the simulated CBh excerpt newest first. At capture, 004Dh is in progress. The status and time fields provide no valid completion result or duration. The animation leaves the cause open. |
| m3s3 | The download ends at the controller. Commit sends the image to logical slot 3. This example shows immediate activation without reset, assuming unchanged security version. Verify the active slot and revision afterward. |
| m3s5 | The drive signs its measurements. The manufacturer signs the product family’s reference manifest. The verifier compares the two inputs. The bars illustrate two records and imply no compliance decision. Store the device serial number separately. |

The models are schematic teaching illustrations. Mechanical proportions, component placement, event timing and identifiers should not be used as installation drawings, lab data or hardware specifications.

## Rebuild

The authoring machine used Apple Clang 21 with C++17, Python 3.9, Pillow 11.3, Inter Variable and FFmpeg 7.1 with libx264. Set `INTER_FONT` to the Inter variable font file with optical size and weight axes if its location differs from the default in `render.py`. Point `FF` at an FFmpeg executable, put FFmpeg on the path or install the optional Python package `imageio-ffmpeg`. Rendering works offline.

Run the following in this folder. The preview command creates JPGs in `proof/`. The loop writes each finished MP4 and poster to `out/`. Copy those assets into the course’s figures folder during packaging. The renderer leaves the course files untouched.

```sh
python3 -B render.py m2s3 --preview 0.4 5.5 9.1 13.5 17.9
for scene in m1s2 m1s4 m2s3 m2s5 m3s3 m3s5
do
    python3 -B render.py "$scene" || exit 1
done
python3 -B inventory.py
python3 -B verify.py
```

Pass `--audio /path/to/audio/module2` to a Module 2 render to enforce its stored narration hash. Pass `--audio /path/to/audio` to the verifier to check all six original WAV hashes and durations. Without this option, verification uses the measured durations in the timing file. The verifier decodes every frame, checks the stream format, dimensions, frame count, picture variation and poster sizes, and writes contact sheets and a JSON report.

## Edit

- [Timing and narration](source/timing.json) stores three phrase boundaries and the exact WAV duration in each scene’s `beats` array. Boundaries sit in pauses before each next phrase. The scene functions interpolate between them. Beat 0 is the opening, 1–3 start the next three phrases, and 4 is the audio endpoint. Recheck the cuts, poster times, inventory and review samples after any change to the recordings. Each film’s frame count is the nearest integer to 30 times its WAV duration in seconds.
- [English labels](source/labels.json) includes hardware silkscreen text. [Inventory markers](inventory.py) identify representative times for the [text inventory](inventory.json). Check legibility at player size after a translation.
- [Drive assembly](source/model.h), [server and racks](source/hardware.h) and [camera, decals and lighting](source/studio.h) define reusable assets. Edit individual sequences in [Module 1](source/figures.h), [Module 2](source/operations.h) and [Module 3](source/change.h). [Entry point](source/film.cpp) selects the shot and handles dissolves.
- The CPU renderer, post-processing, trajectory, bolt and frame export utilities were adapted from OCP Academy’s Data Center Basics English 3D course, M2S7. The new drive models, host hardware, scene layout, geometry, camera moves and timings are local to this course. No original course installation is required.

Fixed procedural seeds, deterministic timestamps and ordered frame export give repeatable shots. Byte-level differences can occur when changing compiler, font, image library or video encoder versions. The supplied hashes identify the reviewed files.
