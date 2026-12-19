/*
 * nxp_mcxn236.h
 *
 *  Created on: Dec 8, 2026
 *      Author: nagen
 */

#ifndef MCXN236_H_
#define MCXN236_H_


#include<stdint.h>
#include<stddef.h>
#include<stdbool.h>


#define __VO volatile
#define __WEAK __attribute__((weak))

/* ============================================================================
 * 1. Core Memory & SRAM Base Addresses (Non-Secure vs. Secure)
 * ============================================================================ */
#define FLASH_NS_BASEADDR                   (0x00000000UL)
#define FLASH_S_BASEADDR                    (0x10000000UL)

#define FLASH_BANK1_IFR0_NS_BASEADDR        (0x01008000UL)
#define FLASH_BANK0_IFR1_NS_BASEADDR        (0x01100000UL)
#define FLASH_BANK1_IFR1_NS_BASEADDR        (0x01200000UL)

#define FLASH_BANK1_IFR0_S_BASEADDR         (0x11008000UL)
#define FLASH_BANK0_IFR1_S_BASEADDR         (0x11100000UL)
#define FLASH_BANK1_IFR1_S_BASEADDR         (0x11200000UL)

#define BOOT_ROM_NS_BASEADDR                (0x03000000UL)
#define BOOT_ROM_S_BASEADDR                 (0x13000000UL)

#define RAMX_NS_BASEADDR                    (0x04000000UL)
#define RAMX_S_BASEADDR                     (0x14000000UL)

#define RAMA_NS_BASEADDR                    (0x20000000UL)
#define RAMB_NS_BASEADDR                    (0x20008000UL)
#define RAMC_NS_BASEADDR                    (0x20010000UL)
#define RAMD_NS_BASEADDR                    (0x20020000UL)
#define RAME_NS_BASEADDR                    (0x20030000UL)

#define RAMA_S_BASEADDR                     (0x30000000UL)
#define RAMB_S_BASEADDR                     (0x30008000UL)
#define RAMC_S_BASEADDR                     (0x30010000UL)
#define RAMD_S_BASEADDR                     (0x30020000UL)
#define RAME_S_BASEADDR                     (0x30030000UL)

#define LPCAC_NS_BASEADDR                    FLASH_NS_BASEADDR
#define LPCAC_S_BASEADDR                     FLASH_S_BASEADDR

#define TRUSTZONE_SEC_ALIAS_BIT     (1UL << 28)
/* ============================================================================
 * 2. Peripheral Bridge Base Addresses
 * ============================================================================ */
#define SYSCON0_NS_BASE                     (0x40000000UL)
#define SYSCON0_S_BASE                      (0x50000000UL)

#define PERIPH_BRIDGE0_NS_BASEADDR          (SYSCON0_NS_BASE + 0x000000UL)  /* 0x4000_0000 */
#define PERIPH_BRIDGE1_NS_BASEADDR          (SYSCON0_NS_BASE + 0x080000UL)  /* 0x4008_0000 */
#define PERIPH_BRIDGE2_NS_BASEADDR          (SYSCON0_NS_BASE + 0x0A0000UL)  /* 0x400A_0000 */
#define PERIPH_BRIDGE3_NS_BASEADDR          (SYSCON0_NS_BASE + 0x0C0000UL)  /* 0x400C_0000 */
#define PERIPH_BRIDGE4_NS_BASEADDR          (SYSCON0_NS_BASE + 0x100000UL)  /* 0x4010_0000 */

#define PERIPH_BRIDGE0_S_BASEADDR           (SYSCON0_S_BASE  + 0x000000UL)  /* 0x5000_0000 */
#define PERIPH_BRIDGE1_S_BASEADDR           (SYSCON0_S_BASE  + 0x080000UL)  /* 0x5008_0000 */
#define PERIPH_BRIDGE2_S_BASEADDR           (SYSCON0_S_BASE  + 0x0A0000UL)  /* 0x500A_0000 */
#define PERIPH_BRIDGE3_S_BASEADDR           (SYSCON0_S_BASE  + 0x0C0000UL)  /* 0x500C_0000 */
#define PERIPH_BRIDGE4_S_BASEADDR           (SYSCON0_S_BASE  + 0x100000UL)  /* 0x5010_0000 */

/* ============================================================================
 * 3. Peripheral Bridge 0 (PBRG0) — Non-Secure & Secure Base Addresses
 * ============================================================================ */

/* --- Non-Secure (0x4000_0000 - 0x4005_F000) --- */
#define SYSCON0_NS_BASEADDR                 (PERIPH_BRIDGE0_NS_BASEADDR + 0x00000UL)
#define PINT0_NS_BASEADDR                   (PERIPH_BRIDGE0_NS_BASEADDR + 0x04000UL)
#define INPUTMUX0_NS_BASEADDR               (PERIPH_BRIDGE0_NS_BASEADDR + 0x06000UL)
#define CTIMER0_NS_BASEADDR                 (PERIPH_BRIDGE0_NS_BASEADDR + 0x0C000UL)
#define CTIMER1_NS_BASEADDR                 (PERIPH_BRIDGE0_NS_BASEADDR + 0x0D000UL)
#define CTIMER2_NS_BASEADDR                 (PERIPH_BRIDGE0_NS_BASEADDR + 0x0E000UL)
#define CTIMER3_NS_BASEADDR                 (PERIPH_BRIDGE0_NS_BASEADDR + 0x0F000UL)
#define CTIMER4_NS_BASEADDR                 (PERIPH_BRIDGE0_NS_BASEADDR + 0x10000UL)
#define FREQME0_NS_BASEADDR                 (PERIPH_BRIDGE0_NS_BASEADDR + 0x11000UL)
#define UTICK0_NS_BASEADDR                  (PERIPH_BRIDGE0_NS_BASEADDR + 0x12000UL)
#define MRT0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x13000UL)
#define WWDT0_NS_BASEADDR                   (PERIPH_BRIDGE0_NS_BASEADDR + 0x16000UL)
#define WWDT1_NS_BASEADDR                   (PERIPH_BRIDGE0_NS_BASEADDR + 0x17000UL)
#define I3C0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x21000UL)
#define I3C1_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x22000UL)
#define SMARTDMA_NS_BASEADDR                (PERIPH_BRIDGE0_NS_BASEADDR + 0x33000UL)
#define GPIO5_NS_BASEADDR                   (PERIPH_BRIDGE0_NS_BASEADDR + 0x40000UL)
#define GPIO5_ALIAS1_NS_BASEADDR            (PERIPH_BRIDGE0_NS_BASEADDR + 0x41000UL)
#define PORT5_NS_BASEADDR                   (PERIPH_BRIDGE0_NS_BASEADDR + 0x42000UL)
#define FMU0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x43000UL)
#define SCG0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x44000UL)
#define SPC0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x45000UL)
#define WUU0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x46000UL)
#define CMC0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x48000UL)
#define OSTIMER0_NS_BASEADDR                (PERIPH_BRIDGE0_NS_BASEADDR + 0x49000UL)
#define LPTMR0_NS_BASEADDR                  (PERIPH_BRIDGE0_NS_BASEADDR + 0x4A000UL)
#define LPTMR1_NS_BASEADDR                  (PERIPH_BRIDGE0_NS_BASEADDR + 0x4B000UL)
#define RTC0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x4C000UL)
#define CMP0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x51000UL)
#define CMP1_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x52000UL)
#define VBAT0_NS_BASEADDR                   (PERIPH_BRIDGE0_NS_BASEADDR + 0x59000UL)
#define EIM0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x5B000UL)
#define ERM0_NS_BASEADDR                    (PERIPH_BRIDGE0_NS_BASEADDR + 0x5C000UL)
#define INTM0_NS_BASEADDR                   (PERIPH_BRIDGE0_NS_BASEADDR + 0x5D000UL)

