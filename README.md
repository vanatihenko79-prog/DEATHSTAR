# DEATHSTAR: Imperial Multi-FX (VST3)

10 modules: Ladder Filter (auto-wah / cocked wah), Drive (germanium, silicon, octave-up, core fuzz, crush),
Ring Mod / Optical Tremolo, Phaser (4/8/12 stage + Uni-Vibe), Chorus/Flanger/Vibrato/Rotary,
Kyber Harmonizer (4 voices + Sith Chaos Arp), Tractor Beam Resampler, Delay (BBD / Tape / Bucket),
Reverb (Hall / Spring / Corridor), Optical Sustainer. 150 presets in 10 chapters. Global Key + Scale.
Signal order is fixed: Filter > Drive > Ring/Trem > Phaser > Chorus > Harmonizer > Resampler > Delay > Reverb > Sustainer.

## Build on GitHub (no tools to install)
1. Create a new repository (Public), upload this whole folder including the hidden `.github` folder
   (or create `.github/workflows/build.yml` in the browser and paste the file).
2. Open the Actions tab, wait for "build-mac" (about 10 to 15 minutes), download the artifact `Deathstar-mac-vst3`.
3. Unzip, then in Terminal:
   mkdir -p ~/Library/Audio/Plug-Ins/VST3 && cp -R ~/Downloads/Deathstar.vst3 ~/Library/Audio/Plug-Ins/VST3/ && xattr -cr ~/Library/Audio/Plug-Ins/VST3/Deathstar.vst3
4. DAW: rescan plugins (FL Studio: Options > Manage plugins > Find installed plugins).

## Build locally on Mac
xcode-select --install; brew install cmake
cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target Deathstar_VST3 --config Release -j8
(the plugin is copied to ~/Library/Audio/Plug-Ins/VST3 automatically)
