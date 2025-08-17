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

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim) {
	// 1. Enable the clock for TIM16 peripheral
	__HAL_RCC_TIM16_CLK_ENABLE();

	// 2. Enable the IRQ ou TIM16
	HAL_NVIC_EnableIRQ(TIM1_UP_TIM16_IRQn);

	// 3. Setup the priority for TIM1_UP_TIM16_IRQn
	HAL_NVIC_SetPriority(TIM1_UP_TIM16_IRQn, 15, 0);
}
