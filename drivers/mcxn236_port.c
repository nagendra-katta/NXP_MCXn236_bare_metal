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

	if ((pPORTHandle == NULL) || (pPORTHandle->pPORTx == NULL) || (pPORTHandle->PORT_PinConfig_t.PORT_PinNumber > 31U)) {
	    return;
	}

	// Enable Clock for PORT peripheral
	PORT_PeripClkControl(pPORTHandle->pPORTx, ENABLE);

	uint32_t temp = 0;
	uint8_t PinNum = pPORTHandle->PORT_PinConfig_t.PORT_PinNumber;

	// Pull Configuration update
	if(pPORTHandle->PORT_PinConfig_t.PORT_PullConfig == PORT_PULL_DOWN)
	{
		temp |= (1UL <<PORT_PCR_PE);
	}else if (pPORTHandle->PORT_PinConfig_t.PORT_PullConfig == PORT_PULL_UP)
	{
		temp |= (1UL <<PORT_PCR_PS);
		temp |= (1UL <<PORT_PCR_PE);

	}

	// Port Value update
	if(pPORTHandle->PORT_PinConfig_t.PORT_PullValue == PORT_PV_HIGH)
	{
		temp |= (1UL <<PORT_PCR_PV);
	}

	// Port SlewRate update
	if(pPORTHandle->PORT_PinConfig_t.PORT_SlewRate == PORT_SRE_SLOW)
	{
		temp |= (1UL <<PORT_PCR_SRE);
	}

	// PassiveFilter update
	if(pPORTHandle->PORT_PinConfig_t.PORT_PassiveFilter == PORT_PFE_ENABLE)
	{
		temp |= (1UL <<PORT_PCR_PFE);
	}

	// OpenDrain update
	if(pPORTHandle->PORT_PinConfig_t.PORT_PinOpenDrain == PORT_ODE_ENABLE)
	{
		temp |= (1UL <<PORT_PCR_ODE);
	}

	// PORT DriveStrength update
	if(pPORTHandle->PORT_PinConfig_t.PORT_DriveStrength == PORT_DSE_HIGH)
	{
		temp |= (1UL <<PORT_PCR_DSE);
	}

	// PORT Input Buffer update
	if(pPORTHandle->PORT_PinConfig_t.PORT_InputBuffer == PORT_IBE_ENABLE)
	{
		temp |= (1UL <<PORT_PCR_IBE);
	}

	// PORT Invert Input update
	if(pPORTHandle->PORT_PinConfig_t.PORT_InvertInput == PORT_INV_ENABLE)
	{
		temp |= (1UL <<PORT_PCR_INV);
	}

	// PORT Lock Register update
	if(pPORTHandle->PORT_PinConfig_t.PORT_LockRegister == PORT_LK_LOCK)
	{
		temp |= (1UL <<PORT_PCR_LK);
	}

	// MUX field update
	temp |= (((uint32_t)pPORTHandle->PORT_PinConfig_t.PORT_PinMux << PORT_PCR_MUX) & PORT_PCR_MUX_MASK);

	// Update Register
	pPORTHandle->pPORTx->PCR[PinNum] = temp;

}
