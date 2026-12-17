# M3S10 · Can the tray slide out for service?

The fixed camera looks at the rear corner of a short rack. The blue cable belongs to the center tray. Four amber cables connect the neighboring devices. In the first layout the amber bundle crosses the handle's path. In the second layout it runs to the side. The camera, tray, rails and blue cable stay the same for both attempts.

The top view shows a section at tray height. Four dots represent the four vertical cables crossing that plane. The green outline shows the room the tray needs to travel. The full service envelope may also include space for people, tools, handling equipment and cable movement. Check the applicable mechanical drawing and service instructions.

The rack and cable geometry are illustrative. The sequence depicts two proposed layouts. The amber route changes on screen to help compare them. For this example the tray cable can stay connected during travel. Other equipment may require disconnection before movement. No dimensions, cable bend limits or live maintenance procedure are implied.

## Deliverables

- `M3S10.mp4` is silent 1920 × 1080 H.264 with a front-loaded MP4 index. The slide player supplies the narration separately. The picture lasts 816 frames at 30 fps, or 27.200 seconds. The source WAV lasts 27.186848 seconds. Rounding to the nearest whole frame adds 13 milliseconds to the stationary finish.
- `M3S10.jpg` is the service envelope poster, taken from frame 612 at 20.4 seconds.
- `M3S13.jpg` is the callback still, taken from frame 324 at 10.8 seconds. Ask which equipment drawing would establish the required service clearance before accepting this layout.
- `Filmstrip.jpg` contains 12 decoded frames. `validation.json` records stream properties, hashes and comparisons of the stationary and moving states. `text_inventory.json` records the English text and example times for locating each item.

## Timing

| Seconds | What to watch |
| --- | --- |
| 0–4.34 | Identify the tray and the space in front of its handle. |
| 4.34–10.24 | Trace the blue cable. At 5.56 seconds the tray begins to extend. |
| 10.24–11.66 | The tray stops at the neighboring bundle. Both views mark the obstruction. |
| 11.66–14.78 | The tray retracts. The bundle moves outside the dashed outline. |
| 14.85–18.58 | The tray reaches its full service position. The cable loop opens out. |
| 18.64–21.83 | The outline highlights the space needed for tray movement. |
| 21.97–27.20 | Check service space, cable routing and airflow. The last 1.43 seconds hold the completed list. |

## Rebuild on the authoring Mac

Run the following commands in this directory. The default configuration uses Apple Clang, Python with Pillow, Inter Variable and the local FFmpeg executable. Set the environment variables `INTER_FONT` and `FF` if those assets move. Rendering never plays audio.

```sh
PY=python3
"$PY" -B render.py --preview
"$PY" -B render.py
"$PY" -B verify.py
```

The preview writes `Preview.jpg`. The full build samples the 3D scene at 2560 × 1440, downsamples to 1920 × 1080 and produces both JPEGs, the filmstrip, text inventory and validation record from the encoded film. The last command repeats these checks and extractions independently.

- `sequence.h` defines the cabinet, telescoping rails, tray, cable routes, materials and lighting. A numerical solve preserves the length of the moving blue cable loop and checks its floor clearance at each sample.
- `motion.h` links the two layouts to the measured cues. `overlay.h` draws the matching sectional view, highlights and teaching labels. Edit the English strings in `labels.py`.
- `timing.json` contains the word alignment from the supplied narration, the cue ranges and the script and WAV hashes. A standalone build uses the saved file. If the authoring narration is present in `../../speech/M3S10`, the renderer checks both hashes. Run `"$PY" -B cues.py` to regenerate timing from that folder. If the script changes, review the word ranges in `cues.py`, the frame count and still selections in `verify.py`, and the timing table above.
- `Engine/` is copied from the M3S9 Academy First Snow renderer in the local 3D review. During each build, a temporary copy disables grain, adds the overlay pass and clips negative coordinates at label-mask edges. The source snapshot remains unchanged.
