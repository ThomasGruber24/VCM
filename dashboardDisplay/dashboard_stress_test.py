import serial
import time


def receive_data(ser) -> str:
    '''
    Reads data from the serial port and returns it as a string.
    Args:   
        ser (serial.Serial): The serial port object.
    Returns:
        str: The data received from the serial port.
    '''
    try: 
        # Read data from serial port
        data = ser.readline().decode('utf-8')
        print("Received:", data.strip())
        return data.strip()
    except UnicodeDecodeError:
        print("Error decoding data")
        return "Error"

def send_data(ser, data):
    '''
    Sends data to the serial port.
    Args:
        ser (serial.Serial): The Serial Port object.
        data (str): The data to be sent.
    '''
    # Send data
    ser.write(data.encode())
    print("Sent:", data)

# Open serial port
ser = serial.Serial(port='COM13', baudrate=9600, timeout=0)
print('Waiting for serial port open')
time.sleep(3)  # Wait for serial port to open
print('Serial port opened')

# Loop through battery and speed ranges
try:
    for battery in range(101):
        for speed in range(121):
            # Create data string
            data = f"<{battery},{speed}>"
            print("Received:", receive_data(ser))
            # print("Received:", receive_data(ser))

            # Send data
            send_data(ser, data)
            
            # Wait for a short period of time to simulate "rapid" sending
            time.sleep(0.1)
            
            # Receive data
            # print("Received:", receive_data(ser))
            # print("Received:", receive_data(ser))


except KeyboardInterrupt:
    print('Closed Early')
    pass

# Close serial port
ser.close()
print('Serial port closed')
