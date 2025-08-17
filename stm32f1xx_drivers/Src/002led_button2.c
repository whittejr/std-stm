/*
 * 002led_button2.c
 *
 *  Created on: Feb 26, 2025
 *      Author: alessandro.davi
 */

#include "stm32f103xx.h"

#define HIGH 1
#define LOW 0
#define BTN_PRESSED LOW

extern void initialise_monitor_handles(void);

void delay(void) {
	for (uint32_t i = 0; i < 500000/2; i++);
}

int main(void) {
	initialise_monitor_handles();

	GPIO_Handle_t GpioLed, GPIOBtn;

	GPIO_PCLKControl(GPIOB, ENABLE);
	GPIO_PCLKControl(GPIOC, ENABLE);
	// led configuration
	 GpioLed.pGPIOx = GPIOC;
	 GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	 GpioLed.GPIO_PinConfig.GPIO_PinMode = OUT_10;
//	 GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_IN_PUD;
	 GPIO_Init(&GpioLed);

	 //button configuration
	 GPIOBtn.pGPIOx = GPIOB;
	 GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_11;
	 GPIOBtn.GPIO_PinConfig.GPIO_PinMode = IN;
//	 GPIOBtn.GPIO_PinConfig.GPIO_PinINType = GPIO_IN_OD;
	 GPIO_Init(&GPIOBtn);


	 while(1) {
		 if (GPIO_ReadFromInputPin(GPIOB, GPIO_PIN_NO_11) == BTN_PRESSED) {
			 delay();
			 GPIO_ToggleOutputPin(GPIOC, GPIO_PIN_NO_13);
		 }
	 }
	 return 0;
}
