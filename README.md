# SKY KEYS Dj Tony — JUCE VST3 starter

## What this starter contains
- JUCE/CMake VST3 + Standalone project
- Polyphonic JUCE sampler (32 voices)
- WAV/AIFF/FLAC/OGG sample loading
- 500 preset browser slots (placeholder names)
- Basic state persistence for selected preset and loaded sample path
- Original dark blue interface identity

## Requirements
- Windows 10/11 x64
- Visual Studio 2022 with Desktop development with C++
- CMake 3.22+
- JUCE 7 or 8 checkout

## Configure and build
Open a Developer PowerShell for VS 2022.

1. Download/clone JUCE, for example to `C:\JUCE`.
2. Configure:
   `cmake -S . -B build -DJUCE_DIR=C:\JUCE\lib\cmake\JUCE`
3. Build:
   `cmake --build build --config Release`
4. Find the VST3 under:
   `build\SKY_KEYS_Dj_Tony_artefacts\Release\VST3\SKY KEYS Dj Tony.vst3`

If CMake cannot find JUCE, check that JUCE_DIR points to the folder containing `JUCEConfig.cmake`.

## First test
Open the Standalone build or load the VST3 in FL Studio. Press LOAD WAV SAMPLE, choose a WAV file, then play MIDI notes.

## Important next development steps
1. Replace placeholder preset names with a JSON manifest and real sample mappings.
2. Add per-preset root note, key/velocity zones, loop points, tuning and gain.
3. Move sample loading/state restoration off the audio thread and add robust thread-safe sample swapping before production use.
4. Add effects (reverb, delay, chorus, EQ), modulation, filters, envelopes and a polished browser.
5. Create original/licensed samples for all 500 presets. The 500 entries in this starter are slots, not finished sounds.

Only use samples you own or are licensed to distribute. Do not copy a commercial plugin's protected preset bank or branding.