/* --- Secure (0x5000_0000 - 0x5005_F000) --- */
#define SYSCON0_S_BASEADDR                  (PERIPH_BRIDGE0_S_BASEADDR + 0x00000UL)
#define PINT0_S_BASEADDR                    (PERIPH_BRIDGE0_S_BASEADDR + 0x04000UL)
#define INPUTMUX0_S_BASEADDR                (PERIPH_BRIDGE0_S_BASEADDR + 0x06000UL)
#define CTIMER0_S_BASEADDR                  (PERIPH_BRIDGE0_S_BASEADDR + 0x0C000UL)
#define CTIMER1_S_BASEADDR                  (PERIPH_BRIDGE0_S_BASEADDR + 0x0D000UL)
#define CTIMER2_S_BASEADDR                  (PERIPH_BRIDGE0_S_BASEADDR + 0x0E000UL)
#define CTIMER3_S_BASEADDR                  (PERIPH_BRIDGE0_S_BASEADDR + 0x0F000UL)
#define CTIMER4_S_BASEADDR                  (PERIPH_BRIDGE0_S_BASEADDR + 0x10000UL)
#define FREQME0_S_BASEADDR                  (PERIPH_BRIDGE0_S_BASEADDR + 0x11000UL)
#define UTICK0_S_BASEADDR                   (PERIPH_BRIDGE0_S_BASEADDR + 0x12000UL)
#define MRT0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x13000UL)
#define WWDT0_S_BASEADDR                    (PERIPH_BRIDGE0_S_BASEADDR + 0x16000UL)
#define WWDT1_S_BASEADDR                    (PERIPH_BRIDGE0_S_BASEADDR + 0x17000UL)
#define I3C0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x21000UL)
#define I3C1_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x22000UL)
#define SMARTDMA_S_BASEADDR                 (PERIPH_BRIDGE0_S_BASEADDR + 0x33000UL)
#define GPIO5_S_BASEADDR                    (PERIPH_BRIDGE0_S_BASEADDR + 0x40000UL)
#define GPIO5_ALIAS1_S_BASEADDR             (PERIPH_BRIDGE0_S_BASEADDR + 0x41000UL)
#define PORT5_S_BASEADDR                    (PERIPH_BRIDGE0_S_BASEADDR + 0x42000UL)
#define FMU0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x43000UL)
#define SCG0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x44000UL)
#define SPC0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x45000UL)
#define WUU0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x46000UL)
#define CMC0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x48000UL)
#define OSTIMER0_S_BASEADDR                 (PERIPH_BRIDGE0_S_BASEADDR + 0x49000UL)
#define LPTMR0_S_BASEADDR                   (PERIPH_BRIDGE0_S_BASEADDR + 0x4A000UL)
#define LPTMR1_S_BASEADDR                   (PERIPH_BRIDGE0_S_BASEADDR + 0x4B000UL)
#define RTC0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x4C000UL)
#define CMP0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x51000UL)
#define CMP1_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x52000UL)
#define VBAT0_S_BASEADDR                    (PERIPH_BRIDGE0_S_BASEADDR + 0x59000UL)
#define EIM0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x5B000UL)
#define ERM0_S_BASEADDR                     (PERIPH_BRIDGE0_S_BASEADDR + 0x5C000UL)
#define INTM0_S_BASEADDR                    (PERIPH_BRIDGE0_S_BASEADDR + 0x5D000UL)

/* ============================================================================
 * 4. Peripheral Bridge 1 (PBRG1) — Non-Secure & Secure Base Addresses
 * ============================================================================ */

/* --- Non-Secure (0x4008_0000 - 0x4009_F000) --- */
#define EDMA_0_MP_NS_BASEADDR               (PERIPH_BRIDGE1_NS_BASEADDR + 0x00000UL)
#define EDMA_0_CH0_NS_BASEADDR              (PERIPH_BRIDGE1_NS_BASEADDR + 0x01000UL)
#define EDMA_0_CH1_NS_BASEADDR              (PERIPH_BRIDGE1_NS_BASEADDR + 0x02000UL)
#define EDMA_0_CH2_NS_BASEADDR              (PERIPH_BRIDGE1_NS_BASEADDR + 0x03000UL)
#define EDMA_0_CH3_NS_BASEADDR              (PERIPH_BRIDGE1_NS_BASEADDR + 0x04000UL)
#define EDMA_0_CH4_NS_BASEADDR              (PERIPH_BRIDGE1_NS_BASEADDR + 0x05000UL)
#define EDMA_0_CH5_NS_BASEADDR              (PERIPH_BRIDGE1_NS_BASEADDR + 0x06000UL)
#define EDMA_0_CH6_NS_BASEADDR              (PERIPH_BRIDGE1_NS_BASEADDR + 0x07000UL)
#define EDMA_0_CH7_NS_BASEADDR              (PERIPH_BRIDGE1_NS_BASEADDR + 0x08000UL)
#define EDMA_0_CH8_NS_BASEADDR              (PERIPH_BRIDGE1_NS_BASEADDR + 0x09000UL)
#define EDMA_0_CH9_NS_BASEADDR              (PERIPH_BRIDGE1_NS_BASEADDR + 0x0A000UL)
#define EDMA_0_CH10_NS_BASEADDR             (PERIPH_BRIDGE1_NS_BASEADDR + 0x0B000UL)
#define EDMA_0_CH11_NS_BASEADDR             (PERIPH_BRIDGE1_NS_BASEADDR + 0x0C000UL)
#define EDMA_0_CH12_NS_BASEADDR             (PERIPH_BRIDGE1_NS_BASEADDR + 0x0D000UL)
#define EDMA_0_CH13_NS_BASEADDR             (PERIPH_BRIDGE1_NS_BASEADDR + 0x0E000UL)
#define EDMA_0_CH14_NS_BASEADDR             (PERIPH_BRIDGE1_NS_BASEADDR + 0x0F000UL)
#define EDMA_0_CH15_NS_BASEADDR             (PERIPH_BRIDGE1_NS_BASEADDR + 0x10000UL)
#define LP_FLEXCOMM0_NS_BASEADDR            (PERIPH_BRIDGE1_NS_BASEADDR + 0x12000UL)
#define LP_FLEXCOMM1_NS_BASEADDR            (PERIPH_BRIDGE1_NS_BASEADDR + 0x13000UL)
#define LP_FLEXCOMM2_NS_BASEADDR            (PERIPH_BRIDGE1_NS_BASEADDR + 0x14000UL)
#define LP_FLEXCOMM3_NS_BASEADDR            (PERIPH_BRIDGE1_NS_BASEADDR + 0x15000UL)
#define GPIO0_NS_BASEADDR                   (PERIPH_BRIDGE1_NS_BASEADDR + 0x16000UL)
#define GPIO0_ALIAS1_NS_BASEADDR            (PERIPH_BRIDGE1_NS_BASEADDR + 0x17000UL)
#define GPIO1_NS_BASEADDR                   (PERIPH_BRIDGE1_NS_BASEADDR + 0x18000UL)
#define GPIO1_ALIAS1_NS_BASEADDR            (PERIPH_BRIDGE1_NS_BASEADDR + 0x19000UL)
#define GPIO2_NS_BASEADDR                   (PERIPH_BRIDGE1_NS_BASEADDR + 0x1A000UL)
#define GPIO2_ALIAS1_NS_BASEADDR            (PERIPH_BRIDGE1_NS_BASEADDR + 0x1B000UL)
#define GPIO3_NS_BASEADDR                   (PERIPH_BRIDGE1_NS_BASEADDR + 0x1C000UL)
#define GPIO3_ALIAS1_NS_BASEADDR            (PERIPH_BRIDGE1_NS_BASEADDR + 0x1D000UL)
#define GPIO4_NS_BASEADDR                   (PERIPH_BRIDGE1_NS_BASEADDR + 0x1E000UL)
#define GPIO4_ALIAS1_NS_BASEADDR            (PERIPH_BRIDGE1_NS_BASEADDR + 0x1F000UL)

