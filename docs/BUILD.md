[Русская инструкция](../README.md) · [English guide](../README.en.md)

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

Tests cover 720 generator combinations, note lifetimes, deterministic generation,
locked chords, real sample-bank loading, alternate takes, bass pitch mapping,
cymbal tails, audio/MIDI playback over three loops, stopping/seeking, tempo changes,
state round trips, rejected invalid projects, MIDI/WAV exports, editor creation and
loading the compiled VST3 through a JUCE host. Automated rendering does not replace
interactive testing in Logic, Reaper or Ableton; this release remains a beta.

