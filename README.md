# Band Pilot

<img src="Assets/app-icon.png" width="128" alt="Band Pilot icon">

**An offline backing band and music idea generator for rock, metal and blues.**
Create chord progressions and melodies, play guitar over a looping band, and save
an audio backing track without setting up several virtual instruments.

[Русская инструкция](README.ru.md) · [Downloads](https://github.com/maximprokopchuk/BandPilot/releases)

![Band Pilot interface](docs/Band-Pilot.png)

## 0.2 Live Band Beta

- 122 real electric-guitar DI recordings, dynamic layers and alternate takes.
- Clean, crunch and high-gain processing with cabinet-style filtering.
- Stereo rhythm-guitar double tracking, strums and processed muted strokes.
- 120 fingerstyle/picked bass recordings from Karoryfer Darkblack and Babyblue.
- 360 acoustic drum positions: DRS Studio, Crocell Metal and DRS Brushes.
- Style-specific rhythm playing, velocity variation, ghost notes and fills.
- Cymbals and room tails continue naturally across the loop boundary.
- All sound banks included; works independently of RIFT and Groove Pilot.

## Make a backing track

1. Choose a key, mode, style, bar count and tempo. Current meter is 4/4, one chord per bar.
2. Leave **«Бэкинг для соло»** enabled and click **«Пуск»**. Rhythm guitar, bass and drums loop.
3. Click a chord card to edit its root and quality. Lock chords you want to keep.
4. **«Новая гармония»** regenerates unlocked chords. **«Новая мелодия»** generates a new motif.
5. Disable backing mode to hear the melody guitar.
6. **«Звук группы…»** lets you override guitar processing, bass and drum kit independently.
7. **«Сохранить WAV»** exports one full loop of the current mix, stereo 48 kHz / 24 bit.

The generated music is an editable starting point. The guitar processing is a
lightweight built-in amp/filter chain, not a RIFT neural amp model. Muted strokes
use damped sustain recordings. A sampled band is not a recording of session musicians.

## Install

- **macOS:** PKG installs the standalone app, AU and VST3 plus shared sound banks.
  The universal build supports Apple Silicon and Intel. Bundles are ad-hoc signed;
  the installer is not Developer ID signed or notarized.
- **Windows x64:** EXE installs the standalone app, VST3 and shared sound banks.
  A portable ZIP is also provided.
- **Linux x64 / Ubuntu 24.04:** DEB installs the app, VST3, desktop entry and sound banks.
  A portable ZIP is also provided.

For portable builds keep the `Sound` directory next to the app/plugin as packaged.
Copying only an executable or plugin omits its recordings. When the banks are
missing the app shows an error rather than substituting synthetic instruments.

In Logic use AU Instruments → Band Pilot → Band Pilot. In Reaper/Ableton choose
the VST3 instrument. Enable **«Темп и пуск из DAW»** to follow host tempo/transport;
the manual Play/Stop buttons switch to internal transport. Standalone audio devices
are selected in the JUCE wrapper's Audio/MIDI Settings window. There is no guitar
input or DI recording: monitor your guitar with RIFT, a DAW or a hardware processor.

## Projects and MIDI

`.bpilot` stores the progression, locked chords, generation seeds, mix and sound
choices; DAW projects retain the same state. Legacy Harmony Pilot `.hpilot` files
are accepted. Generation is deterministic for the same settings and seeds.

Optional MIDI exports contain all parts or one selected part, tempo, 4/4 and chord
markers. Channels: rhythm guitar 1, melody 2, bass 3, drums 10 (GM). MIDI export
includes muted parts and the melody in backing mode; WAV uses the audible mix.
Realtime MIDI output routing depends on the DAW and plugin format. No automatic
linking to RIFT or Groove Pilot is implemented.

## Build and verify

JUCE 8.0.6 is included as a pinned source archive. C++20 and CMake 3.22+ are required.
No network connection is needed to compile the checked-out source.

```sh
python3 Tools/verify_assets.py
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 3
ctest --test-dir build -C Release --output-on-failure
python3 Tools/package.py --build build --out dist
```

On Linux install the dependencies listed in `.github/workflows/build.yml`, and run
graphical integration tests under `xvfb-run -a`. On Windows use the x64 Visual Studio
generator and NSIS for the EXE installer. For macOS universal builds configure with
`-DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"`.

The test environment sets `BANDPILOT_SOUND_DIR` to the checked-out `Sound` folder.
For a manual development launch set the same variable. Installed builds find the
shared banks in the standard platform data directory.

Tests cover 720 generator combinations, note lifetimes, deterministic generation,
locked chords, real sample-bank loading, alternate takes, bass pitch mapping,
cymbal tails, audio/MIDI playback over three loops, stopping/seeking, tempo changes,
state round trips, rejected invalid projects, MIDI/WAV exports, editor creation and
loading the compiled VST3 through a JUCE host. Automated rendering does not replace
interactive testing in Logic, Reaper or Ableton; this release remains a beta.

## Credits and licence

Code: AGPL-3.0-only. JUCE and its third-party components retain their own licences.
Guitar and bass recordings: CC0. Drum recordings and adaptations: CC BY 4.0.
**[Read recording sources, modifications and credits](Sound/NOTICE.md)** before
publishing music using the drum recordings. The sound banks are separately licensed.

The icon was created with an image-generation tool; its prompt is in
[Assets/icon-prompt.txt](Assets/icon-prompt.txt).
