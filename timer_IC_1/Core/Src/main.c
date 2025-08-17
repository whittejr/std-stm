/*
 * main.c
 *
 *  Created on: Jul 22, 2025
 *      Author: alessandro.davi
 */

#include "stm32wbxx_hal.h"
#include "main.h"
#include <stdio.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

void Error_handler(void);
void SystemClockConfig_HSE(uint8_t clock_freq);
void Timer2_Init(void);
void GPIO_Init(void);
void LSE_Configuration(void);
void UART1_Init(void);
void Timer17_Init(void);

volatile uint32_t input_captures[2] = { 0 };
uint8_t count = 1;
volatile uint8_t is_capture_done = FALSE;

TIM_HandleTypeDef htim2, htim17;
UART_HandleTypeDef huart1;

int main(void) {
	uint32_t capture_difference = 0;
	double timer16_cnt_freq = 0;
	double timer16_cnt_res = 0;
	double user_signal_time_period = 0;
	double user_signal_freq = 0;

	char user_msg[100];

	HAL_Init();
	SystemClockConfig_HSE(SYS_CLOCK_FREQ_50_MHZ);
	LSE_Configuration();
	GPIO_Init();
	Timer2_Init();
	Timer17_Init();
	UART1_Init();

	HAL_TIM_Base_Start_IT(&htim17);
	HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);

	while (1) {
//		if (is_capture_done) {
//			if (input_captures[1] > input_captures[0])
//				capture_difference = input_captures[1] - input_captures[0];
//			else
//				capture_difference = (0xFFFFFFFF - input_captures[0])
//						+ input_captures[1];
//
//			timer16_cnt_freq = (HAL_RCC_GetPCLK1Freq() * 1)
//					/ (htim2.Init.Prescaler + 1);
//			timer16_cnt_res = 1 / timer16_cnt_freq;
//			user_signal_time_period = capture_difference * timer16_cnt_res;
//			user_signal_freq = 1 / user_signal_time_period;
//
//			sprintf(user_msg, "Frequency of the signal applied = %.2f\r\n",
//					user_signal_freq);
//			HAL_UART_Transmit(&huart1, (uint8_t*) user_msg, strlen(user_msg),
//					HAL_MAX_DELAY);
//			is_capture_done = FALSE;
//		}
	}

	return 0;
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
	TIM_IC_InitTypeDef tim2IC_Config;

	htim2.Instance = TIM2;
	htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim2.Init.Period = 0xFFFFFFFF;
	htim2.Init.Prescaler = 1;

	if (HAL_TIM_IC_Init(&htim2) != HAL_OK) {
		Error_handler();
	}

	tim2IC_Config.ICFilter = 0;
	tim2IC_Config.ICPolarity = TIM_ICPOLARITY_RISING;
	tim2IC_Config.ICPrescaler = TIM_ICPSC_DIV1;
	tim2IC_Config.ICSelection = TIM_ICSELECTION_DIRECTTI;

	if ((HAL_TIM_IC_ConfigChannel(&htim2, &tim2IC_Config, TIM_CHANNEL_1)) != HAL_OK) {
		Error_handler();
	}
}

void Timer17_Init(void) {

	htim17.Instance = TIM17;
	htim17.Init.Prescaler = 0;
	htim17.Init.Period = 5;
	if (HAL_TIM_Base_Init(&htim17) != HAL_OK) {
		Error_handler();
	}
}

void GPIO_Init(void) {
	__HAL_RCC_GPIOE_CLK_ENABLE();
	GPIO_InitTypeDef led;
	led.Pin = GPIO_PIN_4;
	led.Mode = GPIO_MODE_OUTPUT_PP;
	led.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOE, &led);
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

void LSE_Configuration(void) {
#if 0
	RCC_OscInitTypeDef Osc_Init;
	  Osc_Init.OscillatorType = RCC_OSCILLATORTYPE_LSE;
	  Osc_Init.LSEState = RCC_LSE_ON;
	  if (HAL_RCC_OscConfig(&Osc_Init) != HAL_OK)
	  {
	    Error_handler();
	  }
#endif

	HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_LSE, RCC_MCODIV_1);
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim) {
	if (!is_capture_done) {

		if (count == 1) {
			input_captures[0] = __HAL_TIM_GET_COMPARE(htim, TIM_CHANNEL_1);
			count++;
		} else if (count == 2) {
			input_captures[1] = __HAL_TIM_GET_COMPARE(htim, TIM_CHANNEL_1);
			count = 1;
			is_capture_done = TRUE;
		}

	}
}

void Error_handler(void) {
	while (1)
		;
}
