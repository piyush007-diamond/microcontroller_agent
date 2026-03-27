# Skill: Precision AC Current Measurement (ACS712 + ESP32)

## Context
This skill enables measuring AC current using the Hall-effect ACS712 sensor (5A version) with an ESP32. It uses a **True RMS** calculation method to handle the 50Hz/60Hz waveform accurately and includes a **Voltage Divider** to safely interface the 5V sensor with the 3.3V ESP32 ADC.

## Hardware Connection
- **Port:** `COM5` (Serial USB)
- **Pins:**
    - **ACS712 VCC:** 5V (From ESP32 VIN/V5 pin)
    - **ACS712 GND:** GND
    - **ACS712 OUT:** Connected to a **Voltage Divider** (50% scale)
        - **Resistor 1 (1kΩ):** Between ACS712 OUT and ESP32 GPIO 34.
        - **Resistor 2 (1kΩ):** Between ESP32 GPIO 34 and GND.
    - **ESP32 Measurement Pin:** `GPIO 34` (ADC1_CH6)

### AC Load Connection (Series)
- **Mains Live:** To ACS712 Terminal 1.
- **ACS712 Terminal 2:** To one wire of the Load (e.g., Light Bulb).
- **Load (Other wire):** To Mains Neutral.

## Implementation (Library-Based)
This project uses the **ACS712 library by Rob Tillaart**.

### Library Setup
- **Library Name:** `ACS712`
- **Installation:** `arduino-cli lib install "ACS712"`

### Core Code
```cpp
#include "ACS712.h"
ACS712 sensor(34, 6.6, 4096, 185); // Adjusted for divider

void setup() {
  sensor.setMidPoint(2048);
  // sensor.autoMidPoint(50, 10); // Use for auto-zero
}

void loop() {
  float mA = sensor.mA_AC(50, 10);
  Serial.println(mA / 1000.0, 3);
}
```


## Calibration & Safety
- **Sensitivity:** `0.185` (185mV/A for 5A version).
- **Divider Factor:** `2.0` (Because of the 1k/1k divider).
- **Filtering:** A noise floor of `0.05A` is applied to prevent ghost readings.
- **WARNING:** AC Mains is involved. Never touch the high-voltage side while powered.

## Interlinking
- **Oscilloscope Integration:** Can be piped to `plot_serial.py` for waveform visualization.
- **Bridge Integration:** Connect to `esp32_bridge.py` for web-based monitoring.
- **Project Folder:** [ACCurrentProject](file:///c:/Users/Piyush/Downloads/microcontroller%20agent/ACCurrentProject/)
