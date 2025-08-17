/*
 * i2c_master_rx_testing.c
 *
 *  Created on: May 6, 2025
 *      Author: alessandro.davi
 */

#include "stm32f103xx.h"
#include "stm32f103xx_gpio_driver.h"
#include "stm32f103xx_i2c_driver.h"
#include <stdio.h>
//#include "string.h"

extern void initialise_monitor_handles(void);

void delay(void) {
	for(uint32_t i = 0; i < 500000/2; i++);
}


#define MY_ADDR 0x61
#define SLAVE_ADDR 0x42

I2C_Handle_t I2C1Handle;

// some data
uint8_t someData[] = "Isabella";



/*
 * PB6 -> SCL
 * PB7 -> SDA
 */

void I2C1_GPIOInits(void) {
	GPIO_Handle_t I2CPins;

	I2CPins.GPIOx = GPIOB;
	I2CPins.GPIO_Mode = GPIO_Mode_AF_OD;
	I2CPins.GPIO_Speed = GPIO_Speed_50MHz;

	// SCL
	I2CPins.GPIO_Pin = GPIO_PIN_NO_6;
	GPIO_Init(GPIOB, &I2CPins);

	//SDA
	I2CPins.GPIO_Pin = GPIO_PIN_NO_7;
	GPIO_Init(GPIOB, &I2CPins);
}

void I2C1_Inits(void) {
	I2C1Handle.pI2Cx = I2C1;
	I2C1Handle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
	I2C1Handle.I2C_Config.I2C_DeviceAddr = MY_ADDR;
	I2C1Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2;
	I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;

	I2C_Init(&I2C1Handle);
}


int main(void) {
	initialise_monitor_handles();

	// rcv buffer
	uint8_t rcv_buf[32];

	uint8_t commandCode;
	uint8_t len;

	// I2C pin inits
	I2C1_GPIOInits();

	// I2C peripheral configuration
	I2C1_Inits();

	// enable the I2C peripheral
	I2C_PeripheralControl(I2C1, ENABLE);

	// ack bit is made 1 after pe = 1
	I2C_ManageAcking(I2C1, I2C_ACK_ENABLE);


//	while (1) {
		commandCode = 0x51;

		I2C_MasterSendData(&I2C1Handle, &commandCode, 1, SLAVE_ADDR, I2C_ENABLE_SR);
		delay();
		I2C_MasterReceiveData(&I2C1Handle, &len, 1, SLAVE_ADDR, I2C_DISABLE_SR);

		commandCode = 0x52;
		I2C_MasterSendData(&I2C1Handle, &commandCode, 1, SLAVE_ADDR, I2C_ENABLE_SR);
		delay();
		I2C_MasterReceiveData(&I2C1Handle, rcv_buf, len, SLAVE_ADDR, I2C_DISABLE_SR);

		rcv_buf[len+1] = '\0';

		printf("Data: %s\n", rcv_buf);
		return 0;
//	}


}
