/****************************************************************************
*
* Copyright © 2017-2019 STMicroelectronics - All Rights Reserved
*
* This software is licensed under SLA0098 terms that can be found in the
* DM00779817_1_0.pdf file in the licenses directory of this software product.
* 
* THIS SOFTWARE IS DISTRIBUTED "AS IS," AND ALL WARRANTIES ARE DISCLAIMED, 
* INCLUDING MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
*
*****************************************************************************/

#ifndef _BOARD_H_
#define _BOARD_H_

#include "pal.h"

/*
 * Setup for a generic SPC58ECxx board.
 */

/*
 * Board identifiers.
 */
#define BOARD_SPC58EC80E5_DISCOVERY
#define BOARD_NAME                  "STMicroelectronics SPC58EC80E5 Discovery"

/*
 * Support macros.
 */
#define MSCR_IO_INDEX(port, pin)    (((port) * 16U) + (pin))

/*
 * I/O definitions.
 */
#define PIN_RXD_4                   0U
#define LIN0_RXD                    10U
#define PF_LED3                     10U
#define PF_LED1                     8U
#define PF_LED2                     9U
#define LIN0_TXD                    15U

/*
 * PORT definitions.
 */
#define PORT_PIN_RXD_4              PORT_A
#define PORT_LIN0_RXD               PORT_E
#define PORT_PF_LED3                PORT_F
#define PORT_PF_LED1                PORT_F
#define PORT_PF_LED2                PORT_F
#define PORT_LIN0_TXD               PORT_G

/*
 * MSCR_IO definitions.
 */
#define MSCR_IO_PIN_RXD_4           MSCR_IO_INDEX(PORT_PIN_RXD_4, PIN_RXD_4)
#define MSCR_IO_LIN0_RXD            MSCR_IO_INDEX(PORT_LIN0_RXD, LIN0_RXD)
#define MSCR_IO_PF_LED3             MSCR_IO_INDEX(PORT_PF_LED3, PF_LED3)
#define MSCR_IO_PF_LED1             MSCR_IO_INDEX(PORT_PF_LED1, PF_LED1)
#define MSCR_IO_PF_LED2             MSCR_IO_INDEX(PORT_PF_LED2, PF_LED2)
#define MSCR_IO_LIN0_TXD            MSCR_IO_INDEX(PORT_LIN0_TXD, LIN0_TXD)

/*
 * MSCR_MUX definitions.
 */
#define MSCR_MUX_PIN_RXD_4          340U
#define MSCR_MUX_LIN0_RXD           336U

#if !defined(_FROM_ASM_)
#ifdef __cplusplus
extern "C" {
#endif
  void boardInit(void);
#ifdef __cplusplus
}
#endif
#endif /* _FROM_ASM_ */

#endif /* _BOARD_H_ */
