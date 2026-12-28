/*
 * nxp_mcxn236_gpio.h
 *
 *  Created on: Dec 8, 2026
 *      Author: nagen
 */

#ifndef MCXN236_GPIO_H_
#define MCXN236_GPIO_H_

#include "mcxn236.h"

typedef struct {
	uint8_t GPIO_PinNumber; 	           /* 0 .. 31 @GPIO_PIN_NUMBERS*/
	uint8_t GPIO_PinDirection;			   /* GPIO_DIR_INPUT / GPIO_DIR_OUTPUT @GPIO_PinDirection */
	uint8_t GPIO_PinInitialOutput;        /* 0 or 1 (pre-loaded into PDOR before setting PDDR @GPIO_Pin_InitialOutput) */
} GPIO_PinConfig_t;


typedef struct {
	GPIO_RegDef_t	*pGPIOx;
	GPIO_PinConfig_t GPIO_PinConfig_t;
} GPIO_Handle_t;


/*
 * @GPIO_PIN_NUMBERS
 * MCXN236 Possible PIN Numbers are 0-31
 * Missing Pins: P0_8 - P0_11, P0_30 - P0_31
 * 				 P1_20 - P1_23
 * 				 P3_3 - P3_5, P3_19
 *				 P5_8 - P5_9
 * Do not modify the pin configuration registers associated with pins that are not available
 * in your selected package.By default, these unbonded pins are set to the Disable state for
 * lowest power consumption.
 */
#define GPIO_PIN_NO_0			0
#define GPIO_PIN_NO_1			1
#define GPIO_PIN_NO_2			2
#define GPIO_PIN_NO_3			3
#define GPIO_PIN_NO_4			4
#define GPIO_PIN_NO_5			5
#define GPIO_PIN_NO_6			6
#define GPIO_PIN_NO_7			7
#define GPIO_PIN_NO_8			8
#define GPIO_PIN_NO_9			9
#define GPIO_PIN_NO_10			10
#define GPIO_PIN_NO_11			11
#define GPIO_PIN_NO_12			12
#define GPIO_PIN_NO_13			13
#define GPIO_PIN_NO_14			14
#define GPIO_PIN_NO_15			15
#define GPIO_PIN_NO_16			16
#define GPIO_PIN_NO_17			17
#define GPIO_PIN_NO_18			18
#define GPIO_PIN_NO_19			19
#define GPIO_PIN_NO_20			20
#define GPIO_PIN_NO_21			21
#define GPIO_PIN_NO_22			22
#define GPIO_PIN_NO_23			23
#define GPIO_PIN_NO_24			24
#define GPIO_PIN_NO_25			25
#define GPIO_PIN_NO_26			26
#define GPIO_PIN_NO_27			27
#define GPIO_PIN_NO_28			28
#define GPIO_PIN_NO_29			29
#define GPIO_PIN_NO_30			30
#define GPIO_PIN_NO_31			31


/*
 * @GPIO_PinDirection
 *
 */
#define GPIO_Direction_IN			0		// Input (reset state)
#define GPIO_Direction_OUT			1		// General purpose output mode


/*
 * @GPIO_Pin_InitialOutput
 *
 */
#define GPIO_Pin_Clear				CLEAR
#define GPIO_Pin_Set				SET

/* RGB LED Pin Bit Masks on GPIO4 */
#define RGB_BLUE_PIN                GPIO_PIN_NO_17
#define RGB_RED_PIN                 GPIO_PIN_NO_18
#define RGB_GREEN_PIN               GPIO_PIN_NO_19

/* SW3 Pin Bit Masks on GPIO0 */
#define SW3_PIN		                GPIO_PIN_NO_6



/***************************************************************************************************************************
 * 												APIs supported by this driver
 *
 ***************************************************************************************************************************/

/*
 * GPIO Peripheral clock setup
 * Clock Enable or Disable to the given GPIO port base address
 */
void GPIO_PeripClkControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);
void GPIO_PinInit(GPIO_Handle_t *pGPIOHandle);
void GPIO_MultiPinInit(GPIO_Handle_t *pGPIOHandle, uint32_t PinMask);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);
void GPIO_Reset(GPIO_RegDef_t *pGPIOx);
void GPIO_TooglePin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
void GPIO_TooglePort(GPIO_RegDef_t *pGPIOx, uint32_t Mask);
void GPIO_WriteToPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Output);
void GPIO_WriteToPort(GPIO_RegDef_t *pGPIOx, uint32_t Mask);
uint8_t GPIO_ReadFromPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint32_t GPIO_ReadFromPort(GPIO_RegDef_t *pGPIOx);







#endif /* MCXN236_GPIO_H_ */
