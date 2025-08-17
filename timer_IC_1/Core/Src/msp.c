/*
 * msp.c
 *
 *  Created on: Jul 22, 2025
 *      Author: alessandro.davi
 */

#include "stm32wbxx_hal.h"

void HAL_MspInit(void) {
	// Low level processor specific inits.

	// 1. Set up the priority grouping of the arm cortex mx processor
	HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

	// 2. Enable the required system exceptions of the arm cortex mx processor
	SCB->SHCSR |= 0x7 << 16; // usage fault, memory fault and bus fault system exceptions

	// 3. Configure the priority for the system exceptions
	HAL_NVIC_SetPriority(MemoryManagement_IRQn, 0, 0);
	HAL_NVIC_SetPriority(UsageFault_IRQn, 0, 0);
	HAL_NVIC_SetPriority(SVCall_IRQn, 0, 0);
}

void HAL_TIM_IC_MspInit(TIM_HandleTypeDef *htim) {

	GPIO_InitTypeDef tim2ch1_gpio;

	// 1. Enable the clock for TIM16 peripheral and GPIO
	__HAL_RCC_TIM2_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();

	// 2. Configure a GPIO to behave as timer16 channel 1
	tim2ch1_gpio.Pin = GPIO_PIN_0;
	tim2ch1_gpio.Mode = GPIO_MODE_AF_PP;
	tim2ch1_gpio.Alternate = GPIO_AF1_TIM2;
	HAL_GPIO_Init(GPIOA, &tim2ch1_gpio);

	// 3. Enable the IRQ ou TIM16
	HAL_NVIC_EnableIRQ(TIM2_IRQn);

	// 4. Setup the priority for TIM1_UP_TIM16_IRQn
	HAL_NVIC_SetPriority(TIM2_IRQn, 1, 0);
}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htimer) {
	GPIO_InitTypeDef gpio;

	__HAL_RCC_TIM17_CLK_ENABLE();

	gpio.Mode = GPIO_MODE_OUTPUT_PP;
	gpio.Pull = GPIO_NOPULL;
	gpio.Pin = GPIO_PIN_3;
	HAL_GPIO_Init(GPIOA, &gpio);

	HAL_NVIC_EnableIRQ(TIM1_TRG_COM_TIM17_IRQn);
	HAL_NVIC_SetPriority(TIM1_TRG_COM_TIM17_IRQn, 2, 0);
}

void HAL_UART_MspInit(UART_HandleTypeDef *huart) {
	// Low level inits of the USART1 peripheral

	GPIO_InitTypeDef gpio_uart;

	// 1. Enable the clock for the USART1 and GPIOx peripheral
	__HAL_RCC_USART1_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();

	// 2. Do the pin muxing configuration
	gpio_uart.Pin = GPIO_PIN_9;
	gpio_uart.Mode = GPIO_MODE_AF_PP;
	gpio_uart.Pull = GPIO_PULLUP;
	gpio_uart.Speed = GPIO_SPEED_FREQ_LOW;
	gpio_uart.Alternate = GPIO_AF7_USART1; // USART1_TX
	HAL_GPIO_Init(GPIOA, &gpio_uart);

	gpio_uart.Pin = GPIO_PIN_10;
	HAL_GPIO_Init(GPIOA, &gpio_uart); // USART1_RX

	// 3. Enable the IRQ and set up the priority (NVIC settings)
	HAL_NVIC_EnableIRQ(USART1_IRQn);
	HAL_NVIC_SetPriority(USART1_IRQn, 15, 0);
}
