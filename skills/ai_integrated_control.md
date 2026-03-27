# Skill: AI-Integrated Hardware Control

## Description
This skill enables the AI Assistant to act as an autonomous controller for ESP32 hardware. It uses a Python-based bridge to fetch JSON data from the board and execute commands based on interpreted logic.

## Context & History
Achieved when the user wanted to add an "AI brain" to their ESP32. Since no physical LDR was available, we simulated sensor data on the ESP32 and created a closed-loop system where the AI polls, reasons, and acts.

## Technical Details
- **Architecture**: ESP32 (Server) <-> Python (Bridge) <-> AI Assistant (Controller).
- **Endpoint**: `http://<IP>/json` returns `{"led_status": "...", "light_level": ...}`.
- **Logic**: Defined in `directives/ai_hardware_control.md`.

## Steps to Execute
1.  **Read**: `python execution/esp32_bridge.py get`.
2.  **Reason**: Use the AI model to compare values against thresholds.
3.  **Act**: `python execution/esp32_bridge.py ON/OFF`.

## Pitfalls
- **IP Changes**: Ensure the `ESP32_IP` in `execution/esp32_bridge.py` matches the current DHCP IP of the board.
- **Latency**: HTTP requests over Wi-Fi have a slight delay; ensure the bridge includes time-outs.
