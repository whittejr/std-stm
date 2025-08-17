/*
 * it.c
 *
 *  Created on: Jul 22, 2025
 *      Author: alessandro.davi
 */


void SysTick_Handler(void) {
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}
