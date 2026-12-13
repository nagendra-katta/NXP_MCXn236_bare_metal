/*
 * nxp_mcxn236_gpio.c
 *
 *  Created on: Dec 8, 2026
 *      Author: nagen
 */

#include "mcxn236_gpio.h"




void GPIO_PeripClkControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi){

	if (pGPIOx == NULL) {
	        return;
	    }

	/* Select matching SYSCON0 alias (Secure vs. Non-Secure) from bit 28 */
	SYSCON_RegDef_t *pSYSCON = ((uintptr_t)pGPIOx & 0x10000000UL) ? SYSCON0_S : SYSCON0_NS;

	uintptr_t base = (uintptr_t)pGPIOx & ~TRUSTZONE_SEC_ALIAS_BIT;
	uint32_t bitMask = 0U;

	switch (base) {
	        case GPIO0_NS_BASEADDR: bitMask = (1UL << 19); break;
	        case GPIO1_NS_BASEADDR: bitMask = (1UL << 20); break;
	        case GPIO2_NS_BASEADDR: bitMask = (1UL << 21); break;
	        case GPIO3_NS_BASEADDR: bitMask = (1UL << 22); break;
	        case GPIO4_NS_BASEADDR: bitMask = (1UL << 23); break;
	        case GPIO5_NS_BASEADDR: return; /* VBAT domain: always clocked, no SYSCON bit */
	        default:                return;
	    }

	    if (EnorDi == ENABLE) {
	        pSYSCON->AHBCLKCTRLSET[0] = bitMask;
	        pSYSCON->PRESETCTRLCLR[0] = bitMask;
	    } else {
	        pSYSCON->AHBCLKCTRLCLR[0] = bitMask;
	    }
}

void GPIO_Init(GPIO_Handle_t *pGPIOHandle){

	if ((pGPIOHandle == NULL) || (pGPIOHandle->pGPIOx == NULL)) {
	        return;
	    }

	GPIO_PeripClkControl(pGPIOHandle->pGPIOx, ENABLE);

	uint32_t temp = 0;
	temp = ( pGPIOHandle->GPIO_PinConfig_t.GPIO_PinInitialOutput << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->PSOR = temp;

	temp = 0;
	temp = ( pGPIOHandle->GPIO_PinConfig_t.GPIO_PinDirection << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->PDDR |= temp;

}


void GPIO_Toogle(GPIO_RegDef_t *pGPIOx, uint8_t PinNum){

	pGPIOx->PTOR = (1 << PinNum);

}
