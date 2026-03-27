# Skill: Blink External LED on ESP32

## Description
This skill enables you to connect and blink an external LED using a breadboard, resistor, and jumper wires on an ESP32.

## Context & History
Created during "Blink External LED" task. The user requested a "real led blink" using external components. We used GPIO 23.

## Technical Details
- **Hardware Connection**:
    - **LED Long Leg (+)** -> **GPIO 23** (labeled D23/IO23)
    - **LED Short Leg (-)** -> **Resistor** (220Ω-1kΩ)
    - **Resistor Other End** -> **GND**
- **Code Snippets**:
  ```cpp
  #define LED_PIN 23

  void setup() {
    pinMode(LED_PIN, OUTPUT);
  }

  void loop() {
    digitalWrite(LED_PIN, HIGH);
    delay(500);
    digitalWrite(LED_PIN, LOW);
    delay(500);
  }
  ```
- **Interdependencies**: Requires standard `esp32:esp32` core.

## Steps to Execute
1.  **Wiring**: Connect LED Anode to a GPIO (e.g., 23). Cathode to Resistor. Resistor to GND.
2.  **Code**: Define the pin (`#define LED_PIN 23`). Use standard `digitalWrite`.
3.  **Upload**: Standard `arduino-cli upload`.

## Common Pitfalls / Hallucination Stoppers
- **Polarity**: LED is a diode. Anode (+) must go to the GPIO pin. Cathode (-) to Ground. If reversed, it won't light up.
- **Resistor**: Always use a current-limiting resistor (220Ω is common) to prevent burning out the LED or the GPIO pin.
- **Pin Selection**: GPIO 23 is a safe choice. Avoid strapping pins (like GPIO 0, 2, 12, 15) if possible, as they affect boot behavior.
