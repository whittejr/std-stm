/*
 * main.c
 *
 *  Created on: Jul 30, 2025
 *      Author: alessandro.davi
 */

#include <string.h>
#include "stm32wbxx_hal.h"
#include "main.h"

void GPIO_Init(void);
void Error_handler(void);
void Timer2_Init(void);
void UART1_Init(void);
void SystemClockConfig_HSE(uint8_t clock_freq);

TIM_HandleTypeDef htim2;
UART_HandleTypeDef huart1;

uint32_t pulse1_value = 25000;  //500hz
uint32_t pulse2_value = 12500; //1000hz
uint32_t pulse3_value = 6250;  //2000hz
uint32_t pulse4_value = 3125;  //4000hz

int main() {
	HAL_Init();
	SystemClockConfig_HSE(SYS_CLOCK_FREQ_50_MHZ);
	GPIO_Init();
	UART1_Init();
	Timer2_Init();

	if (HAL_TIM_OC_Start_IT(&htim2, TIM_CHANNEL_1) != HAL_OK) {
		Error_handler();
	}

	if (HAL_TIM_OC_Start_IT(&htim2, TIM_CHANNEL_2) != HAL_OK) {
		Error_handler();
	}

	if (HAL_TIM_OC_Start_IT(&htim2, TIM_CHANNEL_3) != HAL_OK) {
		Error_handler();
	}

	if (HAL_TIM_OC_Start_IT(&htim2, TIM_CHANNEL_4) != HAL_OK) {
		Error_handler();
	}

	while(1);

	return 0;
}

void Error_handler(void) {
	while(1);
}

void SystemClockConfig_HSE(uint8_t clock_freq) {

	RCC_OscInitTypeDef osc_init;
	RCC_ClkInitTypeDef clk_init;

	uint32_t flashLatency = 0;

	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_HSI
			| RCC_OSCILLATORTYPE_LSE;
	osc_init.HSEState = RCC_HSE_ON;
	osc_init.HSIState = RCC_HSI_ON;
	osc_init.LSEState = RCC_LSE_ON;
	osc_init.PLL.PLLState = RCC_PLL_ON;
	osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSE;

	switch (clock_freq) {

	case SYS_CLOCK_FREQ_48_MHZ:
		osc_init.PLL.PLLM = RCC_PLLM_DIV8;
		osc_init.PLL.PLLN = 12;
		osc_init.PLL.PLLR = RCC_PLLR_DIV2; // goes to sys_clk
		osc_init.PLL.PLLQ = RCC_PLLQ_DIV2;
		osc_init.PLL.PLLP = RCC_PLLP_DIV2;

		clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK
				| RCC_CLOCKTYPE_HCLK2 |
				RCC_CLOCKTYPE_HCLK4 | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
		clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
		clk_init.AHBCLK2Divider = RCC_SYSCLK_DIV2;
		clk_init.AHBCLK4Divider = RCC_SYSCLK_DIV1;
		clk_init.APB1CLKDivider = RCC_HCLK_DIV1;
		clk_init.APB2CLKDivider = RCC_HCLK_DIV1;

		flashLatency = FLASH_ACR_LATENCY_2WS;
		break;

	case SYS_CLOCK_FREQ_50_MHZ:
		osc_init.PLL.PLLM = RCC_PLLM_DIV8;
		osc_init.PLL.PLLN = 25;
		osc_init.PLL.PLLR = RCC_PLLR_DIV2; // goes to sys_clk
		osc_init.PLL.PLLQ = RCC_PLLQ_DIV2;
		osc_init.PLL.PLLP = RCC_PLLP_DIV2;

		clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK
				| RCC_CLOCKTYPE_HCLK2 |
				RCC_CLOCKTYPE_HCLK4 | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
		clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
		clk_init.AHBCLK2Divider = RCC_SYSCLK_DIV2;
		clk_init.AHBCLK4Divider = RCC_SYSCLK_DIV1;
		clk_init.APB1CLKDivider = RCC_HCLK_DIV1;
		clk_init.APB2CLKDivider = RCC_HCLK_DIV1;

		flashLatency = FLASH_ACR_LATENCY_2WS;
		break;

	case SYS_CLOCK_FREQ_64_MHZ:
		osc_init.PLL.PLLM = RCC_PLLM_DIV8;
		osc_init.PLL.PLLN = 32;
		osc_init.PLL.PLLR = RCC_PLLR_DIV2; // goes to sys_clk
		osc_init.PLL.PLLQ = RCC_PLLQ_DIV2;
		osc_init.PLL.PLLP = RCC_PLLP_DIV2;

		clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK
				| RCC_CLOCKTYPE_HCLK2 |
				RCC_CLOCKTYPE_HCLK4 | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
		clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
		clk_init.AHBCLK2Divider = RCC_SYSCLK_DIV2;
		clk_init.AHBCLK4Divider = RCC_SYSCLK_DIV1;
		clk_init.APB1CLKDivider = RCC_HCLK_DIV1;
		clk_init.APB2CLKDivider = RCC_HCLK_DIV8;

		flashLatency = FLASH_ACR_LATENCY_3WS;
		break;

	default:
		return;
	}

	if (HAL_RCC_OscConfig(&osc_init) != HAL_OK) {
		Error_handler();
	}

	if (HAL_RCC_ClockConfig(&clk_init, flashLatency)) {
		Error_handler();
	}

	// SYSTICK Configuration
	HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq() / 1000);

	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
}

