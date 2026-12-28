/*
 * nxp_mcxn236_gpio.c
 *
 *  Created on: Dec 8, 2026
 *      Author: nagen
 */

#include "mcxn236_gpio.h"




void GPIO_PeripClkControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi)
{
    if (pGPIOx == NULL) {
        return;
    }

    /* Enable/disable GPIOx clock via SYSCON */
    if (EnorDi == ENABLE) {
        SYSCON_PeripClkControl(pGPIOx, ENABLE);
    } else {
        SYSCON_PeripClkControl(pGPIOx, DISABLE);
    }
}

void GPIO_Reset(GPIO_RegDef_t *pGPIOx)
{
    if (pGPIOx == NULL) {
        return;
    }

    /* Reset GPIOx via SYSCON */
    SYSCON_ResetPeripheral(pGPIOx);
}


void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
    if (pGPIOx == NULL) {
        return;
    }

    /* Reset peripheral registers to their hardware defaults */
    GPIO_Reset(pGPIOx);

    /* Disable peripheral bus clock to save power */
    GPIO_PeripClkControl(pGPIOx, DISABLE);
}

void GPIO_MultiPinInit(GPIO_Handle_t *pGPIOHandle, uint32_t pinMask){
	if ((pGPIOHandle == NULL) || (pGPIOHandle->pGPIOx == NULL) || (pinMask == 0UL)) {
		return;
	}

	GPIO_PeripClkControl(pGPIOHandle->pGPIOx, ENABLE);

	if (pGPIOHandle->GPIO_PinConfig_t.GPIO_PinDirection == GPIO_Direction_OUT) {
		// Pre-load output latch before enabling drivers (prevents startup glitch)
		if (pGPIOHandle->GPIO_PinConfig_t.GPIO_PinInitialOutput == GPIO_Pin_Set) {
			pGPIOHandle->pGPIOx->PSOR = pinMask;
		} else {
			pGPIOHandle->pGPIOx->PCOR = pinMask;
		}
		pGPIOHandle->pGPIOx->PDDR |= pinMask;
	} else {
		// Input mode: clear direction bits
		pGPIOHandle->pGPIOx->PDDR &= ~pinMask;
	}
}

void GPIO_PinInit(GPIO_Handle_t *pGPIOHandle)
{
    /* Guard against NULL pointers and out-of-range pin numbers (0–31) */
    if ((pGPIOHandle == NULL) || (pGPIOHandle->pGPIOx == NULL) ||
        (pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber > 31U)) {
        return;
    }

    /* Convert pin number into a 32-bit bitmask and reuse multi-pin init */
    uint32_t pinMask = (1UL << pGPIOHandle->GPIO_PinConfig_t.GPIO_PinNumber);
    GPIO_MultiPinInit(pGPIOHandle, pinMask);
}

void GPIO_TooglePin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
    /* Guard against NULL pointer and out-of-range pin number */
    if ((pGPIOx == NULL) || (PinNumber > 31U)) {
        return;
    }

    /* Atomic write-1-to-toggle for the target pin */
    pGPIOx->PTOR = (1UL << PinNumber);
}

void GPIO_TooglePort(GPIO_RegDef_t *pGPIOx, uint32_t Mask)
{
    if (pGPIOx == NULL) {
        return;
    }

    /* Atomic write-1-to-toggle for all masked pins */
    pGPIOx->PTOR = (uint32_t)Mask;
}

void GPIO_WriteToPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Output)
{
    /* Guard against NULL pointer and out-of-range pin number */
    if ((pGPIOx == NULL) || (PinNumber > 31U)) {
        return;
    }

    if (Output == SET) {
        /* Set pin HIGH atomically */
        pGPIOx->PSOR = (1UL << PinNumber);
    } else {
        /* Clear pin LOW atomically */
        pGPIOx->PCOR = (1UL << PinNumber);
    }
}

void GPIO_WriteToPort(GPIO_RegDef_t *pGPIOx, uint32_t Mask)
{
    if (pGPIOx == NULL) {
        return;
    }

    /* Direct write to Port Data Output Register (PDOR) */
    pGPIOx->PDOR = Mask;
}


uint8_t GPIO_ReadFromPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
    /* Guard against NULL pointer and out-of-range pin number */
    if ((pGPIOx == NULL) || (PinNumber > 31U)) {
        return 0U;
    }

    /* Shift target bit into LSB position and mask out upper bits */
    uint8_t Input_val = (uint8_t)((pGPIOx->PDIR >> PinNumber) & 0x01U);

    return Input_val;
}

uint32_t GPIO_ReadFromPort(GPIO_RegDef_t *pGPIOx)
{
    if (pGPIOx == NULL) {
        return 0UL;
    }

    /* Read all 32 pin input states at once */
    uint32_t Input_val = pGPIOx->PDIR;

    return Input_val;
}
