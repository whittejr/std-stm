/*
 * it.c
 *
 *  Created on: Jul 22, 2025
 *      Author: alessandro.davi
 */

#include "main.h"

extern TIM_HandleTypeDef htim2, htim17;

void SysTick_Handler(void) {
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}

void TIM2_IRQHandler(void) {
	HAL_TIM_IRQHandler(&htim2);
}

void TIM1_TRG_COM_TIM17_IRQHandler(void) {

	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_3);
	HAL_TIM_IRQHandler(&htim17);
}
