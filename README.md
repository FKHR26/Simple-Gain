# Simple-Gain

A simple gain control audio plugin built with **C++20** and the **JUCE Framework**.

## Features

- Adjustable audio gain (0–10x)
- Custom-designed modern rotary knob
- Real-time gain parameter control
- Dark interface with cyan/mint visual accents
- VST3 and Standalone formats

## Preview

<img width="269" height="224" alt="Screenshot 2026-12-05 184328" src="https://github.com/user-attachments/assets/b41dfd1c-defc-440e-9063-b4778509b072" />

## Built With

- C++20
- [JUCE Framework](https://juce.com/)
- CMake
- Visual Studio 2022 (MSVC)

## Requirements

- Windows
- Visual Studio 2022 with C++ build tools
- CMake
- Git

## Getting Started

### Clone the Repository

```bash
git clone --recurse-submodules https://github.com/YOUR-USERNAME/Simple-Gain.git
cd Simple-Gain
```

### Configure

```bash
cmake -S . -B build-vst3
```

### Build

```bash
cmake --build build-vst3 --config Release --parallel
```

## Project Structure

```text
Simple-Gain/
├── Source/
│   ├── PluginProcessor.cpp
│   ├── PluginProcessor.h
│   ├── PluginEditor.cpp
│   └── PluginEditor.h
├── JUCE/
├── CMakeLists.txt
├── .gitmodules
├── .gitignore
├── LICENSE
└── README.md
```

## Author

**FKHR26**

Created as a personal audio plugin development project.

## Attribution

If you use or redistribute this project, you must retain the original copyright notice and MIT licence text.

Please preserve the original author attribution when distributing copies or substantial portions of this software.

## Licence

This project is licensed under the **MIT License**.

See the [LICENSE](LICENSE) file for details.

---

Copyright (c) 2026 FKHR26