/* --- Secure (0x5008_0000 - 0x5009_F000) --- */
#define EDMA_0_MP_S_BASEADDR                (PERIPH_BRIDGE1_S_BASEADDR + 0x00000UL)
#define EDMA_0_CH0_S_BASEADDR               (PERIPH_BRIDGE1_S_BASEADDR + 0x01000UL)
#define EDMA_0_CH1_S_BASEADDR               (PERIPH_BRIDGE1_S_BASEADDR + 0x02000UL)
#define EDMA_0_CH2_S_BASEADDR               (PERIPH_BRIDGE1_S_BASEADDR + 0x03000UL)
#define EDMA_0_CH3_S_BASEADDR               (PERIPH_BRIDGE1_S_BASEADDR + 0x04000UL)
#define EDMA_0_CH4_S_BASEADDR               (PERIPH_BRIDGE1_S_BASEADDR + 0x05000UL)
#define EDMA_0_CH5_S_BASEADDR               (PERIPH_BRIDGE1_S_BASEADDR + 0x06000UL)
#define EDMA_0_CH6_S_BASEADDR               (PERIPH_BRIDGE1_S_BASEADDR + 0x07000UL)
#define EDMA_0_CH7_S_BASEADDR               (PERIPH_BRIDGE1_S_BASEADDR + 0x08000UL)
#define EDMA_0_CH8_S_BASEADDR               (PERIPH_BRIDGE1_S_BASEADDR + 0x09000UL)
#define EDMA_0_CH9_S_BASEADDR               (PERIPH_BRIDGE1_S_BASEADDR + 0x0A000UL)
#define EDMA_0_CH10_S_BASEADDR              (PERIPH_BRIDGE1_S_BASEADDR + 0x0B000UL)
#define EDMA_0_CH11_S_BASEADDR              (PERIPH_BRIDGE1_S_BASEADDR + 0x0C000UL)
#define EDMA_0_CH12_S_BASEADDR              (PERIPH_BRIDGE1_S_BASEADDR + 0x0D000UL)
#define EDMA_0_CH13_S_BASEADDR              (PERIPH_BRIDGE1_S_BASEADDR + 0x0E000UL)
#define EDMA_0_CH14_S_BASEADDR              (PERIPH_BRIDGE1_S_BASEADDR + 0x0F000UL)
#define EDMA_0_CH15_S_BASEADDR              (PERIPH_BRIDGE1_S_BASEADDR + 0x10000UL)
#define LP_FLEXCOMM0_S_BASEADDR             (PERIPH_BRIDGE1_S_BASEADDR + 0x12000UL)
#define LP_FLEXCOMM1_S_BASEADDR             (PERIPH_BRIDGE1_S_BASEADDR + 0x13000UL)
#define LP_FLEXCOMM2_S_BASEADDR             (PERIPH_BRIDGE1_S_BASEADDR + 0x14000UL)
#define LP_FLEXCOMM3_S_BASEADDR             (PERIPH_BRIDGE1_S_BASEADDR + 0x15000UL)
#define GPIO0_S_BASEADDR                    (PERIPH_BRIDGE1_S_BASEADDR + 0x16000UL)
#define GPIO0_ALIAS1_S_BASEADDR             (PERIPH_BRIDGE1_S_BASEADDR + 0x17000UL)
#define GPIO1_S_BASEADDR                    (PERIPH_BRIDGE1_S_BASEADDR + 0x18000UL)
#define GPIO1_ALIAS1_S_BASEADDR             (PERIPH_BRIDGE1_S_BASEADDR + 0x19000UL)
#define GPIO2_S_BASEADDR                    (PERIPH_BRIDGE1_S_BASEADDR + 0x1A000UL)
#define GPIO2_ALIAS1_S_BASEADDR             (PERIPH_BRIDGE1_S_BASEADDR + 0x1B000UL)
#define GPIO3_S_BASEADDR                    (PERIPH_BRIDGE1_S_BASEADDR + 0x1C000UL)
#define GPIO3_ALIAS1_S_BASEADDR             (PERIPH_BRIDGE1_S_BASEADDR + 0x1D000UL)
#define GPIO4_S_BASEADDR                    (PERIPH_BRIDGE1_S_BASEADDR + 0x1E000UL)
#define GPIO4_ALIAS1_S_BASEADDR             (PERIPH_BRIDGE1_S_BASEADDR + 0x1F000UL)

/* ============================================================================
 * 5. Peripheral Bridge 2 (PBRG2) — Non-Secure & Secure Base Addresses
 * ============================================================================ */

/* --- Non-Secure (0x400A_0000 - 0x400B_7000) --- */
#define EDMA_1_MP_NS_BASEADDR               (PERIPH_BRIDGE2_NS_BASEADDR + 0x00000UL)
#define EDMA_1_CH0_NS_BASEADDR              (PERIPH_BRIDGE2_NS_BASEADDR + 0x01000UL)
#define EDMA_1_CH1_NS_BASEADDR              (PERIPH_BRIDGE2_NS_BASEADDR + 0x02000UL)
#define EDMA_1_CH2_NS_BASEADDR              (PERIPH_BRIDGE2_NS_BASEADDR + 0x03000UL)
#define EDMA_1_CH3_NS_BASEADDR              (PERIPH_BRIDGE2_NS_BASEADDR + 0x04000UL)
#define EDMA_1_CH4_NS_BASEADDR              (PERIPH_BRIDGE2_NS_BASEADDR + 0x05000UL)
#define EDMA_1_CH5_NS_BASEADDR              (PERIPH_BRIDGE2_NS_BASEADDR + 0x06000UL)
#define EDMA_1_CH6_NS_BASEADDR              (PERIPH_BRIDGE2_NS_BASEADDR + 0x07000UL)
#define EDMA_1_CH7_NS_BASEADDR              (PERIPH_BRIDGE2_NS_BASEADDR + 0x08000UL)
#define LP_FLEXCOMM4_NS_BASEADDR            (PERIPH_BRIDGE2_NS_BASEADDR + 0x14000UL)
#define LP_FLEXCOMM5_NS_BASEADDR            (PERIPH_BRIDGE2_NS_BASEADDR + 0x15000UL)
#define LP_FLEXCOMM6_NS_BASEADDR            (PERIPH_BRIDGE2_NS_BASEADDR + 0x16000UL)
#define LP_FLEXCOMM7_NS_BASEADDR            (PERIPH_BRIDGE2_NS_BASEADDR + 0x17000UL)

