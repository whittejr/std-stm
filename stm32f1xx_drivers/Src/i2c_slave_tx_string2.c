/*
 * i2c_slave_tx_string2 .c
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

uint32_t data_len= 0;
uint8_t Tx_buf[] = "HiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHiHi...123";
uint8_t commandCode;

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

	data_len = strlen((char*)Tx_buf);

	I2C1_GPIOInits();
	I2C1_Inits();

	I2C_IRQITConfig(IRQ_NO_I2C1_EV,ENABLE);
	I2C_IRQITConfig(IRQ_NO_I2C1_ER,ENABLE);
	I2C_SlaveEnableDisableCallbackEvents(I2C1, ENABLE);
	I2C_PeripheralControl(I2C1,ENABLE);
	//ack bit is made 1 after PE=1
	I2C_ManageAcking(I2C1,I2C_ACK_ENABLE);

	while(1);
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
		static uint32_t cnt = 0;
		static uint32_t w_ptr = 0;

		if (AppEv == I2C_EV_DATA_REQ) {
			//Master is requesting for the data . send data
			if(commandCode == 0x51)
			{
				//Here we are sending 4 bytes of length information
				I2C_SlaveSendData(I2C1,((data_len >> ((cnt%4) * 8)) & 0xFF));
				cnt++;
			}else if (commandCode == 0x52)
			{
				//sending Tx_buf contents indexed by w_ptr variable
				I2C_SlaveSendData(I2C1,Tx_buf[w_ptr++]);
			}

		} else if (AppEv == I2C_EV_DATA_RCV) {
			// Data is waiting for the slave to read. slave has to read it
			commandCode = I2C_SlaveReceiveData(pI2CHandle->pI2Cx);

		} else if (AppEv == I2C_ERROR_AF) {
			//This will happen during slave transmitting data to master .
			// slave should understand master needs no more data
			//slave concludes end of Tx

			//if the current active code is 0x52 then dont invalidate
			if(! (commandCode == 0x52))
				commandCode = 0XFF;

			//reset the cnt variable because its end of transmission
			cnt = 0;

			//Slave concludes it sent all the bytes when w_ptr reaches data_len
			if(w_ptr >= (data_len))
			{
				w_ptr=0;
				commandCode = 0xff;
			}

		} else if (AppEv == I2C_EV_STOP) {
			// This happens only during slave reception
			// Master has ended the I2C communication with the slave
			cnt = 0;
		}

	}
