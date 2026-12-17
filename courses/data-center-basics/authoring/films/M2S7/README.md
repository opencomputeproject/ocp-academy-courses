# Where does AC become DC?

The film is silent. The slide player keeps the picture synchronized with the narration WAV. The opening through the voltage comparison and the original comparison at the end are retained. The former one-second return to the DC busbar has been removed.

| Approximate time | Teaching sequence |
| --- | --- |
| 0–23 seconds | The rack power shelf converts AC to DC. A rear busbar distributes nominal 48 V DC in the Open Rack v3 example. |
| 23–42 seconds | Compatible server contacts engage, the board regulates voltage, and the viewer compares individual cords with the shared DC busbar. |
| 42–58 seconds | Illustrate shared rectifier capacity and then compare current and resistive loss at equal power and conductor resistance. |
| 58–61 seconds | Dissolve straight to one AC-fed server. Keep this same board visible throughout the explanation. |
| 61–66 seconds | Follow the blue power cord into the inlet. |
| 66–72 seconds | Identify the power supply in the server and show where it converts AC to DC. |
| 72–77 seconds | Trace the green DC path to the electronics. Hold the complete path before returning to the two racks. |
| 77.6–86.6 seconds | Compare the two locations of AC-to-DC conversion. End on a stationary comparison. |

The rack and server are simplified teaching models. The paths omit return conductors, wiring and protective equipment. The voltage comparison concerns the conductor alone. The equipment arrangement does not establish the efficiency, availability or hot-swap capability of an installation.

## Edit and rebuild

The narration folder contains the original and insert scripts and timing data. The WAVs are external build inputs. The revised middle passage uses Leo at native speed. It begins at 58.18 seconds. The original closing passage resumes after a short pause. The first and last portions of the original WAV were copied without time stretching or resampling. The full transcript and final WAV are in the course audio folder.

1. For an optional reconstruction, supply the original WAV in `narration/prior/` and the insert in `narration/speech/M2S7/native.wav`, then run `python3 narration/composite.py`. It combines the original WAV and native insert using the recorded edit points. The source and output hashes in edit.json identify the files.
2. Run measure.py in this folder to rebuild timeline.json from the measured audio and the word alignment for the insert. The original cues in prior-timeline.json apply only to the unchanged regions. Realign after any further edits to the recording.
3. Edit sequence.h and labels.json for geometry, animation and text. The short blends in film.cpp align to the pauses on either side of the AC-fed server scene.
4. Run render.py with a list of times for a proof sheet, or without arguments to create M2S7.mp4 and the poster. The command uses Apple Clang, Python, Pillow, FFmpeg and Inter Variable. The FF and INTER_FONT variables can override the paths.
5. Run verify.py with NumPy and Pillow to decode the video, verify duration, check the edge and end frames and produce a filmstrip. Review the resulting movie against the WAV before updating the course files. The completed film uses 1920 × 1080 H.264 at 30 fps.
