/*
 * uart_tx.c
 *
 *  Created on: May 15, 2025
 *      Author: alessandro.davi
 */
#include "stm32f103xx_usart_driver.h"
#include "stm32f103xx_gpio_driver.h"
#include <stdio.h>
#include <string.h>

char msg[1024] = "UART Tx testing...\n\r";

USART_Handle_t usart2_handle;

void USART2_Init() {
	usart2_handle.pUSARTx = USART2;
	usart2_handle.Config.USART_Baud = USART_STD_BAUD_115200;
	usart2_handle.Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
	usart2_handle.Config.USART_Mode = USART_MODE_ONLY_TX;
	usart2_handle.Config.USART_NoOfStopBits = USART_STOPBITS_1;
	usart2_handle.Config.USART_WordLength = USART_WORDLEN_8BITS;
	usart2_handle.Config.USART_ParityControl = USART_PARITY_DISABLE;

	USART_Init(&usart2_handle);
}

void USART2_GPIOInit() {
	GPIO_Handle_t usart_gpios;
	usart_gpios.GPIOx = GPIOA;

	usart_gpios.GPIO_Mode = GPIO_Mode_AF_PP;
	usart_gpios.GPIO_Speed = GPIO_Speed_50MHz;

	// USART2 TX - A2
	usart_gpios.GPIO_Pin = GPIO_PIN_NO_2;
	GPIO_Init(usart_gpios.GPIOx, &usart_gpios);
	GPIO_SetPin(usart_gpios.GPIOx, GPIO_PIN_NO_2);

	// USART RX - A3
	usart_gpios.GPIO_Pin = GPIO_PIN_NO_3;
	GPIO_Init(usart_gpios.GPIOx, &usart_gpios);
}

int main(void) {
	USART2_GPIOInit();

	USART2_Init();

	USART_PeripheralControl(USART2, ENABLE);

//	while (!(USART2->SR & (1 << 7)));  // Aguarda TXE
//	USART2->DR = 'A';
	USART_SendData(&usart2_handle, (uint8_t*) msg, strlen(msg));
	while (1);
}
