# Sputnik-1980 (СПУТНИК-1980) — Soviet Industrial Synth
### Stage 1 build — JUCE / Audio Unit (+ VST3) for macOS

## What's in this build

- 8-voice polyphonic engine, 2 PolyBLEP oscillators (Saw/Square/Triangle/Sine/Pulse) + noise per voice
- Multi-mode state-variable filter (LP/HP/BP) with envelope amount + key tracking
- 2 ADSR envelopes (amp + filter), 1 shared LFO (Sine/Tri/Square/S&H) → pitch, PWM, cutoff
- Pre-filter analogue-style drive/saturation, "vintage drift" per-oscillator instability
- Tape-style delay + algorithmic reverb
- Tempo-independent arpeggiator (Up/Down/Up-Down/Random/Chord, latch, swing, octaves)
- Soviet-industrial GUI: brushed steel + military green + red-accent Bakelite knobs, Cyrillic labels
- 10 hand-authored factory presets with mood/genre/tag metadata (architecture scales to 500+)
- Full parameter automation via `AudioProcessorValueTreeState` (host automation + state save/restore)

## What Stage 1 deliberately leaves out (see `Docs/ROADMAP.md`)

3rd oscillator, unison (up to 16 voices), 24dB ladder filter model, 3rd envelope (mod env),
4 LFOs total, full modulation matrix, chorus/ensemble/phaser/flanger/bit-crusher/tube-sat/
compressor/EQ/stereo-widener/wow-flutter, 16-step sequencer, 8 macro knobs, MPE,
oscilloscope/spectrum analyser/VU meter widgets, and the remaining ~490 presets.
These are additive — nothing above requires re-architecting what's already built.

---

## Prerequisites (macOS)

- Xcode 14+ with command line tools: `xcode-select --install`
- CMake 3.22+: `brew install cmake`
- Internet access on first build (CMake's `FetchContent` pulls JUCE 7.0.12 from GitHub —
  or set `-DJUCE_LOCAL_PATH=/path/to/JUCE` to use a local checkout instead)

## Build

```bash
cd SovietSynth
cmake -B build -G Xcode
cmake --build build --config Release
```

This produces, inside `build/SovietSynth_artefacts/Release/`:
- `AU/Sputnik-1980.component`
- `VST3/Sputnik-1980.vst3`
- `Standalone/Sputnik-1980.app`

Because `COPY_PLUGIN_AFTER_BUILD` is enabled, CMake also copies these into:
- `~/Library/Audio/Plug-Ins/Components/` (AU)
- `~/Library/Audio/Plug-Ins/VST3/` (VST3)

## Validate the Audio Unit

Apple's `auval` tool checks that the AU is well-formed before Logic will load it reliably:

```bash
auval -v aumu Sput Gzvp
```

(`aumu` = music device, `Sput` = plugin code, `Gzvp` = manufacturer code — both set in
`CMakeLists.txt`). A clean run ends with `PASSED`.

## Use it in Logic Pro X

1. Quit Logic Pro if it's running.
2. Build as above (or just run the Standalone app once — that also registers the AU).
3. Relaunch Logic Pro → create a Software Instrument track → in the instrument slot,
   choose **AU Instruments → GlavZvukProm → Sputnik-1980**.
4. If it doesn't appear, open **Logic Pro → Preferences → Plug-In Manager** and click
   *Reset & Rescan Selection*, or run `auval` above to see the specific failure.

## Apple Silicon / Intel

`CMAKE_OSX_ARCHITECTURES` is set to `arm64;x86_64`, so a single build produces a
universal binary that runs natively on both.

## Project layout

```
SovietSynth/
├── CMakeLists.txt
├── Source/
│   ├── PluginProcessor.h/.cpp      — parameters, voice engine, effects, arp glue
│   ├── PluginEditor.h/.cpp         — Soviet-industrial GUI layout
│   ├── DSP/
│   │   ├── Oscillator.h            — PolyBLEP oscillator + vintage drift
│   │   ├── SynthVoice.h            — per-voice signal path
│   │   ├── SynthSound.h
│   │   └── Arpeggiator.h
│   ├── GUI/
│   │   └── SovietLookAndFeel.h/.cpp — Bakelite knob / panel drawing
│   └── Presets/
│       └── PresetManager.h/.cpp    — factory bank + load/apply logic
└── Docs/
    └── ROADMAP.md
```
