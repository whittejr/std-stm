/*
 * spi_receive_test.c
 *
 *  Created on: Apr 15, 2025
 *      Author: alessandro.davi
 */

#include "stm32f103xx.h"
#include "stm32f103xx_gpio_driver.h"
#include "stm32f103xx_spi_driver.h"
#include <stdio.h>

extern void initialise_monitor_handles(void);

void gpio_init() {
	GPIO_Handle_t GPIOHandle;

	// MOSI
	GPIOHandle.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIOHandle.GPIO_Speed = GPIO_Speed_50MHz;
	GPIOHandle.GPIO_Pin = GPIO_PIN_NO_15;
	GPIO_Init(GPIOB, &GPIOHandle);
	// MISO
	GPIOHandle.GPIO_Pin = GPIO_PIN_NO_14; // MISO
	GPIO_Init(GPIOB, &GPIOHandle);
	// CLOCK
	GPIOHandle.GPIO_Pin = GPIO_PIN_NO_13; // CLOCK
	GPIO_Init(GPIOB, &GPIOHandle);

	// LED
	GPIOHandle.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOC, &GPIOHandle);
	GPIO_SetPin(GPIOC, GPIO_PIN_NO_13);
}

void spi_init() {
	SPI_Handle_t SPIHandle;

	SPIHandle.Config.SPI_DFF = SPI_DFF_8BITS;
	SPIHandle.Config.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPIHandle.Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPIHandle.Config.SPI_SClkSpeed = SPI_SCLK_SPEED_DIV16;
	SPIHandle.Config.SPI_FirstBit = SPI_FIRSTBIT_MSB;
	SPIHandle.Config.SPI_CPOL = SPI_CPOL_LOW;
	SPIHandle.Config.SPI_CPHA = SPI_CPHA_LOW;

	SPIHandle.Config.SPI_SSM = SPI_SSM_EN;

	SPI_Init(&SPIHandle);
	SPI_SSOEConfig(SPI2, ENABLE);
	SPI_PeripheralControl(SPI2, ENABLE);
}

int main(void) {
	initialise_monitor_handles();
	uint8_t value = 11;
	uint8_t rxBuffer;

	gpio_init();
	spi_init();

	SPI_SendData(SPI2, &value, 1);

	SPI_ReceiveData(SPI2, &rxBuffer, 1);
	printf("valor rxBuffer: %d\n", rxBuffer);
}