/* --- Secure (0x500A_0000 - 0x500B_7000) --- */
#define EDMA_1_MP_S_BASEADDR                (PERIPH_BRIDGE2_S_BASEADDR + 0x00000UL)
#define EDMA_1_CH0_S_BASEADDR               (PERIPH_BRIDGE2_S_BASEADDR + 0x01000UL)
#define EDMA_1_CH1_S_BASEADDR               (PERIPH_BRIDGE2_S_BASEADDR + 0x02000UL)
#define EDMA_1_CH2_S_BASEADDR               (PERIPH_BRIDGE2_S_BASEADDR + 0x03000UL)
#define EDMA_1_CH3_S_BASEADDR               (PERIPH_BRIDGE2_S_BASEADDR + 0x04000UL)
#define EDMA_1_CH4_S_BASEADDR               (PERIPH_BRIDGE2_S_BASEADDR + 0x05000UL)
#define EDMA_1_CH5_S_BASEADDR               (PERIPH_BRIDGE2_S_BASEADDR + 0x06000UL)
#define EDMA_1_CH6_S_BASEADDR               (PERIPH_BRIDGE2_S_BASEADDR + 0x07000UL)
#define EDMA_1_CH7_S_BASEADDR               (PERIPH_BRIDGE2_S_BASEADDR + 0x08000UL)
#define LP_FLEXCOMM4_S_BASEADDR             (PERIPH_BRIDGE2_S_BASEADDR + 0x14000UL)
#define LP_FLEXCOMM5_S_BASEADDR             (PERIPH_BRIDGE2_S_BASEADDR + 0x15000UL)
#define LP_FLEXCOMM6_S_BASEADDR             (PERIPH_BRIDGE2_S_BASEADDR + 0x16000UL)
#define LP_FLEXCOMM7_S_BASEADDR             (PERIPH_BRIDGE2_S_BASEADDR + 0x17000UL)

/* ============================================================================
 * 6. Peripheral Bridge 3 (PBRG3) — Non-Secure & Secure Base Addresses
 * ============================================================================ */

/* --- Non-Secure (0x400C_0000 - 0x400D_8000) --- */
#define EWM0_NS_BASEADDR                    (PERIPH_BRIDGE3_NS_BASEADDR + 0x00000UL)
#define CMX_PERFMON0_NS_BASEADDR            (PERIPH_BRIDGE3_NS_BASEADDR + 0x01000UL)
#define CRC0_NS_BASEADDR                    (PERIPH_BRIDGE3_NS_BASEADDR + 0x0B000UL)
#define PWM0_NS_BASEADDR                    (PERIPH_BRIDGE3_NS_BASEADDR + 0x0E000UL)
#define QDC0_NS_BASEADDR                    (PERIPH_BRIDGE3_NS_BASEADDR + 0x0F000UL)
#define PWM1_NS_BASEADDR                    (PERIPH_BRIDGE3_NS_BASEADDR + 0x10000UL)
#define QDC1_NS_BASEADDR                    (PERIPH_BRIDGE3_NS_BASEADDR + 0x11000UL)
#define EVTG0_NS_BASEADDR                   (PERIPH_BRIDGE3_NS_BASEADDR + 0x12000UL)
#define CAN0_NS_BASEADDR                    (PERIPH_BRIDGE3_NS_BASEADDR + 0x14000UL)
#define CAN1_NS_BASEADDR                    (PERIPH_BRIDGE3_NS_BASEADDR + 0x18000UL)

/* --- Secure (0x500C_0000 - 0x500D_8000) --- */
#define EWM0_S_BASEADDR                     (PERIPH_BRIDGE3_S_BASEADDR + 0x00000UL)
#define CMX_PERFMON0_S_BASEADDR             (PERIPH_BRIDGE3_S_BASEADDR + 0x01000UL)
#define CRC0_S_BASEADDR                     (PERIPH_BRIDGE3_S_BASEADDR + 0x0B000UL)
#define PWM0_S_BASEADDR                     (PERIPH_BRIDGE3_S_BASEADDR + 0x0E000UL)
#define QDC0_S_BASEADDR                     (PERIPH_BRIDGE3_S_BASEADDR + 0x0F000UL)
#define PWM1_S_BASEADDR                     (PERIPH_BRIDGE3_S_BASEADDR + 0x10000UL)
#define QDC1_S_BASEADDR                     (PERIPH_BRIDGE3_S_BASEADDR + 0x11000UL)
#define EVTG0_S_BASEADDR                    (PERIPH_BRIDGE3_S_BASEADDR + 0x12000UL)
#define CAN0_S_BASEADDR                     (PERIPH_BRIDGE3_S_BASEADDR + 0x14000UL)
#define CAN1_S_BASEADDR                     (PERIPH_BRIDGE3_S_BASEADDR + 0x18000UL)

/* ============================================================================
 * 7. Peripheral Bridge 4 (PBRG4) — Non-Secure & Secure Base Addresses
 * ============================================================================ */

/* --- Non-Secure (0x4010_5000 - 0x4012_3000) --- */
#define FLEXIO0_NS_BASEADDR                 (PERIPH_BRIDGE4_NS_BASEADDR + 0x05000UL)
#define SAI0_NS_BASEADDR                    (PERIPH_BRIDGE4_NS_BASEADDR + 0x06000UL)
#define SAI1_NS_BASEADDR                    (PERIPH_BRIDGE4_NS_BASEADDR + 0x07000UL)
#define USBHS1_PHY_NS_BASEADDR              (PERIPH_BRIDGE4_NS_BASEADDR + 0x0A000UL)
#define USBHS1_NS_BASEADDR                  (PERIPH_BRIDGE4_NS_BASEADDR + 0x0B000UL)
#define MICFIL0_NS_BASEADDR                 (PERIPH_BRIDGE4_NS_BASEADDR + 0x0C000UL)
#define ADC0_NS_BASEADDR                    (PERIPH_BRIDGE4_NS_BASEADDR + 0x0D000UL)
#define ADC1_NS_BASEADDR                    (PERIPH_BRIDGE4_NS_BASEADDR + 0x0E000UL)
#define VREF0_NS_BASEADDR                   (PERIPH_BRIDGE4_NS_BASEADDR + 0x11000UL)
#define PORT0_NS_BASEADDR                   (PERIPH_BRIDGE4_NS_BASEADDR + 0x16000UL)
#define PORT1_NS_BASEADDR                   (PERIPH_BRIDGE4_NS_BASEADDR + 0x17000UL)
#define PORT2_NS_BASEADDR                   (PERIPH_BRIDGE4_NS_BASEADDR + 0x18000UL)
#define PORT3_NS_BASEADDR                   (PERIPH_BRIDGE4_NS_BASEADDR + 0x19000UL)
#define PORT4_NS_BASEADDR                   (PERIPH_BRIDGE4_NS_BASEADDR + 0x1A000UL)
#define AHBSC_NS_BASEADDR                   (PERIPH_BRIDGE4_NS_BASEADDR + 0x20000UL)
#define AHBSC_ALIAS1_NS_BASEADDR            (PERIPH_BRIDGE4_NS_BASEADDR + 0x21000UL)
#define AHBSC_ALIAS2_NS_BASEADDR            (PERIPH_BRIDGE4_NS_BASEADDR + 0x22000UL)
#define AHBSC_ALIAS3_NS_BASEADDR            (PERIPH_BRIDGE4_NS_BASEADDR + 0x23000UL)

