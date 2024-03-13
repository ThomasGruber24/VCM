This application shows how to the use the PAL and SERIAL driver. It writes
"Hello World!" on serial port and toggle the LED_1, LED_2 and LED_3 leds.

In order to receive from serial, please set the baud rate of the COM port on 
your PC to 38400 and do the follow connection:

- with RS232 board, connect pin GND, 5V, D1 (SCI_0 TXD) and A10 (SCI_0 RXD)
  from Discovery board to RS232 board.
- without RS232 board, connect pin TX2 (SCI_0 TXD) and RX2 (SCI_0 RXD) from
  Discovery board to RS232 to USB cable converter.
  
To note the test application is configured to use SCI0_TXD on linflex0.