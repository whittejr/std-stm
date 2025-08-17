/*
 * ds1307.c
 *
 *  Created on: Jul 1, 2025
 *      Author: alessandro.davi
 */
#include <stdint.h>
#include <string.h>

#include "ds1307.h"


//static void ds1307_i2c_pin_config(void);
//static void ds1307_i2c_config(void);
static void ds1307_write(DS1307_Handle_t *rtc, uint8_t value, uint8_t reg_addr);
static uint8_t ds1307_read(DS1307_Handle_t *rtc, uint8_t reg_addr);
static uint8_t binary_to_bcd(uint8_t value);
static uint8_t bcd_to_binary(uint8_t value);

I2C_Handle_t *g_ds1307I2cHandle = NULL;



// returns 1 : CH = 1 | init failed
// returns 0 : CH = 0 | init success
uint8_t ds1307_init(DS1307_Handle_t *rtc) {
	// ack bit is made 1 after pe = 1
	I2C_ManageAcking(DS1307_I2C, I2C_ACK_ENABLE);
	// 3. Enable the I2C peripheral
	I2C_PeripheralControl(DS1307_I2C, ENABLE);

	// 4. Make clock halt = 0
	ds1307_write(rtc, 0x00, DS1307_ADDR_SEC);

	// 5. Read back clock halt bit
	uint8_t clock_state = ds1307_read(rtc, DS1307_ADDR_SEC);
	return ( clock_state >> 7) & 0x1;
}


void ds1307_set_current_time(DS1307_Handle_t *rtc) {
	uint8_t seconds, hrs;

	seconds = binary_to_bcd(rtc->time.seconds);
	seconds &= ~(1 << 7);
	ds1307_write(rtc, seconds, DS1307_ADDR_SEC);

	ds1307_write(rtc, binary_to_bcd(rtc->time.minutes), DS1307_ADDR_MIN);

	hrs = binary_to_bcd(rtc->time.hours);

	if(rtc->time.time_format == TIME_FORMAT_24HRS) {
		hrs &= ~(1 << 6);
	} else {
		hrs |= (1 << 6);
		hrs = (rtc->time.time_format == TIME_FORMAT_12HRS_PM) ? hrs | (1 << 5) : hrs & ~(1 << 5);
	}
	ds1307_write(rtc, hrs, DS1307_ADDR_HRS);
}

void ds1307_set_current_date(DS1307_Handle_t *rtc) {
	ds1307_write(rtc, binary_to_bcd(rtc->date.date), DS1307_ADDR_DATE);
	ds1307_write(rtc, binary_to_bcd(rtc->date.month), DS1307_ADDR_MONTH);
	ds1307_write(rtc, binary_to_bcd(rtc->date.year), DS1307_ADDR_YEAR);
	ds1307_write(rtc, binary_to_bcd(rtc->date.day), DS1307_ADDR_DAY);
}

void ds1307_get_current_time(DS1307_Handle_t *rtc, RTC_time_t *rtc_time) {
	uint8_t seconds;
	uint8_t hrs;
	seconds = ds1307_read(rtc, DS1307_ADDR_SEC);

	seconds &= ~(1 << 7);

	rtc_time->seconds = bcd_to_binary(seconds);
	rtc_time->minutes = bcd_to_binary(ds1307_read(rtc, DS1307_ADDR_MIN));

	hrs = ds1307_read(rtc, DS1307_ADDR_HRS);

	if (hrs & (1 << 6)) {
		// 12hr format
		rtc_time->time_format = !((hrs & (1 << 5)) == 0);
		hrs &= ~(0x3 << 5); // Clear 6 and 5
	} else {
		// 24hr format
		rtc_time->time_format = TIME_FORMAT_24HRS;
	}

	rtc_time->hours = bcd_to_binary(hrs);
}

void ds1307_get_current_date(DS1307_Handle_t *rtc, RTC_date_t *rtc_date) {
	rtc_date->date = bcd_to_binary(ds1307_read(rtc, DS1307_ADDR_DATE));
	rtc_date->month = bcd_to_binary(ds1307_read(rtc, DS1307_ADDR_MONTH));
	rtc_date->year = bcd_to_binary(ds1307_read(rtc, DS1307_ADDR_YEAR));
	rtc_date->day = bcd_to_binary(ds1307_read(rtc, DS1307_ADDR_DAY));
}


static void ds1307_i2c_pin_config(void) {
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

//static void ds1307_i2c_pin_config(void) {
//	GPIO_Handle_t i2c_sda, i2c_scl;
//
//	memset(&i2c_sda, 0, sizeof(i2c_sda));
//	memset(&i2c_scl, 0, sizeof(i2c_scl));
//
//	i2c_sda.GPIOx = DS1307_I2C_GPIO_PORT;
//	i2c_sda.GPIO_Mode = GPIO_Mode_AF_OD;
//	i2c_sda.GPIO_Pin = DS1307_I2C_SDA_PIN;
//	i2c_sda.GPIO_Speed = GPIO_Speed_10MHz;
//	// PULL-UP O NO PULL-UP
//
//	GPIO_Init(GPIOB, &i2c_sda);
//
//	i2c_scl.GPIOx = DS1307_I2C_GPIO_PORT;
//	i2c_scl.GPIO_Mode = GPIO_Mode_AF_OD;
//	i2c_scl.GPIO_Pin = DS1307_I2C_SCL_PIN;
//	i2c_scl.GPIO_Speed = GPIO_Speed_10MHz;
//	// PULL-UP O NO PULL-UP
//
//	GPIO_Init(GPIOB, &i2c_scl);
//}

//static void ds1307_i2c_config(void) {
//	g_ds1307I2cHandle.pI2Cx = DS1307_I2C;
//	g_ds1307I2cHandle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
//	g_ds1307I2cHandle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2;
//	g_ds1307I2cHandle.I2C_Config.I2C_SCLSpeed = DS1307_I2C_SPEED;
//	I2C_Init(&g_ds1307I2cHandle);
//}

static void ds1307_write(DS1307_Handle_t *rtc, uint8_t value, uint8_t reg_addr) {
	uint8_t tx[2];
	tx[0] = reg_addr;
	tx[1] = value;
	I2C_MasterSendData(rtc->hi2c, tx, 2, DS1307_I2C_ADDRESS, I2C_DISABLE_SR);
}

static uint8_t ds1307_read(DS1307_Handle_t *rtc, uint8_t reg_addr) {
	uint8_t data;
	I2C_MasterSendData(rtc->hi2c, &reg_addr, 1, DS1307_I2C_ADDRESS, 1);
	I2C_MasterReceiveData(rtc->hi2c, &data, 1, DS1307_I2C_ADDRESS, 0);

	return data;
}

static uint8_t binary_to_bcd(uint8_t value) {
	uint8_t ten, unity, bcd;
		bcd = value;

		if (value >= 10) {
			ten = value / 10;
			unity = value % 10;

			bcd = (ten << 4) | unity;
		}
	return bcd;
}

static uint8_t bcd_to_binary(uint8_t value) {
	uint8_t ten, unity;

	ten = (value >> 4) * 10;
	unity = value & (uint8_t)0x0F;

	return (ten + unity);
}