void GPIO_Init(void) {
	__HAL_RCC_GPIOE_CLK_ENABLE();
	GPIO_InitTypeDef led;
	led.Pin = GPIO_PIN_4;
	led.Mode = GPIO_MODE_OUTPUT_PP;
	led.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOE, &led);
}

void UART1_Init(void) {
	huart1.Instance = USART1;
	huart1.Init.BaudRate = 115200;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.StopBits = UART_STOPBITS_1;
	huart1.Init.Parity = UART_PARITY_NONE;
	huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart1.Init.Mode = UART_MODE_TX_RX;

	if (HAL_UART_Init(&huart1) != HAL_OK) {
		Error_handler();
	}
}

void Timer2_Init(void) {
	TIM_OC_InitTypeDef tim2OC_Init;

	htim2.Instance = TIM2;
	htim2.Init.Period = 0xFFFFFFFF;
	htim2.Init.Prescaler = 1;

	if ( HAL_TIM_OC_Init(&htim2) != HAL_OK) {
		Error_handler();
	}

	tim2OC_Init.OCMode = TIM_OCMODE_TOGGLE;
	tim2OC_Init.OCPolarity = TIM_OCPOLARITY_HIGH;
	tim2OC_Init.Pulse = pulse1_value;

	if (HAL_TIM_OC_ConfigChannel(&htim2, &tim2OC_Init, TIM_CHANNEL_1) != HAL_OK) {
		Error_handler();
	}

	tim2OC_Init.Pulse = pulse2_value;
	if (HAL_TIM_OC_ConfigChannel(&htim2, &tim2OC_Init, TIM_CHANNEL_2) != HAL_OK) {
		Error_handler();
	}

	tim2OC_Init.Pulse = pulse3_value;
	if (HAL_TIM_OC_ConfigChannel(&htim2, &tim2OC_Init, TIM_CHANNEL_3) != HAL_OK) {
		Error_handler();
	}

	tim2OC_Init.Pulse = pulse4_value;
	if (HAL_TIM_OC_ConfigChannel(&htim2, &tim2OC_Init, TIM_CHANNEL_4) != HAL_OK) {
		Error_handler();
	}
}

uint32_t ccr_content;
void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim) {
	/* TIM2_CH1 toggling with frequency = 500hz	 */
	if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1) {
		ccr_content = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_1, ccr_content + pulse1_value);
	}

	/* TIM2_CH2 toggling with frequency = 1000hz	 */
	if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2) {
		ccr_content = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_2, ccr_content + pulse2_value);
	}

	/* TIM2_CH3 toggling with frequency = 2000hz	 */
	if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3) {
		ccr_content = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_3);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_3, ccr_content + pulse3_value);
	}

	/* TIM2_CH4 toggling with frequency = 4000hz	 */
	if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_4) {
		ccr_content = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_4);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_4, ccr_content + pulse4_value);
	}
}
