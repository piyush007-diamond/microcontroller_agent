# Skill: ESP32 Oscilloscope (Capacitor Visualizer)

## Description
This skill allows the ESP32 to act as a basic oscilloscope to visualize the charging and discharging of a capacitor. It uses a GPIO pin to control the charge cycle and an ADC pin to measure the voltage.

## Hardware Configuration
- **Board**: ESP32-DevKitC V4
- **COM Port**: COM5 (Previously used for Blink tasks)
- **Charge Control Pin**: GPIO 27 (Output)
- **Measurement Pin**: GPIO 34 (ADC1_CH6)
- **Components**:
  - Resistor: 1kΩ - 10kΩ
  - Capacitor: 100μF
- **Connection**:
  - GPIO 27 -> Resistor -> Capacitor (+) -> GND
  - GPIO 34 -> Junction between Resistor and Capacitor (+)

## Core Logic (Arduino/C++)
The code toggles GPIO 27 HIGH for 2 seconds (charging) and LOW for 2 seconds (discharging). It samples the voltage on GPIO 34 every 20ms and prints it to the Serial port in a format compatible with the Serial Plotter.

```cpp
// Serial Plotter Output Format
Serial.print("Target:");
Serial.print(isCharging ? 3.3 : 0.0);
Serial.print(",");
Serial.print("Voltage:");
Serial.println(voltage);
```

## How to used
1.  Connect the RC circuit as described.
2.  Upload the `OscilloscopeProject` sketch.
3.  Open the **Serial Plotter** (115200 baud).
4.  Observe the exponential charge/discharge curves.

## Common Pitfalls / Hallucination Stoppers
- **Port Busy Error**: Ensure no other serial monitors are open. If upload fails with "PermissionError", hold the **BOOT** button while uploading.
- **ADC Range**: ESP32 ADC is 0-3.3V by default. Using `analogSetAttenuation(ADC_11db)` ensures full range.
- **Time Constant**: If the curve is too fast to see, increase the resistor value. τ = R * C.
