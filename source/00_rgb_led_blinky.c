/*
 * main.c
 *
 *  Created on: Dec 3, 2026
 *      Author: nagen
 *
 * ============================================================================
 * APPLICATION OVERVIEW: Bare-Metal RGB LED Sequencer (NXP FRDM-MCXN236)
 * ============================================================================
 * Target MCU   : NXP MCXN236VDFT (Arm Cortex-M33 @ 150 MHz, TrustZone-M)
 * Board        : FRDM-MCXN236 (User RGB LED D13, Active-Low)
 * Description  : Pure register-level bare-metal driver (zero HAL/SDK) that
 *                enables peripheral clocks/resets via SYSCON, routes physical
 *                pins via PORT4, and sequentially toggles Blue -> Red -> Green
 *                using GPIO4 atomic toggle registers.
 *
 * ============================================================================
 * BOARD HARDWARE MAPPING (UM12041)
 * ============================================================================
 *  - Blue LED  : P4_17 (PORT4 Pin 17 / GPIO4 Pin 17) — Active Low (0 = ON, 1 = OFF)
 *  - Red LED   : P4_18 (PORT4 Pin 18 / GPIO4 Pin 18) — Active Low (0 = ON, 1 = OFF)
 *  - Green LED : P4_19 (PORT4 Pin 19 / GPIO4 Pin 19) — Active Low (0 = ON, 1 = OFF)
 *
 * ============================================================================
 * NXP MCXN23x ARCHITECTURAL NOTES (MCXN23xRM)
 * ============================================================================
 * 1. TrustZone-M Memory Aliasing (Boot State = Secure):
 *    - Cortex-M33 boots in Secure state by default. Peripherals must be
 *      accessed via the Secure Peripheral Bridge 0 alias (0x5000_0000) rather
 *      than the Non-Secure alias (0x4000_0000) unless SAU/AHBSC is configured.
 *
 * 2. 3-Layer Hardware Dependency Sequence:
 *    - Step 1 [SYSCON] : Gate peripheral bus clocks ON via AHBCLKCTRLSET0
 *                        (offset 0x220) and release peripheral resets via
 *                        PRESETCTRLCLR0 (offset 0x140).
 *                        * Bit 17 = PORT4 / PORT4_RST
 *                        * Bit 23 = GPIO4 / GPIO4_RST
 *    - Step 2 [PORT4]  : Decoupled pin-mux controller (base 0x5011_A000).
 *                        Configure PCR[n] bits [11:8] (MUX = 0000b) for ALT0
 *                        (GPIO). Note: For input pins, PCR[n] bit 12 (IBE)
 *                        must also be set to 1 to enable the input buffer.
 *    - Step 3 [GPIO4]  : Digital I/O logic engine (base 0x5009_E000).
 *                        Pre-load output latches HIGH via PSOR (offset 0x44)
 *                        BEFORE enabling output drivers in PDDR (offset 0x54)
 *                        to prevent an active-low startup glitch, then toggle
 *                        atomically via PTOR (offset 0x4C).
 *
 * 3. Atomic Write-Only Helper Registers:
 *    - AHBCLKCTRLSET0, PRESETCTRLCLR0, PSOR, PCOR, and PTOR are write-1-to-act
 *      registers. Always use direct assignment (=), never read-modify-write (|=).
 * ============================================================================
 */

#include <stdint.h>

/* ============================================================================
 * PERIPHERAL BUS & SYSTEM CONTROLLER (SYSCON) DEFINITIONS
 * ============================================================================ */
#define PERIPH_BRIDGE0_BASEADDR     0x50000000U  /* Secure peripheral bus alias */

#define SYSCON_BASEADDR             (PERIPH_BRIDGE0_BASEADDR + 0x000000U)
#define PRESETCTRLCLR0              (*(volatile uint32_t *)(SYSCON_BASEADDR + 0x140U)) /* Write 1 to clear reset in PRESETCTRL0 */
#define AHBCLKCTRLSET0              (*(volatile uint32_t *)(SYSCON_BASEADDR + 0x220U)) /* Write 1 to enable clock in AHBCLKCTRL0 */

#define SYSCON_PORT4_BIT            17U          /* Bit 17 in AHBCLKCTRL0 & PRESETCTRL0 */
#define SYSCON_GPIO4_BIT            23U          /* Bit 23 in AHBCLKCTRL0 & PRESETCTRL0 */

/* ============================================================================
 * PORT4 (PIN MULTIPLEXING) & GPIO4 (DIGITAL I/O) BASE ADDRESSES
 * ============================================================================ */
#define GPIO4_BASEADDR              (PERIPH_BRIDGE0_BASEADDR + 0x09E000U) /* GPIO4 Slot 30 */
#define PORT4_BASEADDR              (PERIPH_BRIDGE0_BASEADDR + 0x11A000U) /* PORT4 Slot 25 */

/* Pin Control Registers: PCR[n] offset = 0x80 + (n * 4) */
#define PORT4_PCR17                 (*(volatile uint32_t *)(PORT4_BASEADDR + 0xC4U)) /* P4_17 (Blue LED)  */
#define PORT4_PCR18                 (*(volatile uint32_t *)(PORT4_BASEADDR + 0xC8U)) /* P4_18 (Red LED)   */
#define PORT4_PCR19                 (*(volatile uint32_t *)(PORT4_BASEADDR + 0xCCU)) /* P4_19 (Green LED) */

