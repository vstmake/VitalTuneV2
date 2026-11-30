# VitalTune

Open-source JUCE VST3/Standalone pitch-correction prototype with a black/red interface.

## Automatic Windows build using GitHub

1. Create a GitHub repo and upload/push this project folder.
2. Initialize submodules: `git submodule update --init --recursive`
3. On GitHub, open **Actions** and wait for **Build VitalTune VST3** to finish.
4. Open the completed workflow run and download the `VitalTune-Windows-VST3` artifact.
5. Extract and install the `.vst3` bundle into `C:\\Program Files\\Common Files\\VST3`.
6. In FL Studio, open Plugin Manager and scan.

## Local build

Prerequisites: Windows, Visual Studio 2022 (Desktop C++), CMake, Git.

```bash
git clone --recurse-submodules https://github.com/YOUR-NAME/VitalTune.git
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

## Audio engine status

Prototype only: pitch analysis/scale-target logic is experimental. The current audio-processing code is not a robust pitch-shifter and has not been tested in FL Studio. Audio-engine work, latency/artifact improvement, and testing are required before relying on it.

## License

Review JUCE's licensing terms and select a license for your own contributions before distributing binaries.
