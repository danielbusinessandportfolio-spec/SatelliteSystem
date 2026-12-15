# System overview

The first version separates flight logic from board-specific code.

- The flight-computer core updates state and creates a telemetry snapshot.
- The protocol header defines data shared by the firmware, simulator, and ground tools.
- The simulator supplies fake sensor values and runs the flight-computer core on a desktop.
- The ground console demonstrates how telemetry values can be presented.

The current protocol types are in-memory C++ data structures. This version does not serialize radio packets and does not connect to hardware. The next hardware-specific step is to add a board adapter and a CMake toolchain file for the selected MCU or flight computer.
