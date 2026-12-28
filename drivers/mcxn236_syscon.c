/*
 * mcxn236_syscon.c
 *
 *  Created on: Dec 27, 2026
 *      Author: nagen
 */

#include "mcxn236_syscon.h"




SYSCON_RegDef_t *SYSCON_GetSyscon(const void *pPeriph)
{
    return ((uintptr_t)pPeriph & TRUSTZONE_SEC_ALIAS_BIT) ? SYSCON0_S : SYSCON0_NS;
}



static SYSCON_PeriphBit_t SYSCON_GetPeriphBit(const void *pPeripBase)
{
    uintptr_t base = (uintptr_t)pPeripBase & ~TRUSTZONE_SEC_ALIAS_BIT;

    switch (base) {
        /* PORT0–PORT4 (AHBCLKCTRL0 / PRESETCTRL0) */
        case PORT0_NS_BASEADDR:  return (SYSCON_PeriphBit_t){0U, (1UL << 13)};
        case PORT1_NS_BASEADDR:  return (SYSCON_PeriphBit_t){0U, (1UL << 14)};
        case PORT2_NS_BASEADDR:  return (SYSCON_PeriphBit_t){0U, (1UL << 15)};
        case PORT3_NS_BASEADDR:  return (SYSCON_PeriphBit_t){0U, (1UL << 16)};
        case PORT4_NS_BASEADDR:  return (SYSCON_PeriphBit_t){0U, (1UL << 17)};

        /* GPIO0–GPIO4 (AHBCLKCTRL0 / PRESETCTRL0) */
        case GPIO0_NS_BASEADDR:  return (SYSCON_PeriphBit_t){0U, (1UL << 19)};
        case GPIO1_NS_BASEADDR:  return (SYSCON_PeriphBit_t){0U, (1UL << 20)};
        case GPIO2_NS_BASEADDR:  return (SYSCON_PeriphBit_t){0U, (1UL << 21)};
        case GPIO3_NS_BASEADDR:  return (SYSCON_PeriphBit_t){0U, (1UL << 22)};
        case GPIO4_NS_BASEADDR:  return (SYSCON_PeriphBit_t){0U, (1UL << 23)};

        /* Later: can add LP_FLEXCOMMx (I2C/UART/SPI), CTIMERx, etc. here
         * using their regIndex (typically 1 or 2) and bit position from MCXN23xRM */

        default:                 return (SYSCON_PeriphBit_t){0U, 0U};
    }
}

void SYSCON_PeripClkControl(void *pPeripBase, uint8_t EnorDi)
{
    /* Guard against NULL peripheral pointer */
    if (pPeripBase == NULL) {
        return;
    }

    /* Look up SYSCON register index and bitmask for this peripheral */
    SYSCON_PeriphBit_t info = SYSCON_GetPeriphBit(pPeripBase);
    if (info.bitMask == 0U) {
        /* Unsupported peripheral or VBAT-domain instance (no SYSCON bit) */
        return;
    }

    /* Select Secure or Non-Secure SYSCON0 alias matching pPeripBase */
    SYSCON_RegDef_t *pSYSCON = SYSCON_GetSyscon(pPeripBase);

    if (EnorDi == ENABLE) {
        /* Gate peripheral bus clock ON and release it from reset */
        pSYSCON->AHBCLKCTRLSET[info.regIndex] = info.bitMask;
        pSYSCON->PRESETCTRLCLR[info.regIndex] = info.bitMask;
    } else {
        /* Gate peripheral bus clock OFF */
        pSYSCON->AHBCLKCTRLCLR[info.regIndex] = info.bitMask;
    }
}



void SYSCON_ResetPeripheral(void *pPeripBase)
{
    /* Guard against NULL peripheral pointer */
    if (pPeripBase == NULL) {
        return;
    }

    /* Look up SYSCON register index and bitmask for this peripheral */
    SYSCON_PeriphBit_t info = SYSCON_GetPeriphBit(pPeripBase);
    if (info.bitMask == 0U) {
        /* Unsupported peripheral or VBAT-domain instance (no SYSCON bit) */
        return;
    }

    /* Select Secure or Non-Secure SYSCON0 alias matching pPeripBase */
    SYSCON_RegDef_t *pSYSCON = SYSCON_GetSyscon(pPeripBase);

    /* Assert peripheral reset (1 = hold in reset), then release (1 = clear reset) */
    pSYSCON->PRESETCTRLSET[info.regIndex] = info.bitMask;
    pSYSCON->PRESETCTRLCLR[info.regIndex] = info.bitMask;
}
