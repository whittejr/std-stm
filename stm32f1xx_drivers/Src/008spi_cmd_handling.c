/*
 * 008spi_cmd_handling.c
 *
 *  Created on: Apr 16, 2025
 *      Author: alessandro.davi
 */


#include "stm32f103xx.h"
#include "stm32f103xx_gpio_driver.h"
#include "stm32f103xx_spi_driver.h"


// command cods
#define COMMAND_LED_CTRL 0x50
#define COMMAND_SENSOR_READ 0x51
#define COMMAND_LED_READ 0x52
#define COMMAND_PRINT 0x53
#define COMMAND_ID_READ 0x54

#define LED_ON 	1
#define LED_OFF 0


// arduino analog pins
#define ANALOG_PIN0 0
#define ANALOG_PIN1 1
#define ANALOG_PIN2 2
#define ANALOG_PIN3 3
#define ANALOG_PIN4 4

// arduino led
#define LED_PIN 9

void delay(void) {
	for(uint32_t i = 0; i < 500000; i++);
}

/*
 * PB15 --> SPI2_MOSI
 * PB14 --> SPI2_MISO
 * PB13 --> SPI2_SCLK
 * PB12 --> SPI2_NSS
 * ALT FUNCTION mode: 5
 */

void SPI2_GPIOInits() {
	GPIO_Handle_t SPIPins;

	SPIPins.GPIOx = GPIOB;
	SPIPins.GPIO_Mode = GPIO_OUT_AF_PP;
	SPIPins.GPIO_Speed = GPIO_Speed_50MHz;

	//SCLK
	SPIPins.GPIO_Pin = GPIO_PIN_NO_13;
	GPIO_Init(GPIOB, &SPIPins);

	//MOSI
	SPIPins.GPIO_Pin = GPIO_PIN_NO_15;
	GPIO_Init(GPIOB, &SPIPins);

	//MISO
	SPIPins.GPIO_Pin = GPIO_PIN_NO_14;
	GPIO_Init(GPIOB, &SPIPins);

	//NSS
	SPIPins.GPIO_Pin = GPIO_PIN_NO_12;
	GPIO_Init(GPIOB, &SPIPins);
}

void SPI2_Init() {
	SPI_Handle_t SPI2Handle;

	SPI2Handle.Config.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.Config.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.Config.SPI_FirstBit = SPI_FIRSTBIT_MSB;
	SPI2Handle.Config.SPI_SClkSpeed = SPI_SCLK_SPEED_DIV16;
	SPI2Handle.Config.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.Config.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.Config.SPI_SSM = SPI_SSM_DI;

	SPI_Init(&SPI2Handle);

}

void GPIO_ButtonInit() {
	GPIO_Handle_t GPIOBtn, GpioLed;

	// Button configuration
	GPIOBtn.GPIOx = GPIOA;
	GPIOBtn.GPIO_Mode = GPIO_Mode_IPU;
	GPIOBtn.GPIO_Pin = GPIO_PIN_NO_8;
	GPIOBtn.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIOBtn);

	// Led configuration
	GpioLed.GPIOx = GPIOC;
	GpioLed.GPIO_Pin = GPIO_PIN_NO_13;
	GpioLed.GPIO_Mode = GPIO_Mode_Out_PP;
	GpioLed.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GpioLed);
	GPIO_SetPin(GPIOC, GPIO_PIN_NO_13);
}

int SPI_VerifyResponde(uint8_t ackByte) {
	if (ackByte == 0xF5) {
		// ack
		return 1;
	}
	return 0;
}

int main(void) {

	uint8_t dummy_write = 0xff;
	uint8_t dummy_read;

	GPIO_ButtonInit();

	SPI2_GPIOInits();

	SPI2_Init();

	/*
	 * Making SSOE 1 does NSS output enable.
	 * The NSS pin is automatically managed by the hardware.
	 * i.e when SPE = 1, NSS will be pulled to low
	 * and NSS pin will be high when SPE = 0
	 */
	SPI_SSOEConfig(SPI2, ENABLE);

	while(1) {
		while(!GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0));

		delay();
		SPI_PeripheralControl(SPI2, ENABLE);

		//1. CMD_LED_CTRL <pin no(1)>	<value(1)>
		uint8_t commandCode = COMMAND_LED_CTRL;
		uint8_t ackByte;
		uint8_t args[2];

		// send command
		SPI_SendData(SPI2, &commandCode, 1);

		// do dummy read to clear off the RXNE
		SPI_ReceiveData(SPI2, &dummy_read, 1);

		// send some summy bits (1byte) to fetch the response from the slave
		SPI_SendData(SPI2, &dummy_write, 1);
		SPI_ReceiveData(SPI2, &ackByte, 1);

		if( SPI_VerifyResponde(ackByte) ) {
			args[0] = LED_PIN;
			args[1] = LED_ON;

			//send arguments
			SPI_SendData(SPI2, args, 2);
		}

		while (SPI_GetFlagStatus(SPI2,  SPI_BUSY_FLAG));

		SPI_PeripheralControl(SPI2, DISABLE);
	}
	return 0;
}

