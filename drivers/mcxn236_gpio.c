/*
 * nxp_mcxn236_gpio.c
 *
 *  Created on: Dec 8, 2026
 *      Author: nagen
 */

#include "mcxn236_gpio.h"


static uint32_t get_gpio_bitMask(GPIO_RegDef_t *pGPIOx){


	uintptr_t base = (uintptr_t)pGPIOx & ~TRUSTZONE_SEC_ALIAS_BIT; // Clear 28th bit to get non secure base address
	uint32_t bitMask = 0U;

	switch (base) {
			case GPIO0_NS_BASEADDR: bitMask = (1UL << 19); break;
			case GPIO1_NS_BASEADDR: bitMask = (1UL << 20); break;
			case GPIO2_NS_BASEADDR: bitMask = (1UL << 21); break;
			case GPIO3_NS_BASEADDR: bitMask = (1UL << 22); break;
			case GPIO4_NS_BASEADDR: bitMask = (1UL << 23); break;
			case GPIO5_NS_BASEADDR: return 0U; /* VBAT domain: always clocked, no SYSCON bit */
			default:                return 0U;
		}
	return bitMask;
}

void GPIO_PeripClkControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi){

	if (pGPIOx == NULL) {
	        return;
	    }

	/* Select matching SYSCON0 alias (Secure vs. Non-Secure) */
	SYSCON_RegDef_t *pSYSCON = SYSCON_GetSyscon(pGPIOx);

	uint32_t bitMask = get_gpio_bitMask(pGPIOx);
	if(bitMask == 0U)
		return;

	if (EnorDi == ENABLE) {
		pSYSCON->AHBCLKCTRLSET[0] = bitMask;
		pSYSCON->PRESETCTRLCLR[0] = bitMask;
	} else {
		pSYSCON->AHBCLKCTRLCLR[0] = bitMask;
	}
}


void GPIO_Reset(GPIO_RegDef_t *pGPIOx){

	if (pGPIOx == NULL) {
	        return;
	    }

	SYSCON_RegDef_t *pSYSCON = SYSCON_GetSyscon(pGPIOx);

	uint32_t bitMask = get_gpio_bitMask(pGPIOx);
	if(bitMask == 0U)
		return;

	// Reset peripheral
	pSYSCON->PRESETCTRLSET[0] = bitMask;
	pSYSCON->PRESETCTRLCLR[0] = bitMask;

}


void GPIO_DeInit(GPIO_RegDef_t *pGPIOx){

	if (pGPIOx == NULL) {
	        return;
	    }
	// Reset peripheral
	GPIO_Reset(pGPIOx);

	// Disable Clock
	GPIO_PeripClkControl(pGPIOx, DISABLE);

}

void GPIO_Init(GPIO_Handle_t *pGPIOHandle){

	if ((pGPIOHandle == NULL) || (pGPIOHandle->pGPIOx == NULL)) {
	        return;
	    }

	// Enable clock for GPIO peripheral
	GPIO_PeripClkControl(pGPIOHandle->pGPIOx, ENABLE);

	uint32_t temp = 0;
	temp = ( pGPIOHandle->GPIO_PinConfig_t.GPIO_PinInitialOutput << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->PSOR = temp;

	temp = 0;
	temp = ( pGPIOHandle->GPIO_PinConfig_t.GPIO_PinDirection << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->PDDR |= temp;

}


void GPIO_TooglePin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber){

	if ((pGPIOx == NULL) || (PinNumber > 31)){
	        return;
	    }

	pGPIOx->PTOR = (1UL << PinNumber);

}

void GPIO_TooglePort(GPIO_RegDef_t *pGPIOx, uint32_t Mask){

	if (pGPIOx == NULL) {
	        return;
	    }

	pGPIOx->PTOR = (uint32_t)Mask;

}

void GPIO_WriteToPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Output){

	if ((pGPIOx == NULL) || (PinNumber > 31)){
	        return;
	    }

	if(Output == SET){
		pGPIOx->PSOR =  (1UL << PinNumber);
	}
	else{
		pGPIOx->PCOR =  (1UL << PinNumber);
	}

}

void GPIO_WriteToPort(GPIO_RegDef_t *pGPIOx, uint32_t Mask){

	if (pGPIOx == NULL) {
	        return;
	    }

	pGPIOx->PDOR =  Mask;

}


uint8_t GPIO_ReadFromPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber){

	if ((pGPIOx == NULL) || (PinNumber > 31)){
	        return 0U;
	    }

	uint8_t Input_val = (uint8_t)((pGPIOx->PDIR >> PinNumber) & 0x01U);

	return Input_val;

}

uint32_t GPIO_ReadFromPort(GPIO_RegDef_t *pGPIOx){

	if (pGPIOx == NULL) {
			return 0UL;
	    }

	uint32_t Input_val = pGPIOx->PDIR;

		return Input_val;

}
