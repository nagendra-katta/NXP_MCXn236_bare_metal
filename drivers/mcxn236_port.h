/*
 * nxp_mcxn236_gpio.h
 *
 *  Created on: Dec 8, 2026
 *      Author: nagen
 */

#ifndef NXP_MCXN236_GPIO_H_
#define NXP_MCXN236_GPIO_H_

#include "mcxn236.h"

typedef struct {
	uint8_t PORT_PinNumber;			 /* 0 .. 31 */
	uint8_t PORT_PinMux;			 /* PORT_MUX_ALT0_GPIO .. PORT_MUX_ALT15 */
	uint8_t PORT_PullConfig;         /* PORT_PULL_DISABLE / DOWN / UP_WEAK / UP_STRONG */
	uint8_t PORT_PullValue	;        /* Pull value select */
	uint8_t PORT_PinOPType;          /* PORT_OPTYPE_PUSHPULL / OPENDRAIN */
	uint8_t PORT_SlewRate;           /* PORT_SLEW_FAST / SLOW */
	uint8_t PORT_DriveStrength;      /* PORT_DRIVE_NORMAL / HIGH */
	uint8_t PORT_PassiveFilter;      /* PORT_FILTER_DISABLE / ENABLE */
	uint8_t PORT_InputBuffer;        /* PORT_INBUF_AUTO / ENABLE / DISABLE */
	uint8_t PORT_InvertInput;        /* PORT_INVERT_DISABLE / ENABLE */
	uint8_t PORT_LockRegister;
}PORT_PinConfig_t;

typedef struct {
	PORT_RegDef_t	*pPORTx;
	PORT_PinConfig_t PORT_PinConfig_t;
} PORT_Handle_t;


void PORT_PeripClkControl(PORT_RegDef_t *pPORTx, uint8_t EnorDi);
void PORT_Init(PORT_Handle_t *pPORTHandle);


#define PORT_PIN_MUX_ALT0	 0


#endif /* NXP_MCXN236_GPIO_H_ */
