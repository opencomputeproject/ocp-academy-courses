# M2S11 · Containment Reduces Air Mixing

The camera follows air through one illustrated front-to-rear rack arrangement. The cutaway shows a shared upper return plenum and low-level supply. A close view of the finned coil separates the room air from the fluid carrying heat away. The right panel identifies two alternatives, refrigerant for a direct-expansion CRAC and chilled water for a CRAH. The outdoor shot illustrates rejection of that heat through a connected system. It omits the intervening compressors, plant and distribution equipment.

## Watch the upper inlet

| Time in seconds | Visual cue |
| --- | --- |
| 0–11.54 | Blue air leaves the room unit, passes through the servers and warms. Orange air rises and returns through the overhead plenum. |
| 11.54–18.78 | Air passes down across the coil. A separate trace along the tubing shows the direction of heat transfer. |
| 18.78–25 | A separate outdoor unit rejects heat. The wide room view returns to show cooled air circulating again. |
| 25–30.26 | The camera locks. Some exhaust travels over the rack and reaches the circled inlet at the front. |
| 30.26–35.36 | A partition closes the gap above the rack. The enclosure directs exhaust toward the overhead return. |
| 35.36–42.63 | The closing diagram holds while the narration identifies what to check. Cooling capacity stays the same. |

Flow arrows show representative direction. Their count, speed, brightness and color carry no measured values. The ring marks where to check inlet conditions. The room arrangement is illustrative, and the animation makes no prediction of airflow, temperature or energy savings. The comparison uses the same equipment throughout.

## Edit and render

- `sequence.h` defines the geometry, camera, flow paths, moving enclosure and final hold.
- `overlay.h` controls the annotation timing. Edit text and typography in `render.py`.
- `timing.json` copies the current `authoring/qa/m2-room-cooling/timeline-m2-s11.json` record, including script and WAV hashes. If the course is present the renderer checks both files before proceeding.
- `Engine/` contains the unmodified shared renderer code used here from the local Market Impact Cinema snapshot of the Academy First Snow renderer. The build inserts the overlay and removes grain in a temporary copy.

On Apple silicon with Clang, Python 3, Pillow, imageio-ffmpeg and Inter Variable available, run `python3 render.py /private/tmp/aisle-preview` from this folder to inspect a contact sheet and full-size final frame. Set `INTER_FONT` to override the font path. Run `python3 render.py` to rebuild the silent film and poster under `../../Media/`. The video renders at 2304 × 1296 and downsamples to 1920 × 1080 H.264 at 30 fps. Its 1,279 frames run 42.6333 seconds, within half a millisecond of the approved narration. The poster uses the held image at 38.9 seconds. Audio stays separate.
