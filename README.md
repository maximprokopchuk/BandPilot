# Band Pilot · Backing tracks and songwriting

**Download 0.4.2 Beta 1**<br>
**[macOS PKG](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.2-beta.1/BandPilot-0.4.2-macOS-universal.pkg)** · **[Windows EXE](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.2-beta.1/BandPilot-0.4.2-win64.exe)** · **[Linux DEB](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.2-beta.1/band-pilot_0.4.2_amd64.deb)** · [SHA-256](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.2-beta.1/BandPilot-0.4.2-SHA256SUMS.txt)

**English** · [Русский](README.ru.md) · [Quick start](#start) · [Installation](#installation) · [Help](#help) · [All files](https://github.com/maximprokopchuk/BandPilot/releases/tag/v0.4.2-beta.1)

Choose a key and style to hear **guitar, bass and acoustic drums** play a backing track. Practise a solo, explore different chord shapes and assemble a full song. Band Pilot works offline as a standalone app or a DAW instrument.

English is the default. Click **РУС** next to the logo for Russian or **EN** to switch back. Your choice is saved on this computer.

![Creating a backing track with chord cards and a melody preview](docs/en/Band-Pilot-Idea.png)

<a id="start"></a>

## Quick start

1. On **Create**, choose a key, mode and style. Try 12 bars of blues at 90 BPM. Leave **Mute melody** on and turn off **Follow DAW transport** for manual playback, then press **Play**.
2. Choose **New harmony** to try another progression. Click a chord and use **Lock chord** to keep it through the next variation. Turn off backing mode and select **New melody** to hear a lead line.
3. Adjust the four levels. **WAV · idea** exports the audible mix at 48 kHz, 24-bit stereo. [Hear rock, metal and blues](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.2-beta.1/BandPilot-Rock-Metal-Blues.wav) · [Example projects, MIDI and scores](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.4.2-beta.1/BandPilot-0.4.2-Examples.zip)

<a id="sound"></a>

## Shape the band

Select one of **18 subgenres**, nine modes and 21 chord qualities. Each idea has 4, 8, 12 or 16 bars of 4/4, one chord per bar, at 40–240 BPM. **Band sound…** lets you change guitar, bass and kit separately.

| Style | Guitar | Bass | Drums |
|---|---|---|---|
| Rock | Crunch and double tracking | Picked | DRS Studio |
| Metal | High gain and muted power chords | Picked | Crocell Metal |
| Blues | Clean shuffle | Fingerstyle | DRS Brushes |

<a id="score"></a>

## Follow chords and read tabs

On **Explore → Chords · fingerings**, follow the current chord and the next two bars. Choose an alternate shape, audition it and select **Apply to guitar** to use it. Turn **Follow playback** back on to follow playback.

![Chord shapes for the playing section and the next two bars](docs/en/Band-Pilot-Chords-Live-Song.png)

Open **Melody · score and TAB** for notation, tablature and suggested fingering. Pick a tuning for 6, 7 or 8 strings or enter your own, first string first. Changing tuning recalculates the tab while keeping the melody at its original pitch.

| Eight-string fingering | Song sections |
|---|---|
| ![Score, tab and fretboard in Drop E](docs/en/Band-Pilot-8-String.png) | ![Song editor with section order and repeats](docs/en/Band-Pilot-Song.png) |

<a id="song"></a>

## Arrange and export

Use **Add to song…** to save an idea as a section. In **Song**, move sections and repeat each up to eight times. A song can contain 32 sections and 256 bars including repeats. After editing a saved part, choose **Update from idea** to write the changes back.

- **Full song** plays or exports the whole song to WAV or MIDI. MIDI includes muted parts and the lead line. PDF and MusicXML cover the current idea.
- Save a **.bpilot** project to keep chords, tuning, fingerings, notes, sections and the mix.

<a id="installation"></a>

## Installation

Save your project and quit Band Pilot and your DAW. Run one installer, then reopen the host and rescan plug-ins if needed.

| System | Package | Includes |
|---|---|---|
| macOS 11+ · Apple Silicon + Intel | PKG | App in Applications · AU · VST3 |
| Windows 10/11 · x64 | EXE | App in Start · VST3 |
| Ubuntu 24.04 · x86_64 | DEB | Desktop app · VST3 |

The installer includes the sound banks. On Linux, run `sudo apt install ./band-pilot_0.4.2_amd64.deb` in the download folder.

> The Mac package has no Developer ID signature or Apple notarization. The Windows installer is unsigned. Verify the source and checksum before opening the file.

<details>
<summary>Verify your download</summary>

Download the SHA-256 list above. Run the command in your download folder and compare all 64 characters with the entry for your file. If they differ, discard the download.

| System | Command |
|---|---|
| macOS | `shasum -a 256 BandPilot-0.4.2-macOS-universal.pkg` |
| Windows PowerShell | `Get-FileHash .\BandPilot-0.4.2-win64.exe -Algorithm SHA256` |
| Linux | `sha256sum band-pilot_0.4.2_amd64.deb` |

</details>

<a id="daw-setup"></a>

**Logic Pro** — Add a software instrument track and choose **AU Instruments → Band Pilot**. **REAPER or Live** — Load Band Pilot as a VST3 instrument. Enable **Follow DAW transport** to follow the host. Manual Play or Stop switches to internal playback.

<a id="help"></a>

## Help and resources

- **Playing guitar along** — Monitor your instrument through a separate guitar track, RIFT or a hardware processor. Band Pilot supplies the accompaniment.
- **Missing sounds** — Reinstall the banks or keep the portable build together with its `Sound` folder. Choose **Audio/MIDI Settings** in the standalone app to select the output.
- [Build and tests](docs/BUILD.md) · [AGPL-3.0](LICENSE) · [Bravura license](Assets/Bravura-LICENSE.txt) · [Sample credits](Sound/NOTICE.md)

Guitar by FreePats and bass by Karoryfer are CC0. DRSKit and CrocellKit recordings by DrumGizmo.org and Crocell are adapted under CC BY 4.0.
