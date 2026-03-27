# Skill: Blink LED on ESP32

## Description
This skill enables you to create, compile, and upload a sketch to blink the built-in LED on an ESP32 development board using the Arduino CLI.

## Context & History
Originally achieved during the "Blink LED on ESP32" task. The user provided the ESP32 board manager URL and the COM port (COM5). The generic `esp32:esp32:esp32` FQBN was used, which required manually defining `LED_BUILTIN`.

## Technical Details
- **Hardware Connection**: ESP32-DevKitC V4 connected via USB to COM5. Built-in LED is on GPIO 2.
- **Code Snippets**:
  ```cpp
  #ifndef LED_BUILTIN
  #define LED_BUILTIN 2 // GPIO 2 is the built-in LED for ESP32 DevKitC
  #endif

  void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
  }

  void loop() {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(1000);
    digitalWrite(LED_BUILTIN, LOW);
    delay(1000);
  }
  ```
- **Interdependencies**: Requires `arduino-cli` installed and configured with Espressif board manager URLs. Requires `esp32:esp32` core installed.

## Steps to Execute
1.  **Configure CLI**: Ensure `board_manager.additional_urls` includes `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`.
2.  **Install Core**: Run `arduino-cli core install esp32:esp32`.
3.  **Create Sketch**: Create a `.ino` file with the code above.
4.  **Compile**: `arduino-cli compile --fqbn esp32:esp32:esp32 <SketchPath>` (Use `--verbose` if debugging).
5.  **Upload**: `arduino-cli upload -p <COM_PORT> --fqbn esp32:esp32:esp32 <SketchPath>`.

## Common Pitfalls / Hallucination Stoppers
- **LED_BUILTIN Undefined**: The generic `esp32:esp32:esp32` board definition often does NOT define `LED_BUILTIN`. **ALWAYS** define it manually (`#define LED_BUILTIN 2`) to avoid compilation errors.
- **Boot Button**: If upload fails with "exit status 2" or "Failed to connect", hold the BOOT button on the ESP32 when "Connecting..." appears.
- **Core Installation**: Installing `esp32:esp32` takes a long time and involves multiple packages. Be patient.
