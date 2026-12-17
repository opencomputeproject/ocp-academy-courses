# M3S9 · Equipment Choice Consumes Several Budgets

This silent film pairs with the existing Module 3, Slide 9 narration. A lift brings two more servers to an eight-position rack. At four installed servers the cooling budget is fully committed. The proposed fifth server stays on the lift with a visible gap to the rack. Green guides identify the remaining openings.

## Read the meters

Each percentage uses its own allocation as the denominator. The network trace is a qualitative illustration of changing traffic. The figures come from the existing lesson and are unsuitable for sizing equipment. The open frame exposes the rails for visibility. The scene omits operational details such as blanking panels and cabling steps.

| Narration cue | Installed | Space | Power | Cooling |
| --- | ---: | ---: | ---: | ---: |
| Opening | 2 | 25% | 30% | 35% |
| First change, 4.059–7.22 s | 3 | 38% | 55% | 65% |
| Second change, 10.02–11.78 s | 4 | 50% | 82% | 100% |
| Fifth server on hold, 18.84 s to end | 4 | 50% | 82% | 100% |

Meters animate the change in allocation during each insertion. Three of eight positions is 37.5%, rounded to 38% as in the approved lesson. The equipment lights come on as the server seats. The amber cue on the final lift marks the pending decision.

## Edit and render

- `sequence.h` defines the rack, rolling scissor lift, trays, motion, camera, lighting and final hold. All dimensions are illustrative.
- `overlay.h` draws the meters, qualitative traffic trace and titles. Edit label wording in `render.py`.
- `timing.json` preserves the original approved timing record, including SHA-256 hashes of the script and WAV. The build checks both when it can locate the source course. The narration is never played or embedded.
- `Engine/` contains the four unmodified renderer files used here from the local Market Impact Cinema source snapshot of the Academy First Snow renderer. The build inserts the overlay call and disables film grain in a temporary copy.

On Apple silicon with Clang, Python 3, Pillow, imageio-ffmpeg and Inter Variable installed, run `python3 render.py /private/tmp/rack-film-preview` in this directory for a contact sheet and final-frame inspection. Set `INTER_FONT` to override the local font path. Run `python3 render.py` without arguments to rebuild the silent film and poster under `../../Media/`. The renderer samples at 2560 × 1440 before downsampling to 1920 × 1080 H.264, 30 fps, 679 frames. The 22.633 s video is about 14 ms longer than the approved 22.619 s narration due to whole-frame rounding. The unchanged closing image absorbs the difference. The poster is taken at 19.64 s.
