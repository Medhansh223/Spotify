# Spotify Music Player System (C++ LLD Implementation)

A clean, modular, and header-only command-line implementation of a **Spotify-like Music Player System** in C++.

This project showcases clean Low-Level Design (LLD) principles, object-oriented patterns, and decoupled interfaces.

---

## 🚀 Features

- **Header-Only Architecture**: Fully inline header (`.hpp`) design ensuring fast compilation and clean deployment.
- **Multiple Playback Strategies**: Seamlessly swap playback models at runtime (Sequential, Random/Shuffle, or Custom Queue).
- **Flexible Audio Device Adapters**: Adapts external/third-party audio APIs (Bluetooth, Wired Speaker, Headphones) to a uniform interface.
- **Unified Facade**: Simplifies complex sub-system interactions (Managers, Strategies, Engine) into a single, clean client API.
- **Singleton Controllers**: Shared state management via thread-safe-ready, globally accessible manager singletons.

---

## 📂 Project Structure

```bash
├── main.cpp                     # Program entrypoint (orchestrates simulation)
├── MusicPlayerApplication.hpp  # High-level Application client wrapper
├── MusicPlayerFacade.hpp       # Unified facade interface for the player subsystem
├── core
│   └── AudioEngine.hpp          # Audio engine driving track simulation state
├── device
│   ├── IAudioOutputDevice.hpp   # Uniform audio device interface
│   ├── BluetoothSpeakerAdapter.hpp # Adapter for Bluetooth Speaker API
│   ├── HeadphonesAdapter.hpp    # Adapter for Headphones API
│   └── WiredSpeakerAdapter.hpp  # Adapter for Wired Speaker API
├── enums
│   ├── DeviceType.hpp           # Enum representing audio device types
│   └── PlayStrategyType.hpp     # Enum representing play queue types
├── external
│   ├── BluetoothSpeakerAPI.hpp  # Simulated external Bluetooth Speaker API
│   ├── HeadphonesAPI.hpp        # Simulated external Headphones API
│   └── WiredSpeakerAPI.hpp      # Simulated external Wired Speaker API
├── factories
│   └── DeviceFactory.hpp        # Factory for instantiating output devices
├── managers
│   ├── DeviceManager.hpp        # Manages currently active audio device
│   ├── PlaylistManager.hpp      # Manages creation and retrieval of playlists
│   └── StrategyManager.hpp      # Manages selection of playback strategies
├── models
│   ├── Playlist.hpp             # Class managing collections of songs
│   └── Song.hpp                 # Immutable data model representing a song
└── strategies
    ├── PlayStrategy.hpp         # Abstract base class for playback ordering
    ├── SequentialPlayStrategy.hpp # Straight-sequence queue strategy
    ├── RandomPlayStrategy.hpp   # Random/Shuffle queue strategy
    └── CustomQueueStrategy.hpp   # Dynamic custom queue strategy
```

---

## 🛠️ Compilation & Execution

Compile the source code using any C++17 compliant compiler:

```bash
# Compile the application
clang++ -std=c++17 main.cpp -o Spotify

# Run the Spotify application
./Spotify
```

---

## 📐 Design & Architecture

The system utilizes several software design patterns:

### 1. Strategy Pattern
Decouples song playback order computation from the application context, allowing dynamic strategy switching at runtime:
* **[`PlayStrategy`](file:///Users/medhansh/Desktop/Spotify/strategies/PlayStrategy.hpp)**: Abstract interface for playlist queue traversal.
* **[`SequentialPlayStrategy`](file:///Users/medhansh/Desktop/Spotify/strategies/SequentialPlayStrategy.hpp)**: Standard sequential navigation (forward and backward).
* **[`RandomPlayStrategy`](file:///Users/medhansh/Desktop/Spotify/strategies/RandomPlayStrategy.hpp)**: Shuffles playlist tracks dynamically.
* **[`CustomQueueStrategy`](file:///Users/medhansh/Desktop/Spotify/strategies/CustomQueueStrategy.hpp)**: Supports custom tracks queue sequencing (`enqueueNext`).

### 2. Adapter Pattern
Wraps incompatible external APIs to allow uniform polymorphic usage:
* **[`IAudioOutputDevice`](file:///Users/medhansh/Desktop/Spotify/device/IAudioOutputDevice.hpp)**: Common target interface.
* **[`BluetoothSpeakerAdapter`](file:///Users/medhansh/Desktop/Spotify/device/BluetoothSpeakerAdapter.hpp)**, **[`HeadphonesAdapter`](file:///Users/medhansh/Desktop/Spotify/device/HeadphonesAdapter.hpp)**, and **[`WiredSpeakerAdapter`](file:///Users/medhansh/Desktop/Spotify/device/WiredSpeakerAdapter.hpp)** adapt simulated vendor APIs (`BluetoothSpeakerAPI`, `HeadphonesAPI`, `WiredSpeakerAPI`) into the target interface.

### 3. Factory Pattern
Centralizes object creation details:
* **[`DeviceFactory`](file:///Users/medhansh/Desktop/Spotify/factories/DeviceFactory.hpp)**: Instantiates the appropriate `IAudioOutputDevice` implementation based on the selected [`DeviceType`](file:///Users/medhansh/Desktop/Spotify/enums/DeviceType.hpp).

### 4. Facade Pattern
* **[`MusicPlayerFacade`](file:///Users/medhansh/Desktop/Spotify/MusicPlayerFacade.hpp)**: Coordinates audio playing engines, active output devices, playlists, and traversal strategies under one interface, shielding the application from the underlying subsystems' complexity.

### 5. Singleton Pattern
Ensures single points of coordination across manager classes:
* **`MusicPlayerApplication`**, **`MusicPlayerFacade`**, **`DeviceManager`**, **`PlaylistManager`**, and **`StrategyManager`** use global access singletons via static `getInstance()` methods.