/* --- Secure (0x5010_5000 - 0x5012_3000) --- */
#define FLEXIO0_S_BASEADDR                  (PERIPH_BRIDGE4_S_BASEADDR + 0x05000UL)
#define SAI0_S_BASEADDR                     (PERIPH_BRIDGE4_S_BASEADDR + 0x06000UL)
#define SAI1_S_BASEADDR                     (PERIPH_BRIDGE4_S_BASEADDR + 0x07000UL)
#define USBHS1_PHY_S_BASEADDR               (PERIPH_BRIDGE4_S_BASEADDR + 0x0A000UL)
#define USBHS1_S_BASEADDR                   (PERIPH_BRIDGE4_S_BASEADDR + 0x0B000UL)
#define MICFIL0_S_BASEADDR                  (PERIPH_BRIDGE4_S_BASEADDR + 0x0C000UL)
#define ADC0_S_BASEADDR                     (PERIPH_BRIDGE4_S_BASEADDR + 0x0D000UL)
#define ADC1_S_BASEADDR                     (PERIPH_BRIDGE4_S_BASEADDR + 0x0E000UL)
#define VREF0_S_BASEADDR                    (PERIPH_BRIDGE4_S_BASEADDR + 0x11000UL)
#define PORT0_S_BASEADDR                    (PERIPH_BRIDGE4_S_BASEADDR + 0x16000UL)
#define PORT1_S_BASEADDR                    (PERIPH_BRIDGE4_S_BASEADDR + 0x17000UL)
#define PORT2_S_BASEADDR                    (PERIPH_BRIDGE4_S_BASEADDR + 0x18000UL)
#define PORT3_S_BASEADDR                    (PERIPH_BRIDGE4_S_BASEADDR + 0x19000UL)
#define PORT4_S_BASEADDR                    (PERIPH_BRIDGE4_S_BASEADDR + 0x1A000UL)
#define AHBSC_S_BASEADDR                    (PERIPH_BRIDGE4_S_BASEADDR + 0x20000UL)
#define AHBSC_ALIAS1_S_BASEADDR             (PERIPH_BRIDGE4_S_BASEADDR + 0x21000UL)
#define AHBSC_ALIAS2_S_BASEADDR             (PERIPH_BRIDGE4_S_BASEADDR + 0x22000UL)
#define AHBSC_ALIAS3_S_BASEADDR             (PERIPH_BRIDGE4_S_BASEADDR + 0x23000UL)
/* ----------------------------------------------------------------------------
 * SYSCON0 Register Layout (Total Size: 0x1000 bytes / 4096 bytes)
 * ---------------------------------------------------------------------------- */
