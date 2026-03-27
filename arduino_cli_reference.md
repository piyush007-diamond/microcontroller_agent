# Skill: Arduino CLI Reference

## Description
A comprehensive guide and reference for using the Arduino CLI to manage boards, cores, libraries, and sketches. This serves as a knowledge base to avoid hallucinations and ensure correct command usage.

## Resources
- **Official Documentation**: [https://docs.arduino.cc/arduino-cli/](https://docs.arduino.cc/arduino-cli/)
- **Installation Guide**: [https://docs.arduino.cc/arduino-cli/installation](https://docs.arduino.cc/arduino-cli/installation)
- **Configuration Guide**: [https://docs.arduino.cc/arduino-cli/configuration](https://docs.arduino.cc/arduino-cli/configuration)
- **Command Reference**: [https://docs.arduino.cc/arduino-cli/commands/arduino-cli](https://docs.arduino.cc/arduino-cli/commands/arduino-cli)

## Configuration
The CLI can be configured via `arduino-cli.yaml`.
- **Initialize Config**: `arduino-cli config init` (Creates default config file)
- **Dump Config**: `arduino-cli config dump` (Shows current configuration)
- **Common Config Locations**:
    - Windows: `%LOCALAPPDATA%\Arduino15\arduino-cli.yaml`
    - Linux: `~/.arduino15/arduino-cli.yaml`
    - macOS: `~/Library/Arduino15/arduino-cli.yaml`

## Core Management (Platforms)
Manage board platforms (cores) like `arduino:avr`, `arduino:samd`, `esp32:esp32`.
- **Update Index**: `arduino-cli core update-index` (Run this first!)
- **Search Core**: `arduino-cli core search <search_term>` (e.g., `arduino-cli core search esp32`)
- **Install Core**: `arduino-cli core install <core_id>` (e.g., `arduino-cli core install arduino:avr`)
- **List Installed Cores**: `arduino-cli core list`
- **Upgrade Cores**: `arduino-cli core upgrade`

## Board Management
Detect and identify connected boards.
- **List Connected Boards**: `arduino-cli board list` (Shows ports and FQBN if detected)
- **List All Known Boards**: `arduino-cli board listall` (Helps find the FQBN for a specific board)
- **Get Board Details**: `arduino-cli board details -b <FQBN>` (Shows configuration options)
    - Example: `arduino-cli board details -b arduino:avr:nano`

## Library Management
Manage Arduino libraries.
- **Search Library**: `arduino-cli lib search <library_name>`
- **Install Library**: `arduino-cli lib install "<library_name>"` (Use quotes for names with spaces)
- **List Installed Libraries**: `arduino-cli lib list`
- **Upgrade Libraries**: `arduino-cli lib upgrade`

## Sketch Operations
Create, compile, and upload sketches.
- **Create New Sketch**: `arduino-cli sketch new <SketchName>` (Creates a folder with `.ino` file)
- **Compile Sketch**:
    ```bash
    arduino-cli compile --fqbn <FQBN> <SketchPath>
    ```
    - Example: `arduino-cli compile --fqbn arduino:avr:uno MySketch`
    - **Tip**: Add `--export-binaries` to save the compiled `.hex`/`.bin` file in the sketch folder.
- **Upload Sketch**:
    ```bash
    arduino-cli upload -p <Port> --fqbn <FQBN> <SketchPath>
    ```
    - Example: `arduino-cli upload -p COM3 --fqbn arduino:avr:uno MySketch`

## Common Workflow Example
1.  **Update Index**: `arduino-cli core update-index`
2.  **Find Board FQBN**: `arduino-cli board list` (if connected) or `arduino-cli board listall uno`
3.  **Install Core**: `arduino-cli core install arduino:avr`
4.  **Create Sketch**: `arduino-cli sketch new BlinkProject`
5.  **Compile**: `arduino-cli compile --fqbn arduino:avr:uno BlinkProject`
6.  **Upload**: `arduino-cli upload -p COM3 --fqbn arduino:avr:uno BlinkProject`

## Important Flags
- `--additional-urls`: Use for 3rd party cores (ESP32, ESP8266).
    - Example: `arduino-cli core update-index --additional-urls https://dl.espressif.com/dl/package_esp32_index.json`
- `--verbose` or `-v`: Enable detailed logging for debugging.
- `--format json`: Output data in JSON for parsing (useful for scripts).

## Hallucination Stoppers / Gotchas
- **FQBN is Key**: Almost every command needs the correct Fully Qualified Board Name (FQBN). Always verify it with `board list` or `board listall`.
- **Port Detection**: Sometimes `board list` shows the port but "Unknown" board. You must manually specify the FQBN in compile/upload commands.
- **Library Names**: Start with `lib search` to get the *exact* library name for installation.
