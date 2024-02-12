import serial
import time

# Open serial port
ser = serial.Serial(port='COM13', baudrate=19200, timeout=0)
print('Waiting for serial port open')
time.sleep(3)  # Wait for serial port to open
print('Serial port opened')

# Loop through battery and speed ranges
try:
    for battery in range(101):
        for speed in range(121):
            # Create data string
            data = f"{battery},{speed}"
            print(f"Sending: {data}")
            # Send data
            ser.write(data.encode())
            
            # Wait for a short period of time to simulate "rapid" sending
            time.sleep(1.1)
except KeyboardInterrupt:
    print('Closed Early')
    pass

# Close serial port
ser.close()
print('Serial port closed')
