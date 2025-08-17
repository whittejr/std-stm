/*
 * it.c
 *
 *  Created on: Jul 22, 2025
 *      Author: alessandro.davi
 */

#include "main.h"

extern TIM_HandleTypeDef htim16;

void SysTick_Handler(void) {
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}

void TIM1_UP_TIM16_IRQHandler(void) {
	HAL_TIM_IRQHandler(&htim16);
}
