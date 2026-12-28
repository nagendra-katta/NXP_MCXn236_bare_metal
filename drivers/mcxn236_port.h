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
	uint8_t PORT_PinOpenDrain;       /* PORT_OPENDRAIN / ENABLE/ DISABLE */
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



/*
 * Bit position definitions PORT PCRx Register
*/
#define PORT_PCR_PS				(0U)		// Pull Select
#define PORT_PCR_PE				(1U)		// Pull Enable
#define PORT_PCR_PV				(2U)		// Pull Value
#define PORT_PCR_SRE			(3U)		// Slew Rate Enable
#define PORT_PCR_PFE			(4U)		// Passive Filter Enable
#define PORT_PCR_ODE			(5U)		// Open Drain Enable
#define PORT_PCR_DSE			(6U)		// Drive Strength Enable
#define PORT_PCR_MUX			(8U)   	// Pin Multiplex Control (8-11)
#define PORT_PCR_IBE			(12U)		// Input Buffer Enable
#define PORT_PCR_INV			(13U)		// Invert Input
#define PORT_PCR_LK				(15U)		// Lock Register



/*
 * @PORT_PullConfig
 * PORT pin PullUp PullDown Possible macros
 *
 */
#define PORT_PULL_NONE 					(0U)
#define PORT_PULL_UP					(1U)		// Pull-up
#define PORT_PULL_DOWN					(2U)		// Pull-down

/*
 * @PORT_PullValue
 * PORT pin Pull Value Low/High
 *
 */
#define PORT_PV_LOW						LOW
#define PORT_PV_HIGH					HIGH

/*
 * @PORT_SlewRate
 * Slew Rate Enable (SRE) - bit 3
 *
 */
#define PORT_SRE_FAST					(0U)
#define PORT_SRE_SLOW					(1U)

/*
 * @PORT_PassiveFilter
 * PORT_PassiveFilter in Pull Value fast/slow
 *
 */
#define PORT_PFE_ENABLE					ENABLE
#define PORT_PFE_DISABLE				DISABLE

/*
 * @PORT_PinOpenDrain
 * Open Drain Enable (ODE) - bit 5
 *
 */
#define PORT_ODE_ENABLE					ENABLE
#define PORT_ODE_DISABLE				DISABLE


/*
 * @PORT_DriveStrength
 * Drive Strength Enable (DSE) - bit 6
 *
 */
#define PORT_DSE_HIGH					HIGH
#define PORT_DSE_LOW					LOW

/*
 * @PORT_InputBuffer
 * Input Buffer Enable (IBE) - bit 12 (required for GPIO PDIR reads!)
 *
 */
#define PORT_IBE_DISABLE     			DISABLE
#define PORT_IBE_ENABLE     			ENABLE


/*
 * @PORT_PCR_INV
 * Input Invert (INV) - bit 13
 *
 */
#define PORT_INV_DISABLE    			DISABLE
#define PORT_INV_ENABLE      			ENABLE

/*
 * @PORT_LockRegister
 * Lock Register (LK) - bit 15
 *
 */
#define PORT_LK_UNLOCK       			(0U)
#define PORT_LK_LOCK        			(1U)


/* Generic Pin Multiplexing Alternatives */
#define PORT_MUX_GPIO      					(0U)   /* Alternative 0: GPIO */
#define PORT_MUX_ALT0      					(0U)
#define PORT_MUX_ALT1       				(1U)
#define PORT_MUX_ALT2     			     	(2U)
#define PORT_MUX_ALT3        				(3U)
#define PORT_MUX_ALT4				        (4U)
#define PORT_MUX_ALT5        				(5U)
#define PORT_MUX_ALT6        				(6U)
#define PORT_MUX_ALT7        				(7U)
#define PORT_MUX_ALT8        				(8U)
#define PORT_MUX_ALT9        				(9U)
#define PORT_MUX_ALT10       				(10U)
#define PORT_MUX_ALT11       				(11U)
#define PORT_MUX_ALT12       				(12U)
#define PORT_MUX_ALT13       				(13U)
#define PORT_PCR_MUX_MASK   				(0xFUL << PORT_PCR_MUX)



void PORT_PeripClkControl(PORT_RegDef_t *pPORTx, uint8_t EnorDi);
void PORT_Reset(PORT_RegDef_t *pPORTx);
void PORT_PinInit(PORT_Handle_t *pPORTHandle);
void PORT_MultiPinInit(PORT_Handle_t *pPORTHandle, uint32_t pinMask);




#endif /* NXP_MCXN236_GPIO_H_ */
