/*
 * 003button_interrupt.c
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
#define DEBOUNCE_TIME 50 // Tempo de debounce em milissegundos

volatile uint32_t last_interrupt_time = 0;


uint32_t debounce(void) {
	// Simulando um contador de tempo (você precisa implementar um timer real)
	static uint32_t fake_time = 0;
	fake_time += 1;
	return fake_time;
}

int main(void) {
	initialise_monitor_handles();

	GPIO_Handle_t GpioLed, GPIOBtn;

	AFIO_PCLK_EN();
	GPIO_PCLKControl(GPIOB, ENABLE);
	GPIO_PCLKControl(GPIOC, ENABLE);

	 // led configuration
	 GpioLed.pGPIOx = GPIOC;
	 GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	 GpioLed.GPIO_PinConfig.GPIO_PinMode = OUT_10;
	 GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OUT_PP;

	 GPIO_Init(&GpioLed);

	 //button configuration
	 GPIOBtn.pGPIOx = GPIOB;
	 GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_11;
	 GPIOBtn.GPIO_PinConfig.GPIO_PinMode = IN;
	 GPIOBtn.GPIO_PinConfig.GPIO_PinINType = GPIO_IN_PUD;
	 GPIO_Init(&GPIOBtn);
	 EXTI_Config(&GPIOBtn, GPIO_PIN_NO_11, FALLING_EDGE);
	 printf("Assim está o sistema\n");

	 // IRQ configurations
	 GPIO_IRQPriorityConfig(IRQ_NO_EXTI15_10, NVIC_IRQ_PRI15);
	 GPIO_IRQITConfig(IRQ_NO_EXTI15_10, ENABLE);
	 printf("Assim está o sistema depois\n");
	 while(1);
	 return 0;
}


void EXTI15_10_IRQHandler (void) {
	uint32_t current_time = debounce();

	if ((current_time - last_interrupt_time) > DEBOUNCE_TIME) { // Se passou tempo suficiente
			last_interrupt_time = current_time;
			GPIO_IRQHandling(GPIO_PIN_NO_11); // Limpa o flag da interrupção
			GPIO_ToggleOutputPin(GPIOC, GPIO_PIN_NO_13); // Alterna o LED
		}
}








//		 Verifique se o botão foi pressionado (verifique o bit correspondente ao pino 11)
//		 if ((GPIOB->IDR & (1 << 11)) == BTN_PRESSED) {  // Botão pressionado (LOW)
//			 printf("Botão pressionado!\n");
//		 } else {
//			 printf("Botão não pressionado!\n");
//		 }


