/****************************************************************************
*
*
*****************************************************************************/

/* Inclusion of the main header files of all the imported components in the
 order specified in the application wizard. The file is generated
 automatically.*/
#include "components.h"
#include "can_lld_cfg.h"
#include <stdint.h>

static uint32_t counter;

// Receive Data from the inverter
typedef struct {
    uint32_t erpm;             // Electrical RPM
    int16_t dutyCycle;         // Controller duty cycle
    int16_t inputVoltage;      // Input voltage
} GeneralData1Message;

typedef struct {
    int16_t acCurrent;         // AC current
    int16_t dcCurrent;         // DC current
    uint32_t reserved;         // Reserved field
} GeneralData2Message;

/* mcanconf is configured to use also CANFD operation
 * uncommenting following define will allow test application
 * to send and recevie CANFD frames on  MCAN SUB  0 CAN 1*/
#define USE_CANFD

/* comment this define and remove the callback field
 * in the configurator if you want to use the can_lld_receive
 * instead of the read callback routines
 */
#define USE_READ_CALLBACK

/* Use this define and remove the callback field
 * in the configurator if you want to use the can_lld_receive
 * instead of the read callback routines
 */
#define USE_READ_FUNCTION

/**
 * MCAN Error callbacks
 *
 * canp      pointer to the @p CAN Driver object triggering the error
 * psr       Protocol Status Register logging  the error
 *
 * If error callback is defined , this function will be called when following errors occur:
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
 *
 *  MCAN_ERROR_MASK defined in platform.h contains bit map for these errors. refer to RM
 *  if you want to change errors trapped.
 */
void mcanconf_errorcb(CANDriver *canp, uint32_t psr){
  (void)canp;
  (void)psr;
}

void mcanconf_rxreceive(uint32_t msgbuf, CANRxFrame crfp) {
    if (crfp.ID == 0x20U) {
        GeneralData1Message* data = (GeneralData1Message*)crfp.data8;
        // Process General Data 1 message
        // Example: Use data->erpm, data->dutyCycle, data->inputVoltage
        if (data->erpm > 1000) {
        	pal_lld_togglepad(PORT_F, PF_LED2);
        } else {
        	pal_lld_togglepad(PORT_F, PF_LED2);
        }
    } else if (crfp.ID == 0x21U) {
        GeneralData2Message* data = (GeneralData2Message*)crfp.data8;
        // Process General Data 2 message
        // Example: Use data->acCurrent, data->dcCurrent, data->reserved
        if (data->acCurrent > 500) {
        	pal_lld_togglepad(PORT_F, PF_LED1);
        } else {
        	pal_lld_togglepad(PORT_F, PF_LED1);
        }
    }

    // Add more cases for other message IDs if needed

    (void)msgbuf;
}

/*
 * Application entry point.
 */
int main(void) {

  CANTxFrame txf;
  uint32_t returnvalue;

  /* Initialization of all the imported components in the order specified in
   the application wizard. The function is generated automatically.*/
  componentsInit();

  /* Enable Interrupts */
  irqIsrEnable();

  can_lld_start(&CAND1, &can_config_mcanconf); /*MCAN SUB  0 CAN 1*/
//  can_lld_start(&CAND7, &can_config_mcanconf1); /*MCAN SUB  1 CAN 1*/

  /* prepare frame to be transmitted on MCAN SUB 0 CAN 1*/
//  txf.TYPE = CAN_ID_STD;
//  txf.ID = 0x7f0U;
//  txf.DLC = 8U;
//  txf.data32[0] = 0xDDEEFFAAUL;
//#ifdef  USE_CANFD
//  txf.OPERATION = CAN_OP_CANFD;
//#endif
//
//  /* prepare frame to be transmitted on MCAN SUB 1 CAN 1*/
//  txf1.TYPE = CAN_ID_XTD;
//  txf1.ID = 0x8901234;
//  txf1.DLC = 8U;
//  txf1.data32[0] = 0xAABBCCDDUL;

  counter = 0UL;

  uint8_t message[]= "<50,50>\n";
  /* Initialization of all the imported components in the order specified in
     the application wizard. The function is generated automatically.*/
  componentsInit();

  /* Enable Interrupts */
  irqIsrEnable();

  /* Start Serial Driver */
  sd_lld_start(&SD1,NULL);

  /* Application main loop.*/
  for (;;) {


	  if (sd_lld_write(&SD1, message, (uint16_t)(sizeof(message)/sizeof(message[0]))) == SERIAL_MSG_OK) {
		  pal_lld_togglepad(PORT_F, PF_LED1);
		  osalThreadDelayMilliseconds(500);
		  pal_lld_togglepad(PORT_F, PF_LED2);
		  osalThreadDelayMilliseconds(500);
//		  pal_lld_togglepad(PORT_F, PF_LED3);
		  osalThreadDelayMilliseconds(500);
		  pal_lld_togglepad(PORT_F, PF_LED1);
		  pal_lld_togglepad(PORT_F, PF_LED2);
//		  pal_lld_togglepad(PORT_F, PF_LED3);
		  osalThreadDelayMilliseconds(500);
	  }
//    txf.data32[1] = counter;
//    txf1.data32[1] = counter;

    returnvalue = can_lld_transmit(&CAND1, CAN_ANY_TXBUFFER, &txf);
    osalThreadDelayMilliseconds(1);
    if (returnvalue != CAN_MSG_OK) {
      for (;;) {

      }
    }
//    returnvalue = can_lld_transmit(&CAND7, CAN_ANY_TXBUFFER, &txf1);
//    osalThreadDelayMilliseconds(1);
//    if (returnvalue != CAN_MSG_OK) {
//      for (;;) {
//
//      }
//    }

#if defined USE_READ_FUNCTION
        {
            CANRxFrame rxf;

            returnvalue = can_lld_receive(&CAND1, CAN_ANY_RXBUFFER, &rxf);
            if (returnvalue == CAN_MSG_OK) {
                mcanconf_rxreceive(0, rxf);
            }

//            returnvalue = can_lld_receive(&CAND7, CAN_ANY_RXBUFFER, &rxf);
//            if (returnvalue == CAN_MSG_OK) {
//                mcanconf_rxreceive(1, rxf);
//            }
        }
#endif

    osalThreadDelayMilliseconds(250);
    counter++;
  }
}
