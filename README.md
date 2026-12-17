# Register and Memory Pico 2

Register File and Memory Unit for a distributed emulator of RUCA-8, an 8-bit
breadboard computer.

## Overview

This project is paired with [cu_esp32](https://github.com/ompatil35234/cu_esp32),
a control unit for RUCA-8 made on an ESP32.

## Contents

- `rams/`: Contains some test rams for this project.
- `src/`: Contains the source code of the project.
- `CMakeLists.txt`: A `CMakeLists.txt` that links and configures the project.
- `shell.nix`: A `shell.nix` which sets up a nix and bash environment to
    conveniently build and flash the project.

## Build/Run

### On NixOS or with Nix

Open a new nix shell with the command
```bash
nix-shell
```
This should set up the project and its dependencies. Run
```bash
mkdir build
cd build
cmake ..
cd ..
```
to set up this project. You must run this every time the file structure changes.

You can use
```bash
build && flash
```
to build the project and flash it onto the pico 2.

### On Linux (non-Nix)

Install the toolchain. This includes gcc-arm-none-eabi and picotool.

Clone the Pico SDK version 2.1.0 into `~/pico-sdk` or any other folder.

You may need to set these environment variables to get cmake to recognize the
compiler.
```bash
export PICO_SDK_PATH=$HOME/pico-sdk
export PICO_BOARD=pico2
export PICO_SDK_FETCH_FROM_GIT=OFF
export PICO_COMPILER=pico_arm_cortex_m33_gcc
```

In this project, to build the project, you can run
```bash
mkdir build
cd build
cmake ..
cd ..
```
You must run this every time the file structure changes.

To build the project, use
```bash
make -C build
```
Finally, load the program with
```bash
sudo -E picotool load -f -x build/hello_world.elf
```

### On Windows

The simplest path is to use the official
[Raspberry Pi Pico VS Code extension](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico),
which bundles CMake, the ARM cross-compiler, and the Pico SDK.

## License

The MIT License (MIT)
Copyright © 2026 Om Patil


