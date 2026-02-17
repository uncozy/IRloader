# IR Loader Plugin

A simple and effective Impulse Response (IR) loader built with JUCE and C++.

## Features
- Load any `.wav` or `.ir` impulse response file.
- Input and Output gain controls (-60dB to +12dB).
- Global Dry/Wet Mix control.
- Real-time zero-latency convolution using JUCE DSP.
- State saving (parameters and IR file path).

## Requirements
- **JUCE Framework** (6.0 or later)
- **CMake** (3.15 or later)
- A DAW that supports **Audio Unit (AU)** or **Standalone** mode on macOS.

## Building from Source
1. Clone the repository.
2. Ensure you have JUCE installed.
3. Update the JUCE path in `CMakeLists.txt` if necessary.
4. Run the following commands:
   ```bash
   mkdir build
   cd build
   cmake ..
   cmake --build .
   ```

## License
MIT
