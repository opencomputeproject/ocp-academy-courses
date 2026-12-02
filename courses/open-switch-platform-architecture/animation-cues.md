# Animation cue sheet

These cue times are measured from the paced narration with silent local speech recognition. Time zero is the start of each audio file. Hold the final composition through the end of the audio and after playback. The editable course source also records the cues and the audio file fingerprints.

## Module 1, slide 6 · What happens at first power-up?

[Script](audio/module1/slide_06_first_power_up.txt) · [Narration MP3](audio/module1/slide_06_first_power_up.mp3) · 62.51 seconds

| Start | Spoken cue | Visual action |
| ---: | --- | --- |
| 0.00 s | When power arrives | BMC powers on. Host is off or held in reset. |
| 12.72 s | The usual trigger comes from BMC software | Show the usual BMC software trigger. |
| 17.74 s | If the controller fails to bring up the Host | Reveal the alternate hardware watchdog route. |
| 24.12 s | The default timeout is five minutes | Show the five-minute default and mark time as compressed. |
| 28.08 s | When Host power-good is asserted | BMC software disables the watchdog at Host power-good. |
| 33.22 s | If the watchdog expires while the Host is already powered on | Show the unchanged Host state if the watchdog expires after power-on. |
| 38.82 s | On first Host activation | Converge on first Host activation. Hardware releases the ASIC. |
| 43.40 s | The optics stay in reset | Keep optics in reset pending Host optics management. |
| 50.80 s | Both bring-up paths | Hold both paths and the separate ASIC and optics states. |
| 62.51 s | Narration ends | Keep the final frame visible. |

## Module 2, slide 4 · Build the inventory from the root

[Script](audio/module2/slide_04_inventory_from_the_root.txt) · [Narration MP3](audio/module2/slide_04_inventory_from_the_root.mp3) · 75.19 seconds

| Start | Spoken cue | Visual action |
| ---: | --- | --- |
| 0.00 s | The product name selects the configuration | Match the product name to the platform configuration. |
| 14.46 s | Start at the Root APE | Read the Root APE IDPROM and initialize that revision. |
| 21.62 s | A parent exposes access to the devices below it | Reveal the downstream branch when the parent is ready. |
| 28.24 s | In our example, the power supply is present | Confirm the managed PSU is present, then read its type and revision. |
| 39.04 s | An entity without managed hardware | Mark identification memory optional for an APE without software-managed hardware. |
| 44.68 s | Discovery publishes a stable device link | Publish the stable device link for the platform service. |
| 47.38 s | At the Summit, Ying Xie asked | Keep the stable-link mapping visible through the Summit example. |
| 63.22 s | The completed tree | Hold the completed, illustrative tree and stable endpoint. |
| 75.19 s | Narration ends | Keep the final frame visible. |

## Module 3, slide 4 · When a fallback image isn’t enough

[Script](audio/module3/slide_04_firmware_fallback_and_recovery.txt) · [Narration MP3](audio/module3/slide_04_firmware_fallback_and_recovery.mp3) · 67.25 seconds

| Start | Spoken cue | Visual action |
| ---: | --- | --- |
| 0.00 s | The Host performs the routine update | Highlight the primary Host update path. |
| 10.98 s | Critical firmware needs a validated fallback image | Show a validated fallback image and equivalent redundancy as an option. |
| 22.94 s | Now suppose the fallback can't restore Host boot | Mark the simulated boot failure and loss of the Host update path. |
| 30.10 s | The base specification requires multiple update paths | Highlight the requirement for multiple paths for critical firmware. |
| 36.90 s | The BMC has direct hardware access | Reveal direct BMC access to the Host boot flash. |
| 44.26 s | For diagnosis, look for the last captured | Show captured POST and any relevant timestamps from the System Event Log. |
| 54.56 s | Record the two safeguards separately | Hold the fallback image and the independent access path side by side. |
| 67.25 s | Narration ends | Keep the final frame visible. |
