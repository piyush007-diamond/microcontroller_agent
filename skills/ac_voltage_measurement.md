# Skill: Precision AC Voltage Measurement (ZMPT101B + ESP32)

## Context
This skill was developed to solve the "clipping" and "instability" issues common with ZMPT101B sensors on the ESP32 (3.3V ADC). We moved from a standard library to a **Robust Manual RMS** calculation to handle low-impedance voltage dividers and prevent integer overflows.

## Hardware Connection
- **Port:** `COM5` (Serial USB)
- **Pins:**
    - **VCC:** 5V (From ESP32 5V pin)
    - **GND:** GND
    - **OUT (ZMPT):** Connected to a **Voltage Divider** (50% scale)
        - Resistor 1 (330Ω): Between ZMPT OUT and ESP32 Pin 35.
        - Resistor 2 (330Ω): Between ESP32 Pin 35 and GND.
    - **ESP32 Measurement Pin:** `GPIO 35` (ADC1_CH7)

## Core Code Implementation
The key to stability is sampling for exactly **10 cycles (200ms at 50Hz)** and using a dynamic offset subtraction.

```cpp
float calculateRMS() {
  double sumSquare = 0;
  double sumRaw = 0;
  long n = 0;
  
  unsigned long start = millis();
  while (millis() - start < 200) { // 10 cycles
    int raw = analogRead(sensorPin);
    sumSquare += (double)raw * raw;
    sumRaw += raw;
    n++;
  }
  
  double meanRaw = sumRaw / n; // This is the dynamic offset
  double meanSquare = (sumSquare / n) - (meanRaw * meanRaw);
  if (meanSquare < 0) meanSquare = 0;
  
  float rmsRawUnits = sqrt(meanSquare);
  return rmsRawUnits * sensitivity; // Final scaled voltage
}
```

## Calibration Constants
- **Sensitivity:** `1.77` (Calibrated for 249V Reference with 330Ω/330Ω divider).
- **ADC Settings:**
    - `analogReadResolution(12)`
    - `analogSetAttenuation(ADC_11db)` (0 - 3.3V range).

## Interlinking & Reuse
- **Wi-Fi Integration:** Reuse `WiFi.h` and `WiFiServer` logic from `WifiWebServer`.
- **JSON Automation:** Connects to `esp32_bridge.py` via the `/voltage` endpoint.
- **Hardware Precedence:** Use this 50% divider technique whenever connecting 5V sensors to ESP32 ADC pins to avoid "Clipping Notifications."

## How I Did It
1.  Identified clipping at 5V output.
2.  Built a 50% voltage divider using two 330Ω resistors (measured ~326Ω).
3.  Isolated the ESP32 (bare board) to fix "Write Timeout" upload errors.
4.  Wrote a custom RMS function using `double` math to prevent the standard library's `uint32_t` overflow.
5.  Fine-tuned the multiplier from `1.51` to `1.77` to match the multimeter reference.
