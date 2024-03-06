This application demonstrates how to send and receive can message using MCAN.

Two CAN configured:
- MCAN subsystem 0 CAN 1 also configured to support CANFD operation
- MCAN subsystem 1 CAN 1

Using loopback features, each time a message is received in the configured RX buffer 
a led is toggled (one for MCAN0_1 and one for MCAN1_1)

Read could be performed in two ways:
- using can_lld_read function
- using callback function defined in each configuration created

By default the app uses callbacks. if you want to use read function instead
 - comment #define USE_READ_CALLBACK 
 - uncomment #define USE_READ_FUNCTION
 - remove rx buffer callbacks and disable interrupts in both configurations (mcanconf and mcanconf1)
 
 If you want to test CANFD operation on MCAN Sub 0 CAN 1 please uncommment define USE_CANFD in main.c 
 
 For mcanconf, an error callback is defined. It will be called when one of the following error occurs:
 *  - WDI:  Watchdog Interrupt
 *  - BO:   BusOff
 *  - EW:   Warning Status
 *  - EP:   Error Passive
 *  - ELO:  Error Logging Overflow
 *  - BEU:  Bit Error Uncorrected
 *  - BEC:  Bit Error Corrected
 *  - TOO:  Timeout
 *  - ARA:  Access to reserved address
 *  - PED:  Protocol Error In Data Phase
 *  - PEA:  Protocol error in Arbitration Phase
 *  - MRAF: Message RAM access Failure
 
 MCAN_ERROR_MASK defined in platform.h contains bit map for these errors. refer to RM if you want to change errors trapped.
 
 if you want to use physical CAN BUS please:
 - set Loopback field to "No_Loopback" in mcanconf and/or mcanconf1
 - on discovery connect to CAN1 DB9 for MCAN0_1
 - On discovery connect to CAN4 DB9 for MCAN1_1