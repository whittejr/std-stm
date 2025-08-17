/*
 * i2c_master_rx_testing.c
 *
 *  Created on: May 13, 2025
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

// flag
uint8_t rxComplt = RESET;

I2C_Handle_t I2C1Handle;
uint8_t rcv_buf[32];

#define MY_ADDR 0x61
#define SLAVE_ADDR 0x42

I2C_Handle_t I2C1Handle;

// some data
//uint8_t someData[] = "Isabella";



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

	uint8_t commandCode;
	uint8_t len;

	// I2C pin inits
	I2C1_GPIOInits();

	// I2C peripheral configuration
	I2C1_Inits();

	//I2C IRQ configurations
		I2C_IRQITConfig(IRQ_NO_I2C1_EV,ENABLE);
		I2C_IRQITConfig(IRQ_NO_I2C1_ER,ENABLE);

		//enable the i2c peripheral
		I2C_PeripheralControl(I2C1,ENABLE);

		//ack bit is made 1 after PE=1
		I2C_ManageAcking(I2C1,I2C_ACK_ENABLE);

//		while(1)
//		{


			//to avoid button de-bouncing related issues 200ms of delay
			delay();

			commandCode = 0x51;


			while(I2C_MasterSendDataIT(&I2C1Handle,&commandCode,1,SLAVE_ADDR,I2C_ENABLE_SR) != I2C_READY);

			while(I2C_MasterReceiveDataIT(&I2C1Handle,&len,1,SLAVE_ADDR,I2C_ENABLE_SR)!= I2C_READY);



			commandCode = 0x52;
			while(I2C_MasterSendDataIT(&I2C1Handle,&commandCode,1,SLAVE_ADDR,I2C_ENABLE_SR) != I2C_READY);


			while(I2C_MasterReceiveDataIT(&I2C1Handle,rcv_buf,len,SLAVE_ADDR,I2C_DISABLE_SR)!= I2C_READY);

			rxComplt = RESET;

			//wait till rx completes
	        while(rxComplt != SET)
	        {

	        }

			rcv_buf[len+1] = '\0';

			printf("Data : %s\n",rcv_buf);

			rxComplt = RESET;

//		}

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
	     if(AppEv == I2C_EV_TX_CMPLT)
	     {
	    	 printf("Tx is completed\n");
	     }else if (AppEv == I2C_EV_RX_CMPLT)
	     {
	    	 printf("Rx is completed\n");
	    	 rxComplt = SET;
	     }else if (AppEv == I2C_ERROR_AF)
	     {
	    	 printf("Error : Ack failure\n");
	    	 //in master ack failure happens when slave fails to send ack for the byte
	    	 //sent from the master.
	    	 I2C_CloseSendData(pI2CHandle);

	    	 //generate the stop condition to release the bus
	    	 I2C_GenerateStopCondition(I2C1);

	    	 //Hang in infinite loop
	    	 while(1);
	     }
	}