/* RGB LED Pin Bit Masks on GPIO4 */
#define LED_BLUE_PIN                17U
#define LED_RED_PIN                 18U
#define LED_GREEN_PIN               19U

/* ============================================================================
 * GPIO PERIPHERAL REGISTER MAP STRUCTURE
 * ============================================================================ */
typedef struct {
    volatile uint32_t VERID;        /* 0x000: Version ID Register */
    volatile uint32_t PRAM;         /* 0x004: Parameter Register */
    volatile uint32_t RESERV;       /* 0x008: Reserved */
    volatile uint32_t LOCK;         /* 0x00C: Lock Register */
    volatile uint32_t PCNS;         /* 0x010: Pin Control Non-Secure Register */
    volatile uint32_t ICNS;         /* 0x014: Interrupt Control Non-Secure Register */
    volatile uint32_t PCNP;         /* 0x018: Pin Control Non-Privilege Register */
    volatile uint32_t ICNP;         /* 0x01C: Interrupt Control Non-Privilege Register */
    volatile uint32_t RESERV2[8];   /* 0x020 - 0x03C: Reserved (32 bytes) */
    volatile uint32_t PDOR;         /* 0x040: Port Data Output Register */
    volatile uint32_t PSOR;         /* 0x044: Port Set Output Register (Write 1 sets pin HIGH) */
    volatile uint32_t PCOR;         /* 0x048: Port Clear Output Register (Write 1 clears pin LOW) */
    volatile uint32_t PTOR;         /* 0x04C: Port Toggle Output Register (Write 1 toggles pin) */
    volatile uint32_t PDIR;         /* 0x050: Port Data Input Register */
    volatile uint32_t PDDR;         /* 0x054: Port Data Direction Register (0 = Input, 1 = Output) */
    volatile uint32_t PIDR;         /* 0x058: Port Input Disable Register */
    volatile uint32_t RESERV3;      /* 0x05C: Reserved */
    volatile uint8_t  PDR[32];      /* 0x060 - 0x07F: Pin Data Registers (byte-accessible) */
    volatile uint32_t ICR[32];      /* 0x080 - 0x0FC: Interrupt Control Registers */
    volatile uint32_t GICLR;        /* 0x100: Global Interrupt Control Low Register */
    volatile uint32_t GICHR;        /* 0x104: Global Interrupt Control High Register */
    volatile uint32_t RESERV4[6];   /* 0x108 - 0x11C: Reserved (24 bytes) */
    volatile uint32_t ISFR[2];      /* 0x120 - 0x124: Interrupt Status Flag Registers */
} GPIO_RegDef_t;

#define GPIO4   ((GPIO_RegDef_t *)GPIO4_BASEADDR)

/* Simple blocking software delay loop */
void delay(void)
{
    for (volatile uint32_t i = 0; i < 500000U; i++) {
        __asm volatile ("nop");
    }
}

int main(void)
{
    /* 1. Enable AHB bus clocks for PORT4 (bit 17) and GPIO4 (bit 23) */
    AHBCLKCTRLSET0 = (1U << SYSCON_PORT4_BIT) | (1U << SYSCON_GPIO4_BIT);

    /* 2. Release peripheral resets for PORT4 (bit 17) and GPIO4 (bit 23) */
    PRESETCTRLCLR0 = (1U << SYSCON_PORT4_BIT) | (1U << SYSCON_GPIO4_BIT);

    /* 3. Route P4_17, P4_18, and P4_19 pads to ALT0 (GPIO function, push-pull, no pull) */
    PORT4_PCR17 = 0U;
    PORT4_PCR18 = 0U;
    PORT4_PCR19 = 0U;

    /* 4. Pre-load output latches HIGH (active-low LEDs OFF) before enabling output drivers */
    GPIO4->PSOR  = (1U << LED_BLUE_PIN) | (1U << LED_RED_PIN) | (1U << LED_GREEN_PIN);
    GPIO4->PDDR |= (1U << LED_BLUE_PIN) | (1U << LED_RED_PIN) | (1U << LED_GREEN_PIN);

    /* 5. Sequentially cycle Blue -> Red -> Green using atomic toggle register (PTOR) */
    while (1)
    {
        /* Blue LED ON -> Delay -> Blue LED OFF */
        GPIO4->PTOR = (1U << LED_BLUE_PIN);
        delay();
        GPIO4->PTOR = (1U << LED_BLUE_PIN);
//
        /* Red LED ON -> Delay -> Red LED OFF */
        GPIO4->PTOR = (1U << LED_RED_PIN);
        delay();
        GPIO4->PTOR = (1U << LED_RED_PIN);
//
//        /* Green LED ON -> Delay -> Green LED OFF */
//        GPIO4->PTOR = (1U << LED_GREEN_PIN);
//        delay();
//        GPIO4->PTOR = (1U << LED_GREEN_PIN);
    }
}
