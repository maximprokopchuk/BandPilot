[Русская инструкция](../README.ru.md) · [English guide](../README.md)

# Build and verify Band Pilot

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

Tests cover 1,944 modal/profile combinations, 216 tuning/mode/open-string combinations,
720 frozen 0.2 compatibility cases, pitch/fret/finger mapping, notation coverage, harmony diversity, note lifetimes, deterministic generation,
locked chords, real sample-bank loading, alternate takes, bass pitch mapping,
cymbal tails, audio/MIDI playback over three loops, stopping/seeking, tempo changes,
state round trips, rejected invalid projects, MIDI/WAV/MusicXML/PDF exports, three redesigned editor pages, chord-shape selection and the song arranger, stopped note audition and
loading the compiled VST3 through a JUCE host. Automated rendering does not replace
interactive testing in Logic, Reaper or Ableton; this release remains a beta.

Bravura is embedded for notation; its unmodified font and SIL OFL license are in `Assets/`.
MusicXML examples were independently validated against the official MusicXML 4.0 XSD;
exported PDFs were parsed and rendered with Poppler for visual review.

0.4 adds 3,024 chord/tuning combinations, independent sections, order/repeats, boundary seeks,
32-section/256-bar limits, full-song state roundtrip, complete MIDI markers/WAV duration,
WAV cancellation and two complete song loops. The audio thread reads an immutable prepared
performance; replaced schedules are retained for reclamation on the UI thread.

0.4.1 adds root/fifth-only compact power shapes, 1–3–4 standard fingering and Drop D barres;
three-chord cursor tests across exact beats, section/repeat/loop boundaries and tuning changes;
native UI follow/hold/resume/stop tests, section-targeted application, no automatic state mutation,
and full/power chord labels/spelling. Header and diagrams were reviewed with the interface designer.
