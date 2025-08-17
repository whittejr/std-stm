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

void UART1_Init(void);
void Error_handler(void);
void SystemClockConfig(uint8_t clock_freq);

UART_HandleTypeDef huart1;

int main(void) {

	char msg[100];

	HAL_Init();
	SystemClockConfig(SYS_CLOCK_FREQ_48_MHZ);
	UART1_Init();

	memset(msg, 0, sizeof(msg));
	sprintf(msg, "SYSCLK: %ldHz\r\n", HAL_RCC_GetSysClockFreq());
	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf(msg, "HCLK: %ldHz\r\n", HAL_RCC_GetHCLKFreq());
	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf(msg, "HCLK2: %ldHz\r\n", HAL_RCC_GetHCLK2Freq());
	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf(msg, "HCLK4: %ldHz\r\n", HAL_RCC_GetHCLK4Freq());
	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf(msg, "PCLK1: %ldHz\r\n", HAL_RCC_GetPCLK1Freq());
	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf(msg, "PCLK2: %ldHz\r\n", HAL_RCC_GetPCLK2Freq());
	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);

	while (1);

	return 0;
}

void UART1_Init(void) {
	huart1.Instance = USART1;
	huart1.Init.BaudRate = 9600;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.StopBits = UART_STOPBITS_1;
	huart1.Init.Parity = UART_PARITY_NONE;
	huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart1.Init.Mode = UART_MODE_TX_RX;

	if (HAL_UART_Init(&huart1) != HAL_OK) {
		Error_handler();
	}
}

void Error_handler(void) {
	while (1);
}

void SystemClockConfig(uint8_t clock_freq) {

	RCC_OscInitTypeDef osc_init;
	RCC_ClkInitTypeDef clk_init;

	uint32_t flashLatency = 0;

	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSI;
	osc_init.HSIState = RCC_HSI_ON;
	osc_init.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
	osc_init.PLL.PLLState = RCC_PLL_ON;
	osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSI;

	switch (clock_freq) {

	case SYS_CLOCK_FREQ_48_MHZ:
		osc_init.PLL.PLLM = RCC_PLLM_DIV2;
		osc_init.PLL.PLLN = 12;
		osc_init.PLL.PLLR = RCC_PLLR_DIV2; // goes to sys_clk
		osc_init.PLL.PLLQ = RCC_PLLQ_DIV2;
		osc_init.PLL.PLLP = RCC_PLLP_DIV2;

		clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK  | RCC_CLOCKTYPE_HCLK2 | \
							RCC_CLOCKTYPE_HCLK4  | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
		clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
		clk_init.AHBCLK2Divider = RCC_SYSCLK_DIV2;
		clk_init.AHBCLK4Divider = RCC_SYSCLK_DIV1;
		clk_init.APB1CLKDivider = RCC_HCLK_DIV1;
		clk_init.APB2CLKDivider = RCC_HCLK_DIV1;

		flashLatency = FLASH_ACR_LATENCY_2WS;
		break;

	case SYS_CLOCK_FREQ_50_MHZ:
		osc_init.PLL.PLLM = RCC_PLLM_DIV2;
		osc_init.PLL.PLLN = 25;
		osc_init.PLL.PLLR = RCC_PLLR_DIV4; // goes to sys_clk
		osc_init.PLL.PLLQ = RCC_PLLQ_DIV4;
		osc_init.PLL.PLLP = RCC_PLLP_DIV4;

		clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK  | RCC_CLOCKTYPE_HCLK2 | \
							RCC_CLOCKTYPE_HCLK4  | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
		clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
		clk_init.AHBCLK2Divider = RCC_SYSCLK_DIV2;
		clk_init.AHBCLK4Divider = RCC_SYSCLK_DIV1;
		clk_init.APB1CLKDivider = RCC_HCLK_DIV1;
		clk_init.APB2CLKDivider = RCC_HCLK_DIV1;

		flashLatency = FLASH_ACR_LATENCY_2WS;
		break;

	case SYS_CLOCK_FREQ_64_MHZ:
		osc_init.PLL.PLLM = RCC_PLLM_DIV4;
		osc_init.PLL.PLLN = 32;
		osc_init.PLL.PLLR = RCC_PLLR_DIV2; // goes to sys_clk
		osc_init.PLL.PLLQ = RCC_PLLQ_DIV2;
		osc_init.PLL.PLLP = RCC_PLLP_DIV2;


		clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK  | RCC_CLOCKTYPE_HCLK2 | \
							 RCC_CLOCKTYPE_HCLK4  | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
		clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
		clk_init.AHBCLK2Divider = RCC_SYSCLK_DIV2;
		clk_init.AHBCLK4Divider = RCC_SYSCLK_DIV1;
		clk_init.APB1CLKDivider = RCC_HCLK_DIV1;
		clk_init.APB2CLKDivider = RCC_HCLK_DIV1;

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
