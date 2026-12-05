# Simple-Gain

A simple gain control audio plugin built with **C++** and the **JUCE Framework**.

## Features

- Adjustable audio gain
- Rotary gain knob with a custom modern design
- Real-time parameter control
- Dark user interface with cyan/mint visual accents
- VST3 and Standalone build targets

## Built With

- C++20
- JUCE Framework
- CMake
- Visual Studio 2022 (MSVC)

## User Interface

Simple-Gain features a custom rotary knob designed for smooth and intuitive gain adjustment.

## Building from Source

### Requirements

- Windows
- Visual Studio 2022 with C++ build tools
- CMake
- Git

### Clone the Repository

```bash
git clone --recurse-submodules https://github.com/YOUR-USERNAME/Simple-Gain.git
cd Simple-Gain
```

### Configure the Project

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
└── README.md
```

## License

No license has been specified yet.