typedef struct {
    __VO uint32_t RESERVED0[4];          /*!< Offset: 0x000 - 0x00C (16 bytes) */
    __VO uint32_t AHBMATPRIO;            /*!< Offset: 0x010 - AHB Matrix Priority Control */
    __VO uint32_t RESERVED1[9];          /*!< Offset: 0x014 - 0x034 (36 bytes) */
    __VO uint32_t CPU0STCKCAL;           /*!< Offset: 0x038 - Secure CPU0 System Tick Calibration */
    __VO uint32_t CPU0NSTCKCAL;          /*!< Offset: 0x03C - Non-Secure CPU0 System Tick Calibration */
    __VO uint32_t RESERVED2[2];          /*!< Offset: 0x040 - 0x044 (8 bytes) */
    __VO uint32_t NMISRC;                /*!< Offset: 0x048 - NMI Source Select */
    __VO uint32_t RESERVED3[45];         /*!< Offset: 0x04C - 0x0FC (180 bytes) */

    /* Peripheral Reset Control (0x100 - 0x14C) */
    __VO uint32_t PRESETCTRL[4];         /*!< Offset: 0x100 - 0x10C - Peripheral Reset Control 0..3 */
    __VO uint32_t RESERVED4[4];          /*!< Offset: 0x110 - 0x11C (16 bytes) */
    __VO uint32_t PRESETCTRLSET[4];      /*!< Offset: 0x120 - 0x12C - Peripheral Reset Control Set 0..3 */
    __VO uint32_t RESERVED5[4];          /*!< Offset: 0x130 - 0x13C (16 bytes) */
    __VO uint32_t PRESETCTRLCLR[4];      /*!< Offset: 0x140 - 0x14C - Peripheral Reset Control Clear 0..3 */
    __VO uint32_t RESERVED6[44];         /*!< Offset: 0x150 - 0x1FC (176 bytes) */

    /* AHB Clock Control (0x200 - 0x24C) */
    __VO uint32_t AHBCLKCTRL[4];         /*!< Offset: 0x200 - 0x20C - AHB Clock Control 0..3 */
    __VO uint32_t RESERVED7[4];          /*!< Offset: 0x210 - 0x21C (16 bytes) */
    __VO uint32_t AHBCLKCTRLSET[4];      /*!< Offset: 0x220 - 0x22C - AHB Clock Control Set 0..3 */
    __VO uint32_t RESERVED8[4];          /*!< Offset: 0x230 - 0x23C (16 bytes) */
    __VO uint32_t AHBCLKCTRLCLR[4];      /*!< Offset: 0x240 - 0x24C - AHB Clock Control Clear 0..3 */
    __VO uint32_t RESERVED9[4];          /*!< Offset: 0x250 - 0x25C (16 bytes) */

    /* Clock Source Selects (0x260 - 0x2CC) */
    __VO uint32_t SYSTICKCLKSEL0;        /*!< Offset: 0x260 - CPU0 System Tick Timer Source Select */
    __VO uint32_t RESERVED10[1];         /*!< Offset: 0x264 (4 bytes) */
    __VO uint32_t TRACECLKSEL;           /*!< Offset: 0x268 - Trace Clock Source Select */
    __VO uint32_t CTIMERCLKSEL[5];       /*!< Offset: 0x26C - 0x27C - CTIMER Clock Source Select 0..4 */
    __VO uint32_t RESERVED11[2];         /*!< Offset: 0x280 - 0x284 (8 bytes) */
    __VO uint32_t CLKOUTSEL;             /*!< Offset: 0x288 - CLKOUT Clock Source Select */
    __VO uint32_t RESERVED12[6];         /*!< Offset: 0x28C - 0x2A0 (24 bytes) */
    __VO uint32_t ADC0CLKSEL;            /*!< Offset: 0x2A4 - ADC0 Clock Source Select */
    __VO uint32_t RESERVED13[2];         /*!< Offset: 0x2A8 - 0x2AC (8 bytes) */
    __VO uint32_t FCCLKSEL[8];           /*!< Offset: 0x2B0 - 0x2CC - LP_FLEXCOMM Clock Source Select 0..7 */
    __VO uint32_t RESERVED14[12];        /*!< Offset: 0x2D0 - 0x2FC (48 bytes) */

    /* Clock Dividers & Memory Control (0x300 - 0x468) */
    __VO uint32_t SYSTICKCLKDIV0;        /*!< Offset: 0x300 - CPU0 System Tick Timer Divider */
    __VO uint32_t RESERVED15[1];         /*!< Offset: 0x304 (4 bytes) */
    __VO uint32_t TRACECLKDIV;           /*!< Offset: 0x308 - TRACE Clock Divider */
    __VO uint32_t RESERVED16[27];        /*!< Offset: 0x30C - 0x374 (108 bytes) */
    __VO uint32_t SLOWCLKDIV;            /*!< Offset: 0x378 - SLOW_CLK Clock Divider */
    __VO uint32_t RESERVED17[1];         /*!< Offset: 0x37C (4 bytes) */
    __VO uint32_t AHBCLKDIV;             /*!< Offset: 0x380 - System Clock Divider */
    __VO uint32_t CLKOUTDIV;             /*!< Offset: 0x384 - CLKOUT Clock Divider */
    __VO uint32_t FROHFDIV;              /*!< Offset: 0x388 - FRO_HF_DIV Clock Divider */
    __VO uint32_t WDT0CLKDIV;            /*!< Offset: 0x38C - WDT0 Clock Divider */
    __VO uint32_t RESERVED18[1];         /*!< Offset: 0x390 (4 bytes) */
    __VO uint32_t ADC0CLKDIV;            /*!< Offset: 0x394 - ADC0 Clock Divider */
    __VO uint32_t RESERVED19[11];        /*!< Offset: 0x398 - 0x3C0 (44 bytes) */
    __VO uint32_t PLLCLKDIV;             /*!< Offset: 0x3C4 - PLL Clock Divider */
    __VO uint32_t RESERVED20[2];         /*!< Offset: 0x3C8 - 0x3CC (8 bytes) */
    __VO uint32_t CTIMERCLKDIV[5];       /*!< Offset: 0x3D0 - 0x3E0 - CTimer Clock Divider 0..4 */
    __VO uint32_t PLL1CLK0DIV;           /*!< Offset: 0x3E4 - PLL1 Clock 0 Divider */
    __VO uint32_t PLL1CLK1DIV;           /*!< Offset: 0x3E8 - PLL1 Clock 1 Divider */
    __VO uint32_t RESERVED21[1];         /*!< Offset: 0x3EC (4 bytes) */
    __VO uint32_t UTICKCLKDIV;           /*!< Offset: 0x3F0 - UTICK Clock Divider */
    __VO uint32_t CLKOUT_FRGCTRL;        /*!< Offset: 0x3F4 - CLKOUT FRG Control */
    __VO uint32_t RESERVED22[1];         /*!< Offset: 0x3F8 (4 bytes) */
    __VO uint32_t CLKUNLOCK;             /*!< Offset: 0x3FC - Clock Configuration Unlock */
    __VO uint32_t NVM_CTRL;              /*!< Offset: 0x400 - NVM Control */
    __VO uint32_t ROMCR;                 /*!< Offset: 0x404 - ROM Wait State */
    __VO uint32_t RESERVED23[3];         /*!< Offset: 0x408 - 0x410 (12 bytes) */
    __VO uint32_t SmartDMAINT;           /*!< Offset: 0x414 - SmartDMA Interrupt Hijack */
    __VO uint32_t RESERVED24[19];        /*!< Offset: 0x418 - 0x460 (76 bytes) */
    __VO uint32_t ADC1CLKSEL;            /*!< Offset: 0x464 - ADC1 Clock Source Select */
    __VO uint32_t ADC1CLKDIV;            /*!< Offset: 0x468 - ADC1 Clock Divider */
    __VO uint32_t RESERVED25[48];        /*!< Offset: 0x46C - 0x528 (192 bytes) */

    /* Peripheral Functional Clocks & Comparators (0x52C - 0x60C) */
    __VO uint32_t PLLCLKDIVSEL;          /*!< Offset: 0x52C - PLL Clock Divider Clock Selection */
    __VO uint32_t I3C0FCLKSEL;           /*!< Offset: 0x530 - I3C0 Functional Clock Selection */
    __VO uint32_t RESERVED26[3];         /*!< Offset: 0x534 - 0x53C (12 bytes) */
    __VO uint32_t I3C0FCLKDIV;           /*!< Offset: 0x540 - I3C0 Functional Clock FCLK Divider */
    __VO uint32_t RESERVED27[1];         /*!< Offset: 0x544 (4 bytes) */
    __VO uint32_t MICFILFCLKSEL;         /*!< Offset: 0x548 - MICFIL Clock Selection */
    __VO uint32_t MICFILFCLKDIV;         /*!< Offset: 0x54C - MICFIL Clock Division */
    __VO uint32_t RESERVED28[4];         /*!< Offset: 0x550 - 0x55C (16 bytes) */
    __VO uint32_t FLEXIOCLKSEL;          /*!< Offset: 0x560 - FLEXIO Clock Selection */
    __VO uint32_t FLEXIOCLKDIV;          /*!< Offset: 0x564 - FLEXIO Function Clock Divider */
    __VO uint32_t RESERVED29[14];        /*!< Offset: 0x568 - 0x59C (56 bytes) */
    __VO uint32_t FLEXCAN0CLKSEL;        /*!< Offset: 0x5A0 - FLEXCAN0 Clock Selection */
    __VO uint32_t FLEXCAN0CLKDIV;        /*!< Offset: 0x5A4 - FLEXCAN0 Function Clock Divider */
    __VO uint32_t FLEXCAN1CLKSEL;        /*!< Offset: 0x5A8 - FLEXCAN1 Clock Selection */
    __VO uint32_t FLEXCAN1CLKDIV;        /*!< Offset: 0x5AC - FLEXCAN1 Function Clock Divider */
    __VO uint32_t RESERVED30[9];         /*!< Offset: 0x5B0 - 0x5D0 (36 bytes) */
    __VO uint32_t EWM0CLKSEL;            /*!< Offset: 0x5D4 - EWM0 Clock Selection */
    __VO uint32_t WDT1CLKSEL;            /*!< Offset: 0x5D8 - WDT1 Clock Selection */
    __VO uint32_t WDT1CLKDIV;            /*!< Offset: 0x5DC - WDT1 Function Clock Divider */
    __VO uint32_t OSTIMERCLKSEL;         /*!< Offset: 0x5E0 - OSTIMER Clock Selection */
    __VO uint32_t RESERVED31[3];         /*!< Offset: 0x5E4 - 0x5EC (12 bytes) */
    __VO uint32_t CMP0FCLKSEL;           /*!< Offset: 0x5F0 - CMP0 Function Clock Selection */
    __VO uint32_t CMP0FCLKDIV;           /*!< Offset: 0x5F4 - CMP0 Function Clock Divider */
    __VO uint32_t CMP0RRCLKSEL;          /*!< Offset: 0x5F8 - CMP0 Round Robin Clock Selection */
    __VO uint32_t CMP0RRCLKDIV;          /*!< Offset: 0x5FC - CMP0 Round Robin Clock Divider */
    __VO uint32_t CMP1FCLKSEL;           /*!< Offset: 0x600 - CMP1 Function Clock Selection */
    __VO uint32_t CMP1FCLKDIV;           /*!< Offset: 0x604 - CMP1 Function Clock Divider */
    __VO uint32_t CMP1RRCLKSEL;          /*!< Offset: 0x608 - CMP1 Round Robin Clock Source Select */
    __VO uint32_t CMP1RRCLKDIV;          /*!< Offset: 0x60C - CMP1 Round Robin Clock Division */
    __VO uint32_t RESERVED32[127];       /*!< Offset: 0x610 - 0x808 (508 bytes) */

    /* CPU Status, Cache, Flexcomm & SAI Clocks (0x80C - 0xA18) */
    __VO const uint32_t CPUSTAT;         /*!< Offset: 0x80C - CPU Status (Read-Only) */
    __VO uint32_t RESERVED33[5];         /*!< Offset: 0x810 - 0x820 (20 bytes) */
    __VO uint32_t LPCAC_CTRL;            /*!< Offset: 0x824 - LPCAC Control */
    __VO uint32_t RESERVED34[10];        /*!< Offset: 0x828 - 0x84C (40 bytes) */
    __VO uint32_t FLEXCOMMCLKDIV[8];     /*!< Offset: 0x850 - 0x86C - LP_FLEXCOMM Clock Divider 0..7 */
    __VO uint32_t RESERVED35[2];         /*!< Offset: 0x870 - 0x874 (8 bytes) */
    __VO uint32_t UTICKCLKSEL;           /*!< Offset: 0x878 - UTICK Function Clock Source Select */
    __VO uint32_t RESERVED36[1];         /*!< Offset: 0x87C (4 bytes) */
    __VO uint32_t SAI0CLKSEL;            /*!< Offset: 0x880 - SAI0 Function Clock Source Select */
    __VO uint32_t SAI1CLKSEL;            /*!< Offset: 0x884 - SAI1 Function Clock Source Select */
    __VO uint32_t SAI0CLKDIV;            /*!< Offset: 0x888 - SAI0 Function Clock Division */
    __VO uint32_t SAI1CLKDIV;            /*!< Offset: 0x88C - SAI1 Function Clock Division */
    __VO uint32_t RESERVED37[98];        /*!< Offset: 0x890 - 0xA14 (392 bytes) */
    __VO uint32_t CLOCK_CTRL;            /*!< Offset: 0xA18 - Clock Control */
    __VO uint32_t RESERVED38[69];        /*!< Offset: 0xA1C - 0xB2C (276 bytes) */

    /* I3C1 & Gray-to-Binary Converter (0xB30 - 0xB6C) */
    __VO uint32_t I3C1FCLKSEL;           /*!< Offset: 0xB30 - I3C1 Functional Clock Selection */
    __VO uint32_t RESERVED39[3];         /*!< Offset: 0xB34 - 0xB3C (12 bytes) */
    __VO uint32_t I3C1FCLKDIV;           /*!< Offset: 0xB40 - I3C1 Functional Clock FCLK Divider */
    __VO uint32_t RESERVED40[7];         /*!< Offset: 0xB44 - 0xB5C (28 bytes) */
    __VO uint32_t GRAY_CODE_LSB;         /*!< Offset: 0xB60 - Gray to Binary Converter Gray code[31:0] */
    __VO uint32_t GRAY_CODE_MSB;         /*!< Offset: 0xB64 - Gray to Binary Converter Gray code[41:32] */
    __VO const uint32_t BINARY_CODE_LSB; /*!< Offset: 0xB68 - Gray to Binary Converter Binary Code[31:0] (RO) */
    __VO const uint32_t BINARY_CODE_MSB; /*!< Offset: 0xB6C - Gray to Binary Converter Binary Code[41:32] (RO) */
    __VO uint32_t RESERVED41[165];       /*!< Offset: 0xB70 - 0xE00 (660 bytes) */

    /* Clock Gating Override, PWM, CTIMER & ECC (0xE04 - 0xE44) */
    __VO uint32_t AUTOCLKGATEOVERRIDE;   /*!< Offset: 0xE04 - Control Automatic Clock Gating */
    __VO uint32_t RESERVED42[9];         /*!< Offset: 0xE08 - 0xE28 (36 bytes) */
    __VO uint32_t AUTOCLKGATEOVERRIDEC;  /*!< Offset: 0xE2C - Control Automatic Clock Gating C */
    __VO uint32_t RESERVED43[2];         /*!< Offset: 0xE30 - 0xE34 (8 bytes) */
    __VO uint32_t PWM0SUBCTL;            /*!< Offset: 0xE38 - PWM0 Submodule Control */
    __VO uint32_t PWM1SUBCTL;            /*!< Offset: 0xE3C - PWM1 Submodule Control */
    __VO uint32_t CTIMERGLOBALSTARTEN;   /*!< Offset: 0xE40 - CTIMER Global Start Enable */
    __VO uint32_t ECC_ENABLE_CTRL;       /*!< Offset: 0xE44 - RAM ECC Enable Control */
    __VO uint32_t RESERVED44[106];       /*!< Offset: 0xE48 - 0xFEC (424 bytes) */

    /* Device Identification (0xFF0 - 0xFFC) */
    __VO const uint32_t JTAG_ID;         /*!< Offset: 0xFF0 - JTAG Chip ID (Read-Only) */
    __VO const uint32_t DEVICE_TYPE;     /*!< Offset: 0xFF4 - Device Type (Read-Only) */
    __VO const uint32_t DEVICE_ID0;      /*!< Offset: 0xFF8 - Device ID (Read-Only) */
    __VO const uint32_t DIEID;           /*!< Offset: 0xFFC - Chip Revision ID and Number (Read-Only) */
} SYSCON_RegDef_t;

