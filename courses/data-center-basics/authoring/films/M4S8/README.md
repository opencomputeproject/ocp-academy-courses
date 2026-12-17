# M4S8 and M4S19 · Checking an upper inlet

This example follows the same rack and air inlet used in M2S11. The three-rack view identifies the middle rack as B. A side cutaway shows why comparing readings, checking a second sensor and tracing the airflow answer different questions.

## Reading the film

| Time in seconds | What to notice |
| --- | --- |
| 0–7.39 | The camera moves from a three-quarter view to the front of the row as the narration introduces data center infrastructure management. |
| 7.39–17.83 | Three upper inlets are marked. A reads 21 °C and C reads 23 °C throughout. B rises from 22 °C to 29 °C. Each line shows the trend at a single location over the same ten minutes. |
| 17.83–23.66 | Consider a faulty sensor, a heavier workload and warm air returning to the inlet. |
| 23.66–27.46 | An independent sensor next to B’s upper inlet also reads 29 °C. The example workload remains at 60 reporting jobs per minute. |
| 27.46–30.98 | The cutaway reveals warm exhaust travelling back over rack B. In this example, a separate airflow check identifies the path. |
| 30.98–35.53 | This example’s service agreement assigns airflow changes to the facilities team. The team follows the site’s approval process. |
| 35.53–38.03 | The final image holds on the open gap, measured inlet temperature and two checks to make after a change. |

The example uses invented site readings, job times and limits for instruction. The workload consists of identical reporting jobs. A constant job count alone would be insufficient to establish similar demand if the work per job had changed. The arrow paths indicate direction. Their brightness, number and speed have no quantitative meaning. The 3D scene illustrates the airflow check and does not calculate temperatures.

## M4S19 callback

The illustration returns to rack B after the authorized team closes the gap. The camera shows the same upper inlet and keeps the open path to the overhead return. Two matched ten-minute periods each contain 600 reporting jobs.

| Check | Before | After | Example site limit |
| --- | --- | --- | --- |
| Upper inlet temperature at the end of the period | 29 °C | 22 °C | ≤ 25 °C |
| Slowest reporting job during the period | 1.7 s | 1.8 s | ≤ 2 s |

The slowest job took slightly longer after the change and still met the agreed deadline. The example shows why each result needs its own check. If a job misses the deadline, the site’s rollback procedure applies. Investigate and record the result. Other sites use their own limits, contracts and procedures.

## Rebuild on macOS

Run these commands from this folder with Apple Clang, Python 3, Pillow, imageio-ffmpeg and the local Inter Variable font. Set INTER_FONT to the absolute font path if necessary. Each command creates an isolated temporary build here.

| Command | Output |
| --- | --- |
| `python3 render.py preview` | A contact sheet of selected scene times and a fresh M4S19.jpg. |
| `python3 render.py still` | Only M4S19.jpg, rendered at 3072 × 1728 and downsampled to 1920 × 1080. |
| `python3 render.py full` | M4S8.mp4, M4S8.jpg, M4S19.jpg, filmstrip.jpg and verification.json. |
| `python3 render.py review` | Recheck an existing film and regenerate the decoded filmstrip and verification report. |

The motion master uses 2304 × 1296 rendering, a Lanczos downsample and 1920 × 1080 H.264 delivery at 30 fps. Its 1,141 frames run for 38.0333 seconds. The separate English WAV runs for 38.0343 seconds. The poster uses the closing hold. The callback uses a still-only scene, never included in the M4S8 video.

## Editing notes

The copied Engine directory is the Academy First Snow software renderer from the M2S11 source. The build inserts the overlay, disables grain and the original timed dim, and clamps fractional text-mask origins in a temporary copy. The rack construction, probe positions, camera, cutaway, airflow paths and hold are in sequence.h. The chart values, label layout and transitions are in overlay.h. Edit text in labels.json. Number labels for the changing sensor values are generated in render.py.

The supplied timing.json preserves the English narration word alignment and source hashes. The renderer checks the matching WAV and script when the production speech folder exists. Use a new measured alignment and adjust the STARTS word indices and LOOKS review times after a narration edit or translation. Check the fit of labels, the readings, the final hold and the callback against the translated narration.
