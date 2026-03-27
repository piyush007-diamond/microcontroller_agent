import serial
import time
import matplotlib.pyplot as plt
import matplotlib.animation as animation
import re
import signal
import sys

# Configuration
PORT = 'COM5'
BAUD = 115200
MAX_POINTS = 100 # How many points to show on the X axis at once

# Initialize Serial
try:
    ser = serial.Serial(PORT, BAUD, timeout=1)
except Exception as e:
    print(f"Error opening port {PORT}: {e}")
    sys.exit(1)

# Clear incoming buffer
for _ in range(5):
    ser.readline()

# Data arrays
times = []
currents = []

# Regex to extract current
pattern = re.compile(r"Current:\s*([-\d\.]+)\s*A")

# Setup Figure
fig, ax = plt.subplots(figsize=(10, 5))
line, = ax.plot([], [], lw=2, color='red', label='RMS Current (A)')
ax.set_title('Real-Time AC Current Measurement')
ax.set_xlabel('Time (s)')
ax.set_ylabel('Current (A)')
ax.grid(True)
ax.legend()
ax.set_ylim(-0.2, 5.0) # Adjust this if your current goes higher

start_time = time.time()

def update(frame):
    # Read all available lines from serial
    while ser.in_waiting > 0:
        try:
            raw_line = ser.readline().decode('utf-8', errors='ignore').strip()
            match = pattern.search(raw_line)
            if match:
                current = float(match.group(1))
                
                times.append(time.time() - start_time)
                currents.append(current)
                
                # Keep only the last MAX_POINTS
                if len(times) > MAX_POINTS:
                    times.pop(0)
                    currents.pop(0)
                    
                # Print real-time value to the console
                sys.stdout.write(f"\rReal-Time Current: {current:.3f} A   ")
                sys.stdout.flush()
        except Exception:
            pass

    # Update plot data
    if len(times) > 0:
        line.set_data(times, currents)
        
        # Auto-adjust X axis to scroll
        ax.set_xlim(times[0], times[-1] + 1)
        
        # Auto-adjust Y axis if current spikes
        max_c = max(currents)
        if max_c > ax.get_ylim()[1] * 0.9:
            ax.set_ylim(-0.2, max_c * 1.5)
            
    return line,

def handle_close(evt):
    print("Closing serial port...")
    ser.close()
    sys.exit(0)

fig.canvas.mpl_connect('close_event', handle_close)

# Start animation
print("Starting real-time plot. Close the window to stop.")
ani = animation.FuncAnimation(fig, update, interval=100, blit=False, cache_frame_data=False)

plt.tight_layout()
plt.show()
