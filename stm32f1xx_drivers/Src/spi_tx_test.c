/*
 * spi_tx_test.c
 *
 *  Created on: Mar 15, 2025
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
	SPIPins.GPIO_PinConfig.GPIO_PinMode = OUT_10;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OUT_PP;

	// NSS
//	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
//	GPIO_Init(&SPIPins);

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
	SPI2Handle.Config.SPI_SClkSpeed = SPI_SCLK_SPEED_DIV64; // generates sclk of 4mhz
	SPI2Handle.Config.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.Config.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.Config.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.Config.SPI_SSM = SPI_SSM_EN;
//	SPI2Handle.pSPIx->SR &= ~(1 << SPI_SR_MODF);
	SPI2Handle.Config.SPI_FirstBit = SPI_FIRSTBIT_MSB;  // 👈 isso define MSB first



	SPI_Init(&SPI2Handle);
//	SPI2->CR1 |= (1 << 7);  // Set LSBFIRST bit
//	printf("SPI2 CR1 ADDR -> %p\n", &SPI2Handle.pSPIx->CR1);
//	printf("SPI2 BUS CONFIG ADDR -> %p\n", &SPI2Handle.Config.SPI_BusConfig);
//	printf("SPI2 DEVICE MODE ADDR -> %p\n", &SPI2Handle.Config.SPI_DeviceMode);

}

int main(void) {

	initialise_monitor_handles();

//	printf("test\n");
	char user_data[] = "Wake up, Neo. The Matrix has you...";
//	uint8_t num[] = {0xAA, 0x55, 0x00, 0xF0, 0x0F};
	SPI2_GPIO_Inits();

	// Initialize SPI2 parameters
	SPI2_Inits();

	// This makes NSS signal internally high and avoid MODF error
	SPI_SSIConfig(SPI2, ENABLE);

	// Enable the SPI2 peripheral

	SPI_PeripheralControl(SPI2, ENABLE);
//	for(int i = 0; i < sizeof(num); i++) {
//		printf("%d\n", num[i]);
//		SPI_SendData(SPI2, &num[i], 1);
//	}
	SPI_SendData(SPI2, (uint8_t*) user_data, strlen(user_data) );
	//	printf("valor de RXNE: %d\n", (SPI2->SR & (1 << SPI_SR_RXNE)));
	SPI_PeripheralControl(SPI2, DISABLE);
	while(1);

	return 0;
}
