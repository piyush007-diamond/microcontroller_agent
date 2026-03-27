import serial
import time
import matplotlib.pyplot as plt
import matplotlib
import sys
import re
import os

matplotlib.use('Agg') # For headless plotting

PORT = 'COM5'
BAUD = 115200
DURATION = 5 # seconds to record

def main():
    try:
        ser = serial.Serial(PORT, BAUD, timeout=1)
    except Exception as e:
        print(f"Error opening port {PORT}: {e}")
        return

    print(f"Reading from {PORT} for {DURATION} seconds...")
    
    start_time = time.time()
    
    times = []
    targets = []
    voltages = []
    
    # regex extract: Target:0.00,Voltage:0.00
    pattern = re.compile(r"Target:([\d\.]+),Voltage:([\d\.]+)")

    # Read lines to clear buffer
    for _ in range(5):
        ser.readline()

    while (time.time() - start_time) < DURATION:
        if ser.in_waiting > 0:
            try:
                line = ser.readline().decode('utf-8').strip()
                match = pattern.search(line)
                if match:
                    target = float(match.group(1))
                    voltage = float(match.group(2))
                    
                    times.append(time.time() - start_time)
                    targets.append(target)
                    voltages.append(voltage)
            except Exception:
                pass

    ser.close()
    
    if not times:
        print("No valid data received.")
        return

    print(f"Collected {len(times)} data points. Generating plot...")

    fig, ax = plt.subplots(figsize=(10, 5))
    ax.plot(times, targets, label='Target (Charge/Discharge Signal)', color='blue', linestyle='--')
    ax.plot(times, voltages, label='Capacitor Voltage', color='red')
    
    ax.set_title('Capacitor Charge and Discharge Curve')
    ax.set_xlabel('Time (seconds)')
    ax.set_ylabel('Voltage (V)')
    ax.set_ylim(-0.2, 3.5)
    ax.grid(True)
    ax.legend()
    
    output_path = r"c:\Users\Piyush\.gemini\antigravity\brain\dafca242-724d-49a3-b13b-53f2e03a48fb\capacitor_graph.png"
    plt.tight_layout()
    plt.savefig(output_path)
    print(f"Plot saved to {output_path}")

    # Check if capacitor is working
    # A working capacitor will have a curve, so voltages will have values other than just 0.0 or 3.3.
    # Let's count intermediate values
    intermediate_count = sum(1 for v in voltages if 0.1 < v < 3.2)
    
    if intermediate_count > 10:
        print("RESULT: PASS - Capacitor is charging and discharging correctly.")
    else:
        print("RESULT: FAIL - Capacitor curve not detected. It might be disconnected or broken.")

if __name__ == "__main__":
    import matplotlib.pyplot as plt
    main()
