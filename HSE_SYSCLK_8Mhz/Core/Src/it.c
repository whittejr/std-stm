/*
 * it.c
 *
 *  Created on: Jul 22, 2025
 *      Author: alessandro.davi
 */

#include "main.h"

void SysTick_Handler(void) {
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}
