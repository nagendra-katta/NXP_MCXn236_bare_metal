/*
 * mcxn236_port.c
 *
 *  Created on: Dec 13, 2026
 *      Author: nagen
 */


#include "mcxn236_gpio.h"




void PORT_PeripClkControl(PORT_RegDef_t *pPORTx, uint8_t EnorDi)
{
    if (pPORTx == NULL) {
        return;
    }

    SYSCON_RegDef_t *pSYSCON = ((uintptr_t)pPORTx & 0x10000000UL) ? SYSCON0_S : SYSCON0_NS;
    uintptr_t base = (uintptr_t)pPORTx & ~TRUSTZONE_SEC_ALIAS_BIT;
    uint32_t bitMask = 0U;

    switch (base) {
        case PORT0_NS_BASEADDR: bitMask = (1UL << 13); break;
        case PORT1_NS_BASEADDR: bitMask = (1UL << 14); break;
        case PORT2_NS_BASEADDR: bitMask = (1UL << 15); break;
        case PORT3_NS_BASEADDR: bitMask = (1UL << 16); break;
        case PORT4_NS_BASEADDR: bitMask = (1UL << 17); break;
        case PORT5_NS_BASEADDR: return; /* VBAT domain: always clocked, no SYSCON bit */
        default:                return;
    }

    if (EnorDi == ENABLE) {
        pSYSCON->AHBCLKCTRLSET[0] = bitMask;
        pSYSCON->PRESETCTRLCLR[0] = bitMask;
    } else {
        pSYSCON->AHBCLKCTRLCLR[0] = bitMask;
    }
}


void PORT_Init(PORT_Handle_t *pPORTHandle){

	if ((pPORTHandle == NULL) || (pPORTHandle->pPORTx == NULL)) {
	        return;
	    }

	PORT_PeripClkControl(pPORTHandle->pPORTx, ENABLE);

	uint32_t temp = 0;
	temp = pPORTHandle->PORT_PinConfig_t.PORT_PinMux;
	uint8_t pin = pPORTHandle->PORT_PinConfig_t.PORT_PinNumber;
	pPORTHandle->pPORTx->PCR[pin] = temp;

}
