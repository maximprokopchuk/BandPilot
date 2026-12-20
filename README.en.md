# Band Pilot · backing band and music idea generator

<img src="Assets/app-icon.png" align="right" width="96" alt="Band Pilot icon">

[Русский](README.md) · **English**

An offline backing band for **rock, metal and blues**. Generate chord progressions
and melodies, loop a band for solo practice, and save an audio backing track.
Standalone, AU and VST3; all sound banks included.

**[Download Band Pilot 0.2 Live Band Beta 1](https://github.com/maximprokopchuk/BandPilot/releases/tag/v0.2.0-beta.1)** · [Quick start](#quick-start) · [Sound](#sound) · [DAW setup](#daw-setup) · [Build](docs/BUILD.md)

## Download and install

| System | Direct download | Includes |
|---|---|---|
| **macOS 11+, Apple Silicon and Intel** | **[macOS PKG · 108 MiB](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-macOS-universal.pkg)** | App, AU for Logic Pro, VST3 and sound banks |
| **Windows x64** | **[Windows EXE · 83 MiB](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-win64.exe)** | Start menu app, VST3 and sound banks |
| **Ubuntu 24.04 / Linux x86_64** | **[Linux DEB · 71 MiB](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/band-pilot_0.2.0_amd64.deb)** | Desktop app, VST3 and sound banks |

Close the app and your DAW before installing. This beta uses ad-hoc signatures
without Apple notarization on Mac and has no Authenticode publisher signature on Windows.
[SHA-256 checksums](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-SHA256SUMS.txt).

**[Listen: rock → metal → blues · WAV, 7 MB](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-Rock-Metal-Blues.wav)**

<details>
<summary>Portable builds, examples and source</summary>

- [macOS portable ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-macOS-universal-portable.zip)
- [Windows x64 portable ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-win64-portable.zip)
- [Linux x64 portable ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-linux-x64-portable.zip)
- [Example projects, MIDI and audio](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-Examples.zip)
- [Full source, recordings and JUCE](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-Source.zip)
- [Validation report](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/Validation.txt)

Keep the `Sound` folder next to the portable app and plugins as packaged.

</details>

## Quick start

**The current interface is Russian.** The labels below match the application.
The [Russian walkthrough includes the actual interface screenshot](README.md#start).

1. Choose a key, mode, style, bar count and tempo.
2. Leave **«Бэкинг для соло»** (backing for solo practice) enabled and click **«Пуск»** (Play).
3. **«Новая гармония»** generates another progression. Select a chord card to edit its root and quality.
4. **«Закрепить аккорд»** locks a chord during regeneration.
5. Disable backing mode and click **«Новая мелодия»** to hear another melody over the progression.
6. Adjust the instrument levels. Zero mutes a part.
7. **«Сохранить WAV»** saves one full loop of the audible mix, stereo 48 kHz / 24 bit.

Current meter is 4/4, one chord per bar, 4/8/12/16 bars and 40–240 BPM.
Choose 12 bars for the full blues form. Monitor your own guitar through RIFT,
a DAW or a hardware processor. Standalone audio devices are selected in the
wrapper's **Audio/MIDI Settings** menu.

## Sound

**«Звук группы…»** selects guitar processing, bass and drum kit independently.
The defaults follow the style:

| Style | Guitar | Bass | Drums |
|---|---|---|---|
| Rock | Crunch, strums and stereo double tracking | Picked · Babyblue | DRS Studio |
| Metal | High Gain, power chords and muted strokes | Picked · Babyblue | Crocell Metal |
| Blues | Clean, shuffle | Fingerstyle · Darkblack | DRS Brushes |

There are 122 guitar recordings, 120 bass recordings and 360 prepared drum positions.
Alternate takes, dynamics, ghost notes and fills vary the performance. Cymbal and
room tails continue across loop boundaries. Muted guitar strokes use processed
sustain recordings; the built-in amp/filter chain is not a RIFT neural model.

## DAW setup

| Host | Open Band Pilot |
|---|---|
| Logic Pro | Software Instrument track → AU Instruments → Band Pilot → Band Pilot |
| REAPER | Track FX → search for **Band Pilot** → VST3 instrument or AU on Mac |
| Ableton Live | Browser → Plug-ins → VST3 → Band Pilot |

Enable **«Темп и пуск из DAW»** to follow host tempo and transport. Manual Play/Stop
switches to internal transport; enable the checkbox again to follow the host.
There is no guitar input or DI recording. No automatic linking to RIFT or Groove Pilot is implemented.

## Projects and MIDI

`.bpilot` stores the progression, locked chords, generation settings, mix and sound
choices; DAW projects retain the same state. Legacy `.hpilot` files are accepted.

Optional MIDI exports contain all parts or a selected part, tempo, meter and chord
markers. Channels: rhythm guitar 1, melody 2, bass 3, drums 10 (GM). MIDI includes
muted parts and the melody in backing mode; WAV uses the audible mix.
Realtime MIDI routing depends on the DAW and plugin format.

## Status and credits

This is a beta. Automated builds and audio/MIDI tests passed on macOS, Windows
and Linux, including compiled VST3 loading. AU was also rendered through a native
macOS host. Interactive sessions in Logic, REAPER and Ableton have not been verified.
There is no piano-roll editing, MIDI import, verse/chorus arrangement or variable meter yet.

Code: AGPL-3.0-only. Guitar by FreePats and bass by Karoryfer: CC0.
DRSKit/CrocellKit drums by DrumGizmo.org and Crocell, adapted for Groove Pilot
and Band Pilot: CC BY 4.0. [Recording sources, changes and music credits](Sound/NOTICE.md).

[Build instructions and checks](docs/BUILD.md) · [Русская инструкция со скриншотом](README.md)
