# Directive: AI Hardware Control

## Goal
Enable the AI Assistant to autonomously manage ESP32 hardware states based on sensor data.

## Process
1.  **Read State**: Always start by checking the current hardware state via the bridge.
    *   Command: `python execution/esp32_bridge.py get`
2.  **Reasoning**: Analyze the `light_level` value.
    *   **Thresholds**:
        *   `light_level` < 500: **ActionRequired** -> Toggle ON (if currently OFF).
        *   `light_level` > 1000: **ActionRequired** -> Toggle OFF (if currently ON).
3.  **Action**: If action is required, execute the toggle command.
    *   Command: `python execution/esp32_bridge.py ON` or `python execution/esp32_bridge.py OFF`
4.  **Verification**: Re-read the state to confirm the action was successful.

## Edge Cases
- **Connection Failed**: If the bridge fails, inform the user to check the Wi-Fi bond/hotspot.
- **Flapping**: If the light level is oscillating near the threshold, wait for a more significant change before toggling again.
