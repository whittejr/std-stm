/*
 * main.c
 *
 *  Created on: Jul 22, 2025
 *      Author: alessandro.davi
 */

#include "stm32wbxx_hal.h"
#include "main.h"
#include <string.h>

void SystemClockConfig(void);
void UART1_Init(void);
void Error_handler(void);
uint8_t convert_to_capital(uint8_t data);

char *user_data = "The application is running\r\n";
uint8_t rcvd_data;

UART_HandleTypeDef huart1;


int main(void) {
	HAL_Init();
	SystemClockConfig();
	UART1_Init();

	if (HAL_UART_Transmit(&huart1, (uint8_t*) user_data, strlen(user_data), HAL_MAX_DELAY) != HAL_OK) {
		Error_handler();
	}

	uint8_t data_buf[100];
	uint32_t count = 0;

	while(1) {
		HAL_UART_Receive(&huart1, &rcvd_data, 1, HAL_MAX_DELAY);
		if (rcvd_data == '\r') {
			break;
		} else {
		data_buf[count++] = convert_to_capital(rcvd_data);
		}
	}

	data_buf[count++] = '\r';

	if (HAL_UART_Transmit(&huart1, (uint8_t*) data_buf, count, HAL_MAX_DELAY) != HAL_OK) {
			Error_handler();
	}

	while(1);

	return 0;
}


uint8_t convert_to_capital(uint8_t data) {
	if (data >= 'a' && data <= 'z') {
		data -= 32;
	}

	return data;
}


void SystemClockConfig(void) {

}

void UART1_Init(void) {
	huart1.Instance = USART1;
	huart1.Init.BaudRate = 115200;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.StopBits = UART_STOPBITS_1;
	huart1.Init.Parity =  UART_PARITY_NONE;
	huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart1.Init.Mode = UART_MODE_TX_RX;

	if (HAL_UART_Init(&huart1) != HAL_OK) {
		Error_handler();
	}
}

void Error_handler(void) {
	while (1);
}
