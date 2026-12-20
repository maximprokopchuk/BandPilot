# Band Pilot 0.2 — recording sources and credits

## Guitar.bpb — FreePats FSBS Electric Guitar Direct

Source: https://freepats.zenvoid.org/ElectricGuitar/clean-electric-guitar.html
Archive: https://github.com/freepats/electric-guitar-FSBS-direct/releases/download/2022-09-11/EGuitarFSBS-direct-SFZ%2BFLAC-20220911.7z
Version: 2022-09-11. Licence: CC0 1.0; original text in FreePats-CC0.txt.

122 direct electric-guitar recordings, soft/hard attack layers and four takes where
available. Prepared by resampling to 44.1 kHz, removing subsonic DC, trimming to six
seconds, applying an end fade, balancing gain and encoding losslessly as PCM16 FLAC.
The runtime adds amp/cabinet-style filtering and saturation, stereo double tracking
and an envelope/filter treatment for muted strokes. The mute treatment is processed
from sustain recordings; it is not a separate set of recorded palm-muted notes.
Fender is a source-instrument description, without affiliation or endorsement.

## Bass.bpb — Karoryfer Black And Blue Basses

Source: https://shop.karoryfer.com/pages/free-black-and-blue-basses
Source files: https://github.com/sfzinstruments/karoryfer.black-and-blue-basses
Version: v1.002. Licence: CC0; original text in Karoryfer-CC0.txt.

120 selected recordings from Darkblack (fingerstyle) and Babyblue (picked),
two dynamics and three round-robin takes at ten source pitches for each bass.
Prepared by subsonic filtering, trimming to 4.2 seconds, an end fade, common gain
balancing and lossless 44.1 kHz / PCM16 FLAC encoding. Original source filenames
and relative dynamics are retained in manifest.json. Source names/maps are one
octave above the recorded fundamentals; Band Pilot corrects this for concert-pitch MIDI.

## Drums.bpb — DrumGizmo DRSKit and CrocellKit

Drum samples provided by DrumGizmo.org

Sources:
- DRSKit 2.1, DrumGizmo team; instruments supplied by Jes Eiler / DRSDrums:
  https://www.drumgizmo.org/wiki/doku.php?id=kits:drskit
  https://drumgizmo.org/kits/DRSKit/DRSKit2_1.zip
- CrocellKit 1.1, DrumGizmo team and Crocell; recorded at JBOSound with microphone
  setup by Jacob Olsen:
  https://www.drumgizmo.org/wiki/doku.php?id=kits:crocellkit
  https://drumgizmo.org/kits/CrocellKit/CrocellKit1_1.zip

Licence for these recordings and adaptations: CC BY 4.0:
https://creativecommons.org/licenses/by/4.0/

360 prepared positions: DRS Studio, Crocell Metal and DRS Brushes, with three
dynamic zones and three selected hits per zone/articulation. Adapted from the
credited Live.gpb bank in Groove Pilot (see GroovePilot-NOTICE.txt). Direct,
overhead and room channels were mixed to stereo, resampled, balanced together,
and encoded losslessly as PCM16 FLAC. The upstream bank already includes EQ,
trimming and Vorbis encoding; this derivative does not restore lost data.
No Toontrack or other proprietary commercial recordings are included.

When publishing music using these drum recordings, include appropriate credits.
A suggested line for album notes or other musician credits:

> Drum samples from DRSKit and CrocellKit by DrumGizmo.org and Crocell,
> adapted for Groove Pilot and Band Pilot, CC BY 4.0.
> https://www.drumgizmo.org/ · https://creativecommons.org/licenses/by/4.0/

No endorsement by the sample creators is implied.

## Rebuilding and checksums

Tools/pack_sounds.py builds the three banks with Python, NumPy, SciPy and soundfile.
Its inputs are the linked FreePats archive, the selected Karoryfer source WAV files,
and Groove Pilot's Live.gpb. Sound/manifest.json lists every prepared sample and the
SHA-256 of each distributed bank. Tools/verify_assets.py checks packaged data.

The application source is licensed separately under AGPL-3.0-only. The sample banks
retain the licences above and are not relicensed under AGPL.