/* ----------------------------------------------------------------------------
 * Peripheral Pointer Definitions
 * ---------------------------------------------------------------------------- */
#define SYSCON0_NS              ((SYSCON_RegDef_t *) SYSCON0_NS_BASE)
#define SYSCON0_S               ((SYSCON_RegDef_t *) SYSCON0_S_BASE)
#define SYSCON0                 ((SYSCON_RegDef_t *) SYSCON0_S_BASE)

static inline SYSCON_RegDef_t *SYSCON_GetSyscon(const void *pPeriph)
{
    return ((uintptr_t)pPeriph & TRUSTZONE_SEC_ALIAS_BIT) ? SYSCON0_S : SYSCON0_NS;
}

/* ============================================================================
 * GPIO PERIPHERAL REGISTER MAP STRUCTURE
 * ============================================================================ */
typedef struct {
    __VO uint32_t VERID;        /* 0x000: Version ID Register */
    __VO uint32_t PRAM;         /* 0x004: Parameter Register */
    __VO uint32_t RESERV;       /* 0x008: Reserved */
    __VO uint32_t LOCK;         /* 0x00C: Lock Register */
    __VO uint32_t PCNS;         /* 0x010: Pin Control Non-Secure Register */
    __VO uint32_t ICNS;         /* 0x014: Interrupt Control Non-Secure Register */
    __VO uint32_t PCNP;         /* 0x018: Pin Control Non-Privilege Register */
    __VO uint32_t ICNP;         /* 0x01C: Interrupt Control Non-Privilege Register */
    __VO uint32_t RESERV2[8];   /* 0x020 - 0x03C: Reserved (32 bytes) */
    __VO uint32_t PDOR;         /* 0x040: Port Data Output Register */
    __VO uint32_t PSOR;         /* 0x044: Port Set Output Register (Write 1 sets pin HIGH) */
    __VO uint32_t PCOR;         /* 0x048: Port Clear Output Register (Write 1 clears pin LOW) */
    __VO uint32_t PTOR;         /* 0x04C: Port Toggle Output Register (Write 1 toggles pin) */
    __VO uint32_t PDIR;         /* 0x050: Port Data Input Register */
    __VO uint32_t PDDR;         /* 0x054: Port Data Direction Register (0 = Input, 1 = Output) */
    __VO uint32_t PIDR;         /* 0x058: Port Input Disable Register */
    __VO uint32_t RESERV3;      /* 0x05C: Reserved */
    __VO uint8_t  PDR[32];      /* 0x060 - 0x07F: Pin Data Registers (byte-accessible) */
    __VO uint32_t ICR[32];      /* 0x080 - 0x0FC: Interrupt Control Registers */
    __VO uint32_t GICLR;        /* 0x100: Global Interrupt Control Low Register */
    __VO uint32_t GICHR;        /* 0x104: Global Interrupt Control High Register */
    __VO uint32_t RESERV4[6];   /* 0x108 - 0x11C: Reserved (24 bytes) */
    __VO uint32_t ISFR[2];      /* 0x120 - 0x124: Interrupt Status Flag Registers */
} GPIO_RegDef_t;

