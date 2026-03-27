## Description
This skill enables you to create a professional web dashboard on the ESP32 to control hardware over a local network.

## Context & History
Achieved when the user requested a "good looking dashboard". We pivotted from a basic text interface to a premium dark-mode UI with glassmorphism and AJAX (fetch) toggling.

## Technical Details
- **Hardware Connection**: ESP32 with an LED on GPIO 23.
- **SSID/Password**: hardcoded in the sketch (Redmi Note 13 5G / password).
- **Aesthetics**: Sleek Dark Mode, Glassmorphism cards, Responsive design.
- **Protocol**: HTTP over Port 80, with Fetch API for seamless state updates without page reloading.
- **Code Snippets**:
  ```cpp
  // Dark mode CSS embedded in sketch
  client.println("body { background: #0f172a; ... }");
  // AJAX Toggling
  client.println("fetch('/' + state).then(...)");
  ```

## Steps to Execute
1.  **Prepare Sketch**: Include `WiFi.h`, define SSID/Password, and start `WiFiServer(80)`.
2.  **Hardware**: Define the control pin (e.g., GPIO 23).
3.  **Upload & Monitor**: Upload and use Serial Monitor (115200 baud) to find the assigned IP address.
4.  **Access**: Open `http://<IP_ADDRESS>` in a browser on the same network.

## Common Pitfalls / Hallucination Stoppers
- **2.4GHz Only**: Most ESP32 boards **DO NOT** support 5GHz Wi-Fi. If connection fails indefinitely, check the router/hotspot settings for "Maximise Compatibility" or band selection.
- **Same Network**: The controlling device (phone/laptop) MUST be on the same network as the ESP32.
- **Serial Monitor Speed**: Always use `Serial.begin(115200)` and match it in your monitor tool to see the IP address.
