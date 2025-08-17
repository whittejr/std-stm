/*
 * 002led_button2.c
 *
 *  Created on: Feb 26, 2025
 *      Author: alessandro.davi
 */

#include "stm32f103xx.h"
#include <stdio.h>

extern void initialise_monitor_handles(void);

#define HIGH 1
#define LOW 0
#define BTN_PRESSED LOW

void delay(void) {
	for (uint32_t i = 0; i < 500000 / 2; i++);
}

void debounce(void) {
	for (uint32_t i = 0; i < 30000; i++); // Pequeno atraso para debounce
}

int main(void) {
	initialise_monitor_handles();

	printf("teste\n");

	GPIO_Handle_t GpioLed, GPIOBtn;

	GPIO_PCLKControl(GPIOB, ENABLE);
	GPIO_PCLKControl(GPIOC, ENABLE);

	// Configuração do LED
	GpioLed.pGPIOx = GPIOC;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = OUT_10;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OUT_PP;
	GPIO_Init(&GpioLed);

	// Configuração do botão
	GPIOBtn.pGPIOx = GPIOB;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_11;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinINType = GPIO_IN_PUD;
	GPIO_Init(&GPIOBtn);

	uint8_t on = 0;

	while (1) {
		if (GPIO_ReadFromInputPin(GPIOB, GPIO_PIN_NO_11) == BTN_PRESSED) {
			debounce(); // Espera um tempo para garantir estabilidade do sinal
			if (GPIO_ReadFromInputPin(GPIOB, GPIO_PIN_NO_11) == BTN_PRESSED) {
				on = !on;
				GPIO_ToggleOutputPin(GPIOC, GPIO_PIN_NO_13);
				while (GPIO_ReadFromInputPin(GPIOB, GPIO_PIN_NO_11) == BTN_PRESSED);
			}
		}
	}
	return 0;
}