/* ============================================================================
 * GPIO Pointer Definitions (Non-Secure & Secure)
 * ============================================================================ */
#define GPIO0_NS                    ((GPIO_RegDef_t *) GPIO0_NS_BASEADDR)
#define GPIO1_NS                    ((GPIO_RegDef_t *) GPIO1_NS_BASEADDR)
#define GPIO2_NS                    ((GPIO_RegDef_t *) GPIO2_NS_BASEADDR)
#define GPIO3_NS                    ((GPIO_RegDef_t *) GPIO3_NS_BASEADDR)
#define GPIO4_NS                    ((GPIO_RegDef_t *) GPIO4_NS_BASEADDR)
#define GPIO5_NS                    ((GPIO_RegDef_t *) GPIO5_NS_BASEADDR)

#define GPIO0_S                     ((GPIO_RegDef_t *) GPIO0_S_BASEADDR)
#define GPIO1_S                     ((GPIO_RegDef_t *) GPIO1_S_BASEADDR)
#define GPIO2_S                     ((GPIO_RegDef_t *) GPIO2_S_BASEADDR)
#define GPIO3_S                     ((GPIO_RegDef_t *) GPIO3_S_BASEADDR)
#define GPIO4_S                     ((GPIO_RegDef_t *) GPIO4_S_BASEADDR)
#define GPIO5_S                     ((GPIO_RegDef_t *) GPIO5_S_BASEADDR)


/* ============================================================================
 * PORT Register Layout (Offsets 0x000 - 0x0FC)
 * ============================================================================ */
typedef struct {
	__VO uint32_t VERID;          /*!< Offset: 0x000 - Version ID (Read-Only) */
	__VO uint32_t RESERVED0[3];         /*!< Offset: 0x004 - 0x00C (12 bytes) */
	__VO uint32_t GPCLR;                /*!< Offset: 0x010 - Global Pin Control Low */
	__VO uint32_t GPCHR;                /*!< Offset: 0x014 - Global Pin Control High */
	__VO uint32_t RESERVED1[2];         /*!< Offset: 0x018 - 0x01C (8 bytes) */
	__VO uint32_t CONFIG;               /*!< Offset: 0x020 - Configuration */
	__VO uint32_t RESERVED2[7];         /*!< Offset: 0x024 - 0x03C (28 bytes) */
	__VO uint32_t EDFR;           /*!< Offset: 0x040 - EFT Detect Flag (Read-Only) */
	__VO uint32_t EDIER;                /*!< Offset: 0x044 - EFT Detect Interrupt Enable */
	__VO uint32_t EDCR;                 /*!< Offset: 0x048 - EFT Detect Clear */
	__VO uint32_t RESERVED3[5];         /*!< Offset: 0x04C - 0x05C (20 bytes) */
    __VO uint32_t CALIB0;               /*!< Offset: 0x060 - Calibration 0 */
    __VO uint32_t CALIB1;               /*!< Offset: 0x064 - Calibration 1 */
    __VO uint32_t RESERVED4[6];         /*!< Offset: 0x068 - 0x07C (24 bytes) */
    __VO uint32_t PCR[32];              /*!< Offset: 0x080 - 0x0FC - Pin Control Registers 0..31 */
} PORT_RegDef_t;

/* ============================================================================
 * PORT Pointer Definitions (Non-Secure & Secure)
 * ============================================================================ */
#define PORT0_NS                    ((PORT_RegDef_t *) PORT0_NS_BASEADDR)
#define PORT1_NS                    ((PORT_RegDef_t *) PORT1_NS_BASEADDR)
#define PORT2_NS                    ((PORT_RegDef_t *) PORT2_NS_BASEADDR)
#define PORT3_NS                    ((PORT_RegDef_t *) PORT3_NS_BASEADDR)
#define PORT4_NS                    ((PORT_RegDef_t *) PORT4_NS_BASEADDR)
#define PORT5_NS                    ((PORT_RegDef_t *) PORT5_NS_BASEADDR)

#define PORT0_S                     ((PORT_RegDef_t *) PORT0_S_BASEADDR)
#define PORT1_S                     ((PORT_RegDef_t *) PORT1_S_BASEADDR)
#define PORT2_S                     ((PORT_RegDef_t *) PORT2_S_BASEADDR)
#define PORT3_S                     ((PORT_RegDef_t *) PORT3_S_BASEADDR)
#define PORT4_S                     ((PORT_RegDef_t *) PORT4_S_BASEADDR)
#define PORT5_S                     ((PORT_RegDef_t *) PORT5_S_BASEADDR)


#define HIGH 						(1U)
#define LOW 						(0U)
#define SET 						HIGH
#define CLEAR 						LOW
#define ENABLE						SET
#define DISABLE						CLEAR


#include <mcxn236_gpio.h>
#include <mcxn236_port.h>

#endif /* MCXN236_H_ */
