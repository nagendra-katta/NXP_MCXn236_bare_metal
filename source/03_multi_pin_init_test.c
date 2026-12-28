/*
 * 03_port_multi_pin_init_test.c
 *
 *  Created on: Dec 27, 2026
 *      Author: nagen
 *
 * ============================================================================
 * TEST OVERVIEW: Multi-Pin Batch Initialization (GPIO4 & PORT4)
 * ============================================================================
 * Target MCU   : NXP MCXN236VDFT (FRDM-MCXN236)
 * Description  : Validates GPIO_MultiPinInit() and PORT_MultiPinInit() (GPCHR)
 *                by configuring all three active-low RGB LED pins (P4_17,
 *                P4_18, P4_19) using a single 32-bit pin mask per peripheral,
 *                then cycling Red -> Green -> Blue with a blocking delay.
 * ============================================================================
 */


#include"mcxn236.h"

/* Simple blocking software delay loop */
void delay(void)
{
    for (volatile uint32_t i = 0; i < 500000U; i++) {
        __asm volatile ("nop");
    }
}

GPIO_Handle_t RGB_GPIO_handle;
PORT_Handle_t RGB_PORT_handle;
uint32_t RGB_pinMask = (1UL << RGB_RED_PIN) | (1UL << RGB_BLUE_PIN) | (1UL << RGB_GREEN_PIN);

void GPIO_RGB_Inits(){

	RGB_GPIO_handle.pGPIOx = GPIO4_S;
	RGB_GPIO_handle.GPIO_PinConfig_t.GPIO_PinDirection = GPIO_Direction_OUT;
	RGB_GPIO_handle.GPIO_PinConfig_t.GPIO_PinInitialOutput = GPIO_Pin_Set;

	GPIO_MultiPinInit(&RGB_GPIO_handle, RGB_pinMask);

}

void PORT_RGB_Inits(){

	RGB_PORT_handle.pPORTx = PORT4_S;
	RGB_PORT_handle.PORT_PinConfig_t.PORT_PinMux = PORT_MUX_GPIO;

	PORT_MultiPinInit(&RGB_PORT_handle, RGB_pinMask);
}


int main(void)
{
	GPIO_RGB_Inits();
	PORT_RGB_Inits();


    while (1)
    {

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
