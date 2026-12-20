# Band Pilot · backing band and music idea generator

<img src="Assets/app-icon.png" align="right" width="96" alt="Band Pilot icon">

[Русский](README.md) · **English**

An offline backing band for **rock, metal and blues**. Generate chord progressions
and melodies, loop a band for solo practice, and save an audio backing track.
Standalone, AU and VST3; all sound banks included.

**[Download Band Pilot 0.4.1 Chord Follow Beta 1](https://github.com/maximprokopchuk/BandPilot/releases/tag/v0.4.1-beta.1)** · [Quick start](#quick-start) · [Sound](#sound) · [DAW setup](#daw-setup) · [Build](docs/BUILD.md)

## Download and install

| System | Direct download | Includes |
|---|---|---|
| **macOS 11+, Apple Silicon and Intel** | **[macOS PKG](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/BandPilot-0.4.1-macOS-universal.pkg)** | App, AU for Logic Pro, VST3 and sound banks |
| **Windows x64** | **[Windows EXE](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/BandPilot-0.4.1-win64.exe)** | Start menu app, VST3 and sound banks |
| **Ubuntu 24.04 / Linux x86_64** | **[Linux DEB](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/band-pilot_0.4.1_amd64.deb)** | Desktop app, VST3 and sound banks |

Close the app and your DAW before installing. This beta uses ad-hoc signatures
without Apple notarization on Mac and has no Authenticode publisher signature on Windows.
[SHA-256 checksums](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/BandPilot-0.4.1-SHA256SUMS.txt).

**[Listen: rock → metal → blues · WAV, 7 MB](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/BandPilot-Rock-Metal-Blues.wav)**

<details>
<summary>Portable builds, examples and source</summary>

- [macOS portable ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/BandPilot-0.4.1-macOS-universal-portable.zip)
- [Windows x64 portable ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/BandPilot-0.4.1-win64-portable.zip)
- [Linux x64 portable ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/BandPilot-0.4.1-linux-x64-portable.zip)
- [Example projects, scores, MIDI and audio](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/BandPilot-0.4.1-Examples.zip)
- [Full source, recordings and JUCE](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/BandPilot-0.4.1-Source.zip)
- [Validation report](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.1-beta.1/Validation.txt)

Keep the `Sound` folder next to the portable app and plugins as packaged.

</details>

## Quick start

**The current interface is Russian.** The labels below match the application.
The [Russian walkthrough includes the actual interface screenshot](README.md#start).

1. Choose a key, mode, style, bar count and tempo.
2. Leave **«Бэкинг без мелодии»** (backing for solo practice) enabled and click **«Пуск»** (Play).
3. **«Новая гармония»** generates another progression. Select a chord card to edit its root and quality.
4. **«Закрепить аккорд»** locks a chord during regeneration.
5. Disable backing mode and click **«Новая мелодия»** to hear another melody over the progression.
6. Adjust the instrument levels. Zero mutes a part.
7. **«Сохранить WAV»** saves one full loop of the audible mix, stereo 48 kHz / 24 bit.

Current meter is 4/4, one chord per bar, 4/8/12/16 bars and 40–240 BPM.
Choose 12 bars for the full blues form. Monitor your own guitar through RIFT,
a DAW or a hardware processor. Standalone audio devices are selected in the
wrapper's **Audio/MIDI Settings** menu.

## Harmony, notation and custom tuning

The **«Создать»** (Create) page offers 18 subgenres across rock, metal and blues, seven moods,
chord complexity, tension, modal borrowing, phrase endings, tonic pedal, and a no-sevenths option.
Profiles change harmonic preferences and backing rhythms. Nine modes include Lydian,
Phrygian, Locrian and jazz melodic minor. There are 21 chord qualities, including sus,
add9, sixths, ninths, half-diminished, diminished seventh, minor-major seventh and augmented chords.
Zero borrowing keeps newly generated chords within the selected mode; locked chords remain intact.

All options use visible controls. The text wishes field was removed in 0.4.
The three pages are Create, Review and Song. Current-idea tuning is always visible in the top-right
header. Bottom-right Auto / 80% / 90% / 100% controls scale; Auto fits the editor to the screen.

Open **«Разобрать» → «Мелодия · ноты и TAB»** (Review → Melody) for standard guitar notation, TAB, recommended left-hand
fingers and a fretboard. Click a note to inspect it, double-click or use the arrow buttons to audition it.
The current note is highlighted during playback. Swing uses straight eighth-note notation with a Swing label.
Guitar staff notation is written one octave above sounding pitch and marked with an octave treble clef.

Choose a tuning preset in the header, or click **«Свой…»** (Custom) and enter each string's note, **string 1 first**, for any custom 6/7/8-string
or drop tuning. Presets include Standard E, Drop D/C/B, DADGAD, Open G/D, Standard D,
7-string Standard B/Drop A and 8-string Standard F♯/Drop E.
Standard 8-string low to high: F♯1–B1–E2–A2–D3–G3–B3–E4.
Use `E4`, `F#1`, `Bb2` or MIDI 0–127; click **«Применить строй»** (Apply tuning).
Set the fret limit, preferred hand position (0 = auto), and whether open strings are allowed.
Fingering is a recommendation, with 0 for an open string and 1–4 for left-hand fingers.

Retuning recalculates TAB while preserving the sounding melody. Unavailable notes are marked;
new generation respects the new range. **PDF** exports a vector A4 score; **MusicXML** includes
both staves, chord symbols, tuning and fingers. MusicXML export requires pitches and open strings
at C0 or above; PDF and generation support the full MIDI range.
See the [Russian score walkthrough and actual interface screenshots](README.md#score).

## Chord fingerings and song sections

Open **«Разобрать» → «Аккорды · аппликатуры»** for the current chord and the next two bars,
each with its name, chord type, pitch classes, fingering and section tuning. **«Следить за музыкой»**
(Follow music) is enabled by default and follows playback through section/repeat/loop boundaries.
Amber marks the playing chord; the Create page also highlights the playing bar.

Power chords such as F#5 are labelled separately and contain root/fifth only, with optional octave
doubling. New suggestions prefer two or three adjacent strings; Drop D F#5 starts with a three-string
barre at fret 4. Full F# displays F#–A#–C#, while F#m displays F#–A–C#.

Compact alternative fingerings sit below. Selecting one holds the inspected chord and enlarges the
candidate without changing the saved music. Audition it, then use **«Применить к гитаре»** (Apply).
Re-enable Follow to resume. Stopping retains the last visible chord. In song playback, applying a
shape updates the displayed section while preserving the working idea. Saved broad power shapes
from older projects are kept until explicitly replaced. Recommended forms are marked clearly.
Low strings are on the left; `o` means open, `x` means mute, fingers are 1–4 and a line marks a barre.

Use **«Добавить в песню…»** (Add to song) to save the current idea as an intro, verse, pre-chorus,
chorus, bridge, solo, outro or custom part. Generate the next idea independently.
The **«Песня»** (Song) page lets you rename, reorder, repeat ×1–×8, duplicate or remove sections.
Open a part in the editor, change it, then explicitly **«Обновить секцию из идеи»** (Update section).
Saved parts retain their own notes, tuning, chord shapes and instrument settings.

Up to 32 sections / 256 expanded bars, with one global tempo and mixer. Select **«Песня целиком»**
(Whole song) in the bottom playback/export selector for ordered playback and complete WAV/MIDI export.
MIDI includes section/chord markers. The whole arrangement loops at the end; **«Играть отсюда»** starts
from the selected section. Score/PDF/MusicXML exports cover the current idea.
The [Russian guide shows the actual redesigned interface](README.md#song).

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

`.bpilot` stores the progression, locked chords, generation settings, mix, sound
choices, tuning, chord shapes, generated notes and all song sections; DAW projects retain the same state. Legacy `.hpilot` and 0.2/0.3 `.bpilot` files retain their original generation. New generation uses 0.3.

Optional MIDI exports contain all parts or a selected part, tempo, meter and chord
markers. Channels: rhythm guitar 1, melody 2, bass 3, drums 10 (GM). MIDI includes
muted parts and the melody in backing mode; WAV uses the audible mix.
Realtime MIDI routing depends on the DAW and plugin format.

## Status and credits

This is a beta. Automated builds and audio/MIDI tests passed on macOS, Windows
and Linux, including compiled VST3 loading. AU was also rendered through a native
macOS host. Interactive sessions in Logic, REAPER and Ableton have not been verified.
There is no piano-roll editing, MIDI import or variable meter yet.

Notation glyphs: [Bravura by Steinberg](https://github.com/steinbergmedia/bravura),
[SIL Open Font License 1.1](Assets/Bravura-LICENSE.txt).

Code: AGPL-3.0-only. Guitar by FreePats and bass by Karoryfer: CC0.
DRSKit/CrocellKit drums by DrumGizmo.org and Crocell, adapted for Groove Pilot
and Band Pilot: CC BY 4.0. [Recording sources, changes and music credits](Sound/NOTICE.md).

[Build instructions and checks](docs/BUILD.md) · [Русская инструкция со скриншотом](README.md)
