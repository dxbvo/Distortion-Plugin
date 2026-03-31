# Distortion Plugin (JUCE, C++)

<img src="assets/Screenshot.png" width="300"/>

A real-time audio distortion plugin built with JUCE and modern C++, featuring a custom GUI and a flexible DSP architecture for waveshaping experiments.

---

## ✨ Features

* Real-time audio processing
* Adjustable Drive, Tone, and Output Gain
* Custom rotary knob UI (JUCE LookAndFeel)
* Standalone application + plugin formats (VST3, AU)
* Designed for extensible DSP experimentation (e.g. oversampling, alternative waveshapers)

---

## 🛠️ Tech Stack

* C++ (C++17)
* JUCE framework
* CMake (cross-platform build system)
* Ninja (fast builds)
* VS Code / Xcode

---

## 🚀 Build Instructions

### 1. Clone repository (with JUCE submodule)

```bash
git clone --recursive <your-repo-url>
cd DistortionPlugin
```

### 2. Configure (Ninja)

```bash
cmake -B build-ninja -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

### 3. Build

```bash
cmake --build build-ninja
```

---

## ▶️ Run (Standalone)

```bash
open build-ninja/DistortionPlugin_artefacts/Standalone/DistortionPlugin.app
```

---

## 🎧 Plugin Installation

After building, plugin formats are generated automatically:

* AU (Logic Pro)
  `~/Library/Audio/Plug-Ins/Components`

* VST3
  `~/Library/Audio/Plug-Ins/VST3`

You can load the plugin in your DAW (e.g. Logic Pro, Ableton Live).

---

## 🧠 DSP Overview

The distortion is currently based on a nonlinear waveshaping approach:

* Input signal is amplified using a **drive parameter**
* Nonlinear function (e.g. `tanh`) applies harmonic distortion
* Output gain compensates level

Future improvements:

* Oversampling to reduce aliasing
* Alternative waveshapers (soft/hard clipping, asymmetric distortion)
* Tone shaping filters

---

## 📂 Project Structure

```bash
DistortionPlugin/
├── CMakeLists.txt
├── Source/
│   ├── PluginProcessor.*
│   ├── PluginEditor.*
├── JUCE/                 # submodule
├── build-ninja/          # Ninja build output
```


