/*
 * 02_gpio_pin_read_testing.c
 *
 *  Created on: Dec 19, 2026
 *      Author: nagen
 *
 * ============================================================================
 * APPLICATION OVERVIEW: Bare-Metal SW3-Triggered RGB LED Sequencer (FRDM-MCXN236)
 * ============================================================================
 * Target MCU   : NXP MCXN236VDFT (Arm Cortex-M33 @ 150 MHz, TrustZone-M)
 * Board        : FRDM-MCXN236 (User RGB LED D13, Active-Low; Push-Button SW3)
 * Description  : Bare-metal driver (no HAL/SDK) that enables peripheral
 *                clocks/resets via SYSCON0, configures pin muxing and input
 *                buffers via PORT0/PORT4, polls SW3 via GPIO0 PDIR, and
 *                sequentially drives Red -> Green -> Blue on GPIO4 using
 *                atomic PSOR/PCOR and PTOR registers.
 *
 * ============================================================================
 * BOARD HARDWARE MAPPING (UM12041)
 * ============================================================================
 *  - SW3       : P0_6  (PORT0 Pin 6  / GPIO0 Pin 6)  - Active Low (0 = Pressed)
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
 *                        * Bit 13 = PORT0 / PORT0_RST, Bit 17 = PORT4 / PORT4_RST
 *                        * Bit 19 = GPIO0 / GPIO0_RST, Bit 23 = GPIO4 / GPIO4_RST
 *    - Step 2 [PORTx]  : Decoupled pin-mux controller.
 *                        * Configure PCR[n] bits [11:8] (MUX = 0000b) for ALT0 (GPIO).
 *                        * For input pins (SW3), PCR[n] bit 12 (IBE) must be set
 *                          to 1 to enable the digital input buffer for PDIR reads.
 *    - Step 3 [GPIOx]  : Digital I/O logic engine.
 *                        * Outputs (RGB): Pre-load latches HIGH via PSOR (0x44)
 *                          before enabling PDDR (0x54) to prevent an active-low
 *                          startup glitch; drive via PSOR/PCOR or toggle via PTOR.
 *                        * Inputs (SW3): Poll pin state via PDIR (0x50), shifted
 *                          and masked to bit 0.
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

GPIO_Handle_t RGB_GPIO_handle;
GPIO_Handle_t SW3_GPIO_handle;
PORT_Handle_t RGB_PORT_handle;
PORT_Handle_t SW3_PORT_handle;

void GPIO_SW3_Inits(){

	SW3_GPIO_handle.pGPIOx = GPIO0_S;
	SW3_GPIO_handle.GPIO_PinConfig_t.GPIO_PinDirection = GPIO_Direction_IN;
	SW3_GPIO_handle.GPIO_PinConfig_t.GPIO_PinInitialOutput = GPIO_Pin_Set;

	SW3_GPIO_handle.GPIO_PinConfig_t.GPIO_PinNumber = SW3_PIN;
	GPIO_PinInit(&SW3_GPIO_handle);

}

void GPIO_RGB_Inits(){

	RGB_GPIO_handle.pGPIOx = GPIO4_S;
	RGB_GPIO_handle.GPIO_PinConfig_t.GPIO_PinDirection = GPIO_Direction_OUT;
	RGB_GPIO_handle.GPIO_PinConfig_t.GPIO_PinInitialOutput = GPIO_Pin_Set;

	RGB_GPIO_handle.GPIO_PinConfig_t.GPIO_PinNumber = RGB_RED_PIN;
	GPIO_PinInit(&RGB_GPIO_handle);

	RGB_GPIO_handle.GPIO_PinConfig_t.GPIO_PinNumber = RGB_GREEN_PIN;
	GPIO_PinInit(&RGB_GPIO_handle);

	RGB_GPIO_handle.GPIO_PinConfig_t.GPIO_PinNumber = RGB_BLUE_PIN;
	GPIO_PinInit(&RGB_GPIO_handle);

}

void PORT_RGB_Inits(){

	RGB_PORT_handle.pPORTx = PORT4_S;
	RGB_PORT_handle.PORT_PinConfig_t.PORT_PinMux = PORT_MUX_GPIO;

	RGB_PORT_handle.PORT_PinConfig_t.PORT_PinNumber = RGB_RED_PIN;
	PORT_PinInit(&RGB_PORT_handle);

	RGB_PORT_handle.PORT_PinConfig_t.PORT_PinNumber = RGB_GREEN_PIN;
	PORT_PinInit(&RGB_PORT_handle);

	RGB_PORT_handle.PORT_PinConfig_t.PORT_PinNumber = RGB_BLUE_PIN;
	PORT_PinInit(&RGB_PORT_handle);
}


void PORT_SW3_Inits(){

	SW3_PORT_handle.pPORTx = PORT0_S;
	SW3_PORT_handle.PORT_PinConfig_t.PORT_PinMux = PORT_MUX_GPIO;
	SW3_PORT_handle.PORT_PinConfig_t.PORT_InputBuffer = PORT_IBE_ENABLE;

	SW3_PORT_handle.PORT_PinConfig_t.PORT_PinNumber = SW3_PIN;
	PORT_PinInit(&SW3_PORT_handle);

}

int main(void)
{
	GPIO_RGB_Inits();
	PORT_RGB_Inits();
	GPIO_SW3_Inits();
	PORT_SW3_Inits();

    /* 5. Sequentially cycle Blue -> Red -> Green using atomic toggle register (PTOR) */
    while (1)
    {

    	while(GPIO_ReadFromPin(GPIO0_S, SW3_PIN));
    	delay();
    	/* Blue LED ON -> Delay -> Blue LED OFF */
        GPIO_WriteToPin(GPIO4_S, RGB_RED_PIN, LOW);
        delay();
        GPIO_WriteToPin(GPIO4_S, RGB_RED_PIN, HIGH);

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
