# Localizing the teaching films

Each locale's `authoring/films/MxSy` folder contains the strings keyed by the [shared English scene](films) and a clock for the localized narration. The WAV hash identifies the paced master. The release MP3 hashes are in the locale’s `authoring/delivery-audio.json`. WAVs and temporary renders are kept outside Git.

Each pair in `source_to_local_seconds` maps an English scene cue to the corresponding time in the translated speech. Interpolate between adjacent anchors. For each output frame at 30 fps, invert that mapping to obtain the source camera and geometry time. Use the rounded frame count in the timing file. A practice replay time uses the forward mapping. The slide audio player owns playback and seeking.

The shared C++ scenes supply geometry and label coordinates. Render each label once using the regional Noto font and a symbol font for arrows where needed. For scenes using `overlay.h`, the meter graphics and label positions come from the same overlay pass. Keep only the graphics when preparing a text-free plate. Check the actual final frames for overprinting, especially M2S11, M3S9, M3S10 and M4S8. Leave room beside the network history chart in M3S9. M4S7 and M4S11 use the Python compositors and the same timings mapped to their named beats.

After a film edit, refresh the matching poster, the M3S13 or M4S19 still if applicable, and the figure's text inventory and hash. Review the original recording player and the narrated film controls separately. The package builder uses the finished localized films as supplied.
