# Where does your laptop get the file?

[Silent film](../../../figures/module1/service-journey.mp4) · [Overview poster](../../../figures/module1/service-journey-poster.png)

The laptop is at home. The blue request travels over the internet to the data center. Inside, a switch directs the request to a server, which reads the file from storage. The response travels back in green. The closing view shows both locations at once and groups the equipment with the power and cooling that support it. The internet path and the equipment are simplified for teaching. Individual routers and intermediate systems are omitted.

The final question leads into Matty’s everyday examples on slide 5. Leave the last frame visible until the learner advances.

| Seconds | What happens |
| --- | --- |
| 0–3.7 | At home, the learner clicks a link to a shared document. |
| 3.7–7.2 | The request crosses the internet. |
| 7.2–12.3 | The camera tracks the switch, server and storage inside the facility. |
| 12.3–16.1 | The response crosses back and the file appears on the laptop. |
| 16.1–21.4 | The camera pulls back to show the two locations and the internet link. |
| 21.4–25.4 | The site’s power and cooling paths light up. |
| 25.4–30.85 | Hold the overview for the closing question. |

The revised Leo WAV lasts 30.8502 seconds. The 1920 × 1080 silent H.264 picture has 926 frames at 30 fps. The narration is the playback clock. The poster comes from the overview near the end of the film.

## Editable sources

Run python3 render.py from this directory with Pillow, imageio-ffmpeg, Apple Clang and Inter Variable available. Use --sheet review.jpg for sample frames. The program writes to ../../Media. Replace the deployed film and PNG poster under figures/module1 only after checking playback.

- timeline.json contains the spoken beats and the mapping from the new voice times to the scene poses. The first column of each anchor is the delivered WAV time.
- labels.json contains the displayed text. scene.h controls the camera and packet path. devices.h draws the equipment, support.h models the site utilities, and finish.h draws the boundary under the labels.
- The new scene uses the local OCP Market Impact 3D renderer, studio lighting and fan model.
