/*
 * main.c
 *
 *  Created on: Jul 22, 2025
 *      Author: alessandro.davi
 */

#include "stm32wbxx_hal.h"
#include "main.h"
#include <string.h>

#define TRUE 1
#define FALSE 0

void SystemClockConfig(void);
void UART1_Init(void);
void Error_handler(void);
uint8_t convert_to_capital(uint8_t data);

char *user_data = "The application is running\r\n";
uint8_t data_buf[100];
uint8_t rcvd_data;
uint32_t count;
uint8_t reception_complete = FALSE;

UART_HandleTypeDef huart1;


int main(void) {
	HAL_Init();
	SystemClockConfig();
	UART1_Init();

	HAL_UART_Transmit(&huart1, (uint8_t*) user_data, strlen(user_data), HAL_MAX_DELAY);

	while(reception_complete != TRUE) {
		HAL_UART_Receive_IT(&huart1, &rcvd_data, 1);
	}

	while(1);

	return 0;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
	if (rcvd_data == '\r') {
		reception_complete = TRUE;
		data_buf[count++] = '\r';
		HAL_UART_Transmit(huart, data_buf, count, HAL_MAX_DELAY);
	} else {
			data_buf[count++] = rcvd_data;

	}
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
