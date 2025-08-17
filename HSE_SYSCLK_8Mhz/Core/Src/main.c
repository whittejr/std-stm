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
void SystemClockConfig(void);

UART_HandleTypeDef huart1;

RCC_OscInitTypeDef osc_init;
RCC_ClkInitTypeDef clk_init;

uint32_t var_SYSCLK_Freq = 0;
int main(void) {
	char msg[100];

	HAL_Init();
	SystemClockConfig();

	UART1_Init();

	memset(msg, 0, sizeof(msg));
	sprintf(msg, "SYSCLK : %ld\r\n", HAL_RCC_GetSysClockFreq());
	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);
//
//	memset(msg, 0, sizeof(msg));
//	sprintf(msg, "SYSCLK : %ld\r\n", HAL_RCC_GetSysClockFreq());
//	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);
//
//	memset(msg, 0, sizeof(msg));
//	sprintf(msg, "HCLK : %ld\r\n", HAL_RCC_GetHCLKFreq());
//	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);
//
//	memset(msg, 0, sizeof(msg));
//	sprintf(msg, "SYSCLK : %ld\r\n", HAL_RCC_GetSysClockFreq());
//	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);
//
//	memset(msg, 0, sizeof(msg));
//	sprintf(msg, "SYSCLK : %ld\r\n", HAL_RCC_GetSysClockFreq());
//	HAL_UART_Transmit(&huart1, (uint8_t*) msg, strlen(msg), HAL_MAX_DELAY);
	uint32_t uart_clk = HAL_RCC_GetPCLK2Freq();

	memset(msg, 0, sizeof(msg));
	sprintf(msg, "USART1 Clock: %lu Hz\r\n", uart_clk);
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
	while (1)
		;
}

void SystemClockConfig(void) {

	memset(&osc_init, 0, sizeof(osc_init));
	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	osc_init.HSEState = RCC_HSE_ON;
	osc_init.HSIState = RCC_HSI_OFF;
	osc_init.PLL.PLLState = RCC_PLL_OFF;
	if (HAL_RCC_OscConfig(&osc_init) != HAL_OK) {
		Error_handler();
	}

	memset(&clk_init, 0, sizeof(clk_init));
	clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
	                     RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 |
	                     RCC_CLOCKTYPE_HCLK2 | RCC_CLOCKTYPE_HCLK4;

	clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
	clk_init.AHBCLKDivider = RCC_SYSCLK_DIV8;
	clk_init.AHBCLK2Divider = RCC_SYSCLK_DIV1;
//	clk_init.AHBCLK4Divider = RCC_SYSCLK_DIV8;
	clk_init.APB1CLKDivider = RCC_HCLK_DIV1;
	clk_init.APB2CLKDivider = RCC_HCLK_DIV2;
	if (HAL_RCC_ClockConfig(&clk_init, FLASH_ACR_LATENCY_0WS) != HAL_OK) {
		Error_handler();
	}
	__HAL_RCC_HSI_DISABLE();	// Saves some current

	HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq() / 1000);

	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

	var_SYSCLK_Freq = HAL_RCC_GetSysClockFreq();
	uint32_t sysclk_source = (RCC->CFGR >> 2) & 0x3;

}
