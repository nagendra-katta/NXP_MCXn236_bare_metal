/*
 * mcxn236_syscon.h
 *
 *  Created on: Dec 27, 2026
 *      Author: nagen
 */

#ifndef MCXN236_SYSCON_H_
#define MCXN236_SYSCON_H_

#include"mcxn236.h"

typedef struct {
    uint8_t  regIndex;   /* 0, 1, or 2 for AHBCLKCTRL[i] / PRESETCTRL[i] */
    uint32_t bitMask;    /* (1UL << bitPos) */
} SYSCON_PeriphBit_t;

#define TRUSTZONE_SEC_ALIAS_BIT     (1UL << 28)





SYSCON_RegDef_t *SYSCON_GetSyscon(const void *pPeriph);
void SYSCON_PeripClkControl(void *pPeripBase, uint8_t EnorDi);
void SYSCON_ResetPeripheral(void *pPeripBase);


#endif /* MCXN236_SYSCON_H_ */
