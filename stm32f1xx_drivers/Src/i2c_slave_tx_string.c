/*
 * i2c_master_rx_testing.c
 *
 *  Created on: May 14, 2025
 *      Author: alessandro.davi
 */

#include "stm32f103xx.h"
#include "stm32f103xx_gpio_driver.h"
#include "stm32f103xx_i2c_driver.h"
#include <stdio.h>
#include "string.h"

//extern void initialise_monitor_handles(void);

void delay(void) {
	for(uint32_t i = 0; i < 500000/2; i++);
}


I2C_Handle_t I2C1Handle;
uint8_t tx_buf[32] = "STM32 Slave mode testing";

#define SLAVE_ADDR 0x42
#define MY_ADDR SLAVE_ADDR

I2C_Handle_t pI2CHandle;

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
//	initialise_monitor_handles();

	I2C1_GPIOInits();
	I2C1_Inits();

	I2C_IRQITConfig(IRQ_NO_I2C1_EV,ENABLE);
	I2C_IRQITConfig(IRQ_NO_I2C1_ER,ENABLE);
	I2C_SlaveEnableDisableCallbackEvents(I2C1, ENABLE);

	I2C_PeripheralControl(I2C1,ENABLE);

	//ack bit is made 1 after PE=1
	I2C_ManageAcking(I2C1,I2C_ACK_ENABLE);


}


	void I2C1_EV_IRQHandler (void)
	{
		I2C_EV_IRQHandling(&I2C1Handle);
	}


	void I2C1_ER_IRQHandler (void)
	{
		I2C_ER_IRQHandling(&I2C1Handle);
	}



	void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t AppEv)
	{
		static uint8_t commandCode = 0;
		static uint8_t Cnt = 0;

		if (AppEv == I2C_EV_DATA_REQ) {
			// Master wants some data. slave has to send it
			if (commandCode == 0x51) {
				I2C_SlaveSendData(pI2CHandle->pI2Cx, strlen((char*) tx_buf));
			} else if (commandCode == 0x52) {
				I2C_SlaveSendData(pI2CHandle->pI2Cx, tx_buf[Cnt++]);
			}

		} else if (AppEv == I2C_EV_DATA_RCV) {
			// Data is waiting for the slave to read. slave has to read it
			commandCode = I2C_SlaveReceiveData(pI2CHandle->pI2Cx);
		} else if (AppEv == I2C_ERROR_AF) {
			// This happes only during slave txing
			// Master has to sent the NACK. So slave understands that master doesn't need more data
			commandCode = 0xff;
			Cnt = 0;
		} else if (AppEv == I2C_EV_STOP) {
			// This happens only during slave reception
			// Master has ended the I2C communication with the slave
		}
	}
