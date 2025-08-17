/*
 * testee.c
 *
 *  Created on: Apr 13, 2025
 *      Author: alere
 */
#include <stdio.h>
#include <string.h>
#include "stm32f103xx.h"
#include "stm32f103xx_spi_driver.h"
#include "stm32f103xx_gpio_driver.h"

//int main(void) {
//	GPIO_Handle_t Gpio;
//
//	// === PA0 como entrada com pull-up ===
//	Gpio.GPIO_Pin = GPIO_PIN_NO_0;
//	Gpio.GPIO_Mode = GPIO_Mode_IPU;
//	Gpio.GPIOx = GPIOA;
//	GPIO_Init(&Gpio);
//
//	// === PB7 como saída open-drain 2 MHz ===
//	Gpio.GPIO_Pin = GPIO_PIN_NO_7;
//	Gpio.GPIO_Mode = GPIO_Mode_Out_OD;
//	Gpio.GPIO_Speed = GPIO_Speed_2MHz;
//	Gpio.GPIOx = GPIOB;
//	GPIO_Init(&Gpio);
//
//	// === PC14 como saída push-pull 10 MHz ===
//	Gpio.GPIO_Pin = GPIO_PIN_NO_14;
//	Gpio.GPIO_Mode = GPIO_Mode_Out_PP;
//	Gpio.GPIO_Speed = GPIO_Speed_50MHz;
//	Gpio.GPIOx = GPIOC;
//	GPIO_Init(&Gpio);

//	while (1);
//}
