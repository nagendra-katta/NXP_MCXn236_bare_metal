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

    /* Enable/disable PORTx clock via SYSCON */
    if (EnorDi == ENABLE) {
        SYSCON_PeripClkControl(pPORTx, ENABLE);
    } else {
        SYSCON_PeripClkControl(pPORTx, DISABLE);
    }
}


void PORT_Reset(PORT_RegDef_t *pPORTx)
{
    if (pPORTx == NULL) {
        return;
    }

    /* Reset PORTx via SYSCON */
    SYSCON_ResetPeripheral(pPORTx);
}

static uint32_t PORT_BuildPCRValue(PORT_PinConfig_t config){

	/* Build the 16-bit PCR[15:0]  */
	uint32_t pcrVal = 0UL;

		// Pull Configuration update
		if(config.PORT_PullConfig == PORT_PULL_DOWN)
		{
			pcrVal |= (1UL <<PORT_PCR_PE);
		}else if (config.PORT_PullConfig == PORT_PULL_UP)
		{
			pcrVal |= (1UL <<PORT_PCR_PS);
			pcrVal |= (1UL <<PORT_PCR_PE);

		}

		// Port Value update
		if(config.PORT_PullValue == PORT_PV_HIGH)
		{
			pcrVal |= (1UL <<PORT_PCR_PV);
		}

		// Port SlewRate update
		if(config.PORT_SlewRate == PORT_SRE_SLOW)
		{
			pcrVal |= (1UL <<PORT_PCR_SRE);
		}

		// PassiveFilter update
		if(config.PORT_PassiveFilter == PORT_PFE_ENABLE)
		{
			pcrVal |= (1UL <<PORT_PCR_PFE);
		}

		// OpenDrain update
		if(config.PORT_PinOpenDrain == PORT_ODE_ENABLE)
		{
			pcrVal |= (1UL <<PORT_PCR_ODE);
		}

		// PORT DriveStrength update
		if(config.PORT_DriveStrength == PORT_DSE_HIGH)
		{
			pcrVal |= (1UL <<PORT_PCR_DSE);
		}

		// PORT Input Buffer update
		if(config.PORT_InputBuffer == PORT_IBE_ENABLE)
		{
			pcrVal |= (1UL <<PORT_PCR_IBE);
		}

		// PORT Invert Input update
		if(config.PORT_InvertInput == PORT_INV_ENABLE)
		{
			pcrVal |= (1UL <<PORT_PCR_INV);
		}

		// PORT Lock Register update
		if(config.PORT_LockRegister == PORT_LK_LOCK)
		{
			pcrVal |= (1UL <<PORT_PCR_LK);
		}

		// MUX field update
		pcrVal |= (((uint32_t)config.PORT_PinMux << PORT_PCR_MUX) & PORT_PCR_MUX_MASK);

		return 	pcrVal;
}

void PORT_PinInit(PORT_Handle_t *pPORTHandle){

	if ((pPORTHandle == NULL) || (pPORTHandle->pPORTx == NULL) || (pPORTHandle->PORT_PinConfig_t.PORT_PinNumber > 31U)) {
	    return;
	}

	// Enable Clock for PORT peripheral
	PORT_PeripClkControl(pPORTHandle->pPORTx, ENABLE);


	uint8_t PinNum = pPORTHandle->PORT_PinConfig_t.PORT_PinNumber;
	uint32_t pcrVal = PORT_BuildPCRValue(pPORTHandle->PORT_PinConfig_t);
	// Update Register
	pPORTHandle->pPORTx->PCR[PinNum] = pcrVal;

}

void PORT_MultiPinInit(PORT_Handle_t *pPORTHandle, uint32_t pinMask)
{
    if ((pPORTHandle == NULL) || (pPORTHandle->pPORTx == NULL) || (pinMask == 0UL)) {
        return;
    }

    // Enable clock for PORT peripheral
    PORT_PeripClkControl(pPORTHandle->pPORTx, ENABLE);

    // Build the 16-bit PCR[15:0] config (GPWD) using your existing helper/logic
    uint32_t pcrVal = PORT_BuildPCRValue(pPORTHandle->PORT_PinConfig_t);

    // Ensure only the lower 16 bits (GPWD) are placed in the data field
	uint32_t gpwd = pcrVal & 0xFFFFUL;

	// Split pinMask into low half (pins 0-15) and high half (pins 16-31)
	uint32_t lowMask  = pinMask & 0x0000FFFFUL;
	uint32_t highMask = pinMask & 0xFFFF0000UL;

	// GPCLR: shift pins 0-15 UP into bits [31:16] (GPWE)
	if (lowMask != 0UL) {
		pPORTHandle->pPORTx->GPCLR = (lowMask << 16) | gpwd;
	}

	// GPCHR: pins 16-31 are ALREADY sitting in bits [31:16] (GPWE)!
	if (highMask != 0UL) {
		pPORTHandle->pPORTx->GPCHR = highMask | gpwd;
	}
}




