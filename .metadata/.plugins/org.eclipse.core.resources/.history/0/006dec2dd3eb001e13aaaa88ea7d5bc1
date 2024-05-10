/****************************************************************************
*
* Copyright © 2015-2019 STMicroelectronics - All Rights Reserved
*
* This software is licensed under SLA0098 terms that can be found in the
* DM00779817_1_0.pdf file in the licenses directory of this software product.
* 
* THIS SOFTWARE IS DISTRIBUTED "AS IS," AND ALL WARRANTIES ARE DISCLAIMED, 
* INCLUDING MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
*
*****************************************************************************/

/* Inclusion of the main header files of all the imported components in the
   order specified in the application wizard. The file is generated
   automatically.*/
#include "components.h"

/*
 * Application entry point.
 */
int main(void) {

	char message[]= "<50,50>";
  /* Initialization of all the imported components in the order specified in
     the application wizard. The function is generated automatically.*/
  componentsInit();

  /* Enable Interrupts */
  irqIsrEnable();

  // Create an instance of SerialConfig struct
  static SerialConfig serial_config = {
		  38400U, //Baud rate
          SD_MODE_8BITS_PARITY_NONE,
          SPC5_LIN_API_MODE_ASYNCHRONOUS,
		  NULL,
		  NULL,
		  FALSE,
		  NULL,
		  0,
		  NULL
  };

  /* Start Serial Driver */
  sd_lld_start(&SD1, &serial_config);

  /* Application main loop.*/
  for ( ; ; ) {
    if (sd_lld_write(&SD1, message, (uint16_t)(sizeof(message)/sizeof(message[0]))) == SERIAL_MSG_OK) {
      pal_lld_togglepad(PORT_F, PF_LED1);
      osalThreadDelayMilliseconds(500);
      pal_lld_togglepad(PORT_F, PF_LED2);
      osalThreadDelayMilliseconds(500);
      pal_lld_togglepad(PORT_F, PF_LED3);
      osalThreadDelayMilliseconds(500);
      pal_lld_togglepad(PORT_F, PF_LED1);
      pal_lld_togglepad(PORT_F, PF_LED2);
      pal_lld_togglepad(PORT_F, PF_LED3);
      osalThreadDelayMilliseconds(500);
    }
  }
}
