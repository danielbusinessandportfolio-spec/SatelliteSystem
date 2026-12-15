# SatelliteSystem

SatelliteSystem is a small CMake-based starting point for satellite flight software.

Version 0.1 provides a portable flight-computer core, a desktop simulator, and a ground-console telemetry example. It runs without a specific satellite board so the software structure can be developed before the hardware is selected.

## Build

Requires CMake 3.20 or newer and a C++17 compiler.

    cmake -S . -B build
    cmake --build build

Run the generated satellite_simulator and ground_console executables from the build output directory.

## Project layout

- firmware/flight-computer contains the portable flight-computer logic.
- protocol contains shared telemetry and command data types.
- simulator provides fake sensor readings for desktop development.
- ground contains a simple telemetry display example.
- tools and docs contain project utilities and design notes.

## Current scope

The simulator uses generated sensor values. No real radio, sensors, actuators, or spacecraft hardware are connected. Select a target board and SDK before building deployable firmware; pass the corresponding CMake toolchain file when cross-compiling.

## Open the desktop window on Windows

After configuring CMake, build the dashboard target:

    cmake --build build --target satellite_dashboard

Then launch the generated satellite_dashboard.exe from the build output directory. The window displays simulated telemetry and lets you switch between SAFE and STANDBY. It does not connect to a radio or real satellite hardware.