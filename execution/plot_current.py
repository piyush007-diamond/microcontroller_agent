import serial
import time
import matplotlib.pyplot as plt
import re
import matplotlib

matplotlib.use('Agg') # For headless plotting

PORT = 'COM5'
BAUD = 115200
DURATION = 15 # seconds to record

def main():
    try:
        ser = serial.Serial(PORT, BAUD, timeout=1)
    except Exception as e:
        print(f"Error opening port {PORT}: {e}")
        return

    print(f"Reading from {PORT} for {DURATION} seconds... (Please toggle the load)")
    start_time = time.time()
    
    times = []
    currents = []
    
    # parse: Current: 0.759 A
    pattern = re.compile(r"Current:\s*([-\d\.]+)\s*A")

    # Clear incoming buffer
    for _ in range(5):
        ser.readline()

    while (time.time() - start_time) < DURATION:
        if ser.in_waiting > 0:
            try:
                line = ser.readline().decode('utf-8', errors='ignore').strip()
                match = pattern.search(line)
                if match:
                    current = float(match.group(1))
                    times.append(time.time() - start_time)
                    currents.append(current)
            except Exception:
                pass

    ser.close()
    
    if not times:
        print("No valid data received.")
        return

    print(f"Collected {len(times)} data points. Generating plot...")

    fig, ax = plt.subplots(figsize=(10, 5))
    ax.plot(times, currents, label='RMS Current (A)', color='red')
    
    ax.set_title('AC Current vs Time')
    ax.set_xlabel('Time (seconds)')
    ax.set_ylabel('Current (A)')
    
    max_c = max(currents)
    ax.set_ylim(-0.1, max_c * 1.5 if max_c > 0.5 else 1.0)
    ax.grid(True)
    ax.legend()
    
    output_path = r"C:\Users\Piyush\.gemini\antigravity\brain\fdf390b2-05a8-4d98-822c-63426df0459e\current_graph.png"
    plt.tight_layout()
    plt.savefig(output_path)
    print(f"Plot saved to {output_path}")

if __name__ == "__main__":
    main()
