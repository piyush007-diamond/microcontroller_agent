import requests
import sys
import json

ESP32_IP = "10.215.20.12"

def get_status():
    """Fetches the current sensor data and LED status from the ESP32."""
    try:
        response = requests.get(f"http://{ESP32_IP}/json", timeout=5)
        if response.status_code == 200:
            return response.json()
        else:
            print(f"Error: Received status code {response.status_code}")
            return None
    except Exception as e:
        print(f"Error connecting to ESP32: {e}")
        return None

def send_command(command):
    """Sends a command (H for ON, L for OFF) to the ESP32."""
    try:
        response = requests.get(f"http://{ESP32_IP}/{command}", timeout=5)
        if response.status_code == 200:
            print(f"Successfully sent command: {command}")
            return True
        else:
            print(f"Error: Received status code {response.status_code}")
            return False
    except Exception as e:
        print(f"Error sending command: {e}")
        return False

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python esp32_bridge.py [get | ON | OFF]")
        sys.exit(1)

    cmd = sys.argv[1]
    if cmd == "get":
        status = get_status()
        if status:
            print(json.dumps(status, indent=2))
    elif cmd == "ON":
        send_command("H")
    elif cmd == "OFF":
        send_command("L")
    else:
        print(f"Unknown command: {cmd}")
