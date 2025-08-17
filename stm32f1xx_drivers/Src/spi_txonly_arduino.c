/*
 * spi_txonly_arduino.c
 *
 *  Created on: Apr 6, 2025
 *      Author: alere
 */

#include <stdio.h>
#include <string.h>
#include "stm32f103xx.h"
#include "stm32f103xx_spi_driver.h"
#include "stm32f103xx_gpio_driver.h"


extern void initialise_monitor_handles(void);

// PB12 -- SPI2_NSS
// PB13 -- SPI2_SCK
// PB14 -- SPI2_MISO
// PB15 -- SPI2_MOSI


void SPI2_GPIO_Inits() {
	GPIO_Handle_t SPIPins;
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = OUT_2;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OUT_PP;

	// NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OUT_AF_PP;
	GPIO_Init(&SPIPins);

	// SCK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OUT_AF_PP;
	GPIO_Init(&SPIPins);

	// MISO
//	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
//	GPIO_Init(&SPIPins);

	// MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OUT_AF_PP;
	GPIO_Init(&SPIPins);
}

void SPI2_Inits() {
	SPI_Handle_t SPI2Handle;

	// apontar pro endereço do spi2
	SPI2Handle.pSPIx = SPI2;

	SPI2Handle.Config.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.Config.SPI_SClkSpeed = SPI_SCLK_SPEED_DIV16; // generates sclk of 4mhz
	SPI2Handle.Config.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.Config.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.Config.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.Config.SPI_SSM = SPI_SSM_DI; // hardware slave management enabled for NSS pin
	SPI2Handle.Config.SPI_FirstBit = SPI_FIRSTBIT_MSB;  // 👈 isso define MSB first



	SPI_Init(&SPI2Handle);
//	SPI2->CR1 |= (1 << 7);  // Set LSBFIRST bit
//	printf("SPI2 CR1 ADDR -> %p\n", &SPI2Handle.pSPIx->CR1);
//	printf("SPI2 BUS CONFIG ADDR -> %p\n", &SPI2Handle.Config.SPI_BusConfig);
//	printf("SPI2 DEVICE MODE ADDR -> %p\n", &SPI2Handle.Config.SPI_DeviceMode);

}

int main(void) {
	RCC->APB2ENR |= (1 << 0);

	initialise_monitor_handles();

	char user_data[] = "Work harder, make it better.";

	SPI2_GPIO_Inits();
	printf("CRH: 0x%08X\n", GPIOB->CRH);

	// Initialize SPI2 parameters
	SPI2_Inits();

	SPI_SSOEConfig(SPI2, ENABLE);
	printf("so p testar\n");
	while (1) {
		// SPE ENABLE
		SPI_PeripheralControl(SPI2, ENABLE);

		// first send length information
		uint8_t dataLen = strlen(user_data);
		SPI_SendData(SPI2, &dataLen, 1);

		SPI_SendData(SPI2, (uint8_t*) user_data, strlen(user_data) );

		while(SPI_GetFlagStatus(SPI2, SPI_BUSY_FLAG));

		SPI_PeripheralControl(SPI2, DISABLE);


		for (int i = 0; i < 500000; i++);
	}
}
