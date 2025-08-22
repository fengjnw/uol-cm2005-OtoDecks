# OtoDecks DJ Application

A professional DJ mixing application built with JUCE framework as part of the UoL CM2005 Object Oriented Programming coursework.

## Description

OtoDecks is a cross-platform DJ application that provides dual-deck functionality with audio mixing capabilities. Built using the JUCE audio framework, it offers a complete DJ experience with waveform visualization, tempo control, and real-time audio processing.

## Technologies Used

- **JUCE Framework** - Cross-platform audio application framework
- **C++** - Core programming language
- **CMake** - Build system
- **Audio Processing** - Real-time audio manipulation and effects

## How to Build and Run

### Prerequisites
- JUCE Framework (included in project)
- CMake 3.10 or higher
- C++17 compatible compiler
- Audio drivers for your platform

### Build Instructions

#### Using CMake
```bash
# Create build directory
mkdir build && cd build

# Configure the project
cmake ..

# Build the application
cmake --build .
```

#### Using Platform-Specific Builds
The project includes platform-specific build files:
- **macOS**: Use Xcode project in `Builds/MacOSX/`
- **Linux**: Use Makefile in `Builds/LinuxMakefile/`
- **Windows**: Use Visual Studio project in `Builds/VisualStudio2019/`

## Project Structure

```
├── CMakeLists.txt          # CMake configuration
├── OtoDecks.jucer          # JUCE project file
├── Builds/                 # Platform-specific build files
├── JuceLibraryCode/        # JUCE framework code
└── Source/                 # Application source code
    ├── Main.cpp                # Application entry point
    ├── MainComponent.h/cpp     # Main application window
    ├── DJAudioPlayer.h/cpp     # Audio playback engine
    ├── DeckGUI.h/cpp          # Deck interface components
    ├── PlaylistComponent.h/cpp # Playlist management
    └── WaveformDisplay.h/cpp   # Audio waveform visualization
```

## Features

- **Dual Deck Interface**: Professional two-deck DJ setup
- **Audio Playback**: Support for multiple audio formats
- **Waveform Display**: Real-time audio waveform visualization
- **Tempo Control**: Speed and pitch adjustment
- **Crossfader**: Smooth mixing between decks
- **Playlist Management**: Load and organize music libraries
- **Custom Controls**: Specialized sliders and buttons for DJ workflow
- **Real-time Effects**: Audio processing and effects chain

## Key Components

- **DJAudioPlayer**: Core audio engine with playback controls
- **DeckGUI**: User interface for individual decks
- **WaveformDisplay**: Visual representation of audio tracks
- **PlaylistComponent**: Music library and track selection
- **Custom Controls**: Specialized UI components (CurvedSlider, DeckButton, etc.)

## Course Information

- **Course**: CM2005 Object Oriented Programming
- **Institution**: University of London
- **Academic Year**: 2024-2021

## Learning Objectives

- Advanced C++ and object-oriented programming
- Audio programming and digital signal processing
- GUI development with JUCE framework
- Real-time application development
- Cross-platform software design

---
*This project was created as coursework for the University of London Computer Science degree program.*
