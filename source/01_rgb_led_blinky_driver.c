/*
 * 01_rgb_led_blinky_driver.c
 *
 *  Created on: Dec 10, 2026
 *      Author: nagen
 *
 * ============================================================================
 * APPLICATION OVERVIEW: Bare-Metal RGB LED Sequencer (NXP FRDM-MCXN236)
 * ============================================================================
 * Target MCU   : NXP MCXN236VDFT (Arm Cortex-M33 @ 150 MHz, TrustZone-M)
 * Board        : FRDM-MCXN236 (User RGB LED D13, Active-Low)
 * Description  : Bare-metal driver (no HAL/SDK) that enables peripheral
 *                clocks/resets via SYSCON0, configures pin muxing via PORT4,
 *                and sequentially toggles Red -> Green -> Blue using GPIO4
 *                atomic toggle register (PTOR).
 *
 * ============================================================================
 * BOARD HARDWARE MAPPING (UM12041)
 * ============================================================================
 *  - Blue LED  : P4_17 (PORT4 Pin 17 / GPIO4 Pin 17) - Active Low (0 = ON, 1 = OFF)
 *  - Red LED   : P4_18 (PORT4 Pin 18 / GPIO4 Pin 18) - Active Low (0 = ON, 1 = OFF)
 *  - Green LED : P4_19 (PORT4 Pin 19 / GPIO4 Pin 19) - Active Low (0 = ON, 1 = OFF)
 *
 * ============================================================================
 * NXP MCXN23x ARCHITECTURAL NOTES (MCXN23xRM)
 * ============================================================================
 * 1. TrustZone-M Memory Aliasing (Boot State = Secure):
 *    - Cortex-M33 boots in Secure state by default. Peripherals are accessed
 *      via the Secure alias (0x5000_0000) rather than Non-Secure (0x4000_0000)
 *      unless SAU/AHBSC is configured.
 *
 * 2. 3-Layer Hardware Dependency Sequence:
 *    - Step 1 [SYSCON] : Gate peripheral bus clocks ON via AHBCLKCTRLSET0
 *                        (offset 0x220) and release resets via PRESETCTRLCLR0
 *                        (offset 0x140).
 *                        * Bit 17 = PORT4 / PORT4_RST
 *                        * Bit 23 = GPIO4 / GPIO4_RST
 *    - Step 2 [PORT4]  : Decoupled pin-mux controller (base 0x5011_A000).
 *                        Configure PCR[n] bits [11:8] (MUX = 0000b) for ALT0
 *                        (GPIO). For input pins, also set PCR[n] bit 12 (IBE).
 *    - Step 3 [GPIO4]  : Digital I/O logic engine (base 0x5009_E000).
 *                        Pre-load output latches HIGH via PSOR (offset 0x44)
 *                        before enabling output drivers in PDDR (offset 0x54)
 *                        to prevent an active-low startup glitch, then toggle
 *                        atomically via PTOR (offset 0x4C).
 *
 * 3. Atomic Write-Only Helper Registers:
 *    - AHBCLKCTRLSET0, PRESETCTRLCLR0, PSOR, PCOR, and PTOR are write-1-to-act
 *      registers. Use direct assignment (=), not read-modify-write (|=).
 * ============================================================================
 */

#include "mcxn236.h"


/* Simple blocking software delay loop */
void delay(void)
{
    for (volatile uint32_t i = 0; i < 500000U; i++) {
        __asm volatile ("nop");
    }
}


GPIO_Handle_t GPIO4_handle;
PORT_Handle_t RGB_PORT_handle;


void GPIO4_RGB_Inits(){

	GPIO4_handle.pGPIOx = GPIO4_S;
	GPIO4_handle.GPIO_PinConfig_t.GPIO_PinDirection = GPIO_Directio_OUT;
	GPIO4_handle.GPIO_PinConfig_t.GPIO_PinInitialOutput = GPIO_Pin_Set;


	GPIO4_handle.GPIO_PinConfig_t.GPIO_PinNumber = RGB_RED_PIN;
	GPIO_PinInit(&GPIO4_handle);

	GPIO4_handle.GPIO_PinConfig_t.GPIO_PinNumber = RGB_GREEN_PIN;
	GPIO_PinInit(&GPIO4_handle);

	GPIO4_handle.GPIO_PinConfig_t.GPIO_PinNumber = RGB_BLUE_PIN;
	GPIO_PinInit(&GPIO4_handle);

}

void PORT4_RGB_Inits(){

	RGB_PORT_handle.pPORTx = PORT4_S;
	RGB_PORT_handle.PORT_PinConfig_t.PORT_PinMux = PORT_PIN_MUX_ALT0;



	RGB_PORT_handle.PORT_PinConfig_t.PORT_PinNumber = RGB_RED_PIN;
	PORT_PinInit(&RGB_PORT_handle);

	RGB_PORT_handle.PORT_PinConfig_t.PORT_PinNumber = RGB_GREEN_PIN;
	PORT_PinInit(&RGB_PORT_handle);

	RGB_PORT_handle.PORT_PinConfig_t.PORT_PinNumber = RGB_BLUE_PIN;
	PORT_PinInit(&RGB_PORT_handle);
}


int main(void)
{
	GPIO4_RGB_Inits();
	PORT4_RGB_Inits();

    /* 5. Sequentially cycle Blue -> Red -> Green using atomic toggle register (PTOR) */
    while (1)
    {
        /* Blue LED ON -> Delay -> Blue LED OFF */
        GPIO_TooglePin(GPIO4_S, RGB_RED_PIN);
        delay();
        GPIO_TooglePin(GPIO4_S, RGB_RED_PIN);

        /* Red LED ON -> Delay -> Red LED OFF */
        GPIO_TooglePin(GPIO4_S, RGB_GREEN_PIN);
        delay();
        GPIO_TooglePin(GPIO4_S, RGB_GREEN_PIN);

        /* Green LED ON -> Delay -> Green LED OFF */
        GPIO_TooglePin(GPIO4_S, RGB_BLUE_PIN);
        delay();
        GPIO_TooglePin(GPIO4_S, RGB_BLUE_PIN);


    }
}
