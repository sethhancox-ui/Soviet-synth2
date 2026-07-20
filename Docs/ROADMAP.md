# Roadmap — from Stage 1 to the full spec

Stage 1 (this build) implements a genuinely working core: real polyphony, real
band-limited oscillators, a real filter with envelope/key-track modulation,
a real arpeggiator, real effects, and a themed, functional GUI. Everything
below is additive on top of that foundation — none of it requires throwing
away or re-architecting Stage 1 code.

| Stage | Adds | Depends on |
|---|---|---|
| 2 | 3rd oscillator, oscillator sync/spread, unison (2–16 voices) | `SynthVoice` osc section |
| 3 | 24dB ladder filter model, drive stage tuned per filter type | `SynthVoice` filter section |
| 4 | 3rd envelope (mod env), 4 LFOs, full modulation matrix (source × destination grid, macros) | new `ModMatrix` class feeding `VoiceParams` |
| 5 | Chorus/ensemble, phaser, flanger, bit-crusher, tube saturation, compressor, EQ, stereo widener, wow/flutter, vinyl/cassette noise | new `EffectsChain` replacing `applyEffects()` |
| 6 | 16-step sequencer with accent/tie/slide/probability, per-step automation lanes | parallel to `Arpeggiator`, shares note-trigger path |
| 7 | 8 assignable macro knobs wired into the mod matrix | Stage 4 |
| 8 | Oscilloscope, spectrum analyser, VU meter, full categorized patch browser UI | `PluginEditor`, new visualiser components |
| 9 | MPE support (per-note pitch bend / pressure / timbre) | voice allocation rewrite in `PluginProcessor` |
| 10 | Preset bank expansion toward 500+, external `.xml`/`.json` bank format, user preset save | `PresetManager` |

## Design intent carried through every stage

- One shared parameter tree (`AudioProcessorValueTreeState`) — GUI, automation,
  and presets never diverge.
- DSP classes stay header-only and dependency-light so they can be unit-tested
  standalone or reused in a future mobile/AUv3 build.
- The GUI's Soviet-industrial visual language (steel, military green, red
  accent, Bakelite knob, Cyrillic labelling, rivet/star motifs) is centralized
  in `SovietLookAndFeel` so new panels automatically match.
