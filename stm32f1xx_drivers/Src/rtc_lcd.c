/*
 * rtc_lcd.c
 *
 *  Created on: Jul 1, 2025
 *      Author: alessandro.davi
 */

#include <stdio.h>
#include "ds1307.h"
#include "lcd.h"

#define SYSTICK_TIM_CLK   8000000UL

I2C_Handle_t g_i2c1Handle;

void i2c1_init(void) {
    g_i2c1Handle.pI2Cx = I2C1;
    g_i2c1Handle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
    g_i2c1Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2;
    g_i2c1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM; // ou FM se quiser
    I2C_Init(&g_i2c1Handle);
}

void i2c_pin_config(void) {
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

void init_systick_timer(uint32_t tick_hz) {
	uint32_t *pSRVR = (uint32_t*)0xE000E014;
	uint32_t *pSCSR = (uint32_t*)0xE000E010;

    /* calculation of reload value */
    uint32_t count_value = (SYSTICK_TIM_CLK/tick_hz)-1;

    //Clear the value of SVR
    *pSRVR &= ~(0x00FFFFFFFF);

    //load the value in to SVR
    *pSRVR |= count_value;

    //do some settings
    *pSCSR |= ( 1 << 1); //Enables SysTick exception request:
    *pSCSR |= ( 1 << 2);  //Indicates the clock source, processor clock source

    //enable the systick
    *pSCSR |= ( 1 << 0); //enables the counter
}

void number_to_string(uint8_t num, char* buf);

char* get_day_of_week(uint8_t day) {
	char* days[] = { "Domingo", "Segunda", "Terca", "Quarta", "Quinta", "Sexta", "Sábado" };

	return days[day-1];
}

// hh:mm:ss
char* time_to_string(RTC_time_t *rtc_time) {
	static char buf[9];

	buf[2] = ':';
	buf[5] = ':';

	number_to_string(rtc_time->hours, 	&buf[0]);
	number_to_string(rtc_time->minutes, &buf[3]);
	number_to_string(rtc_time->seconds, &buf[6]);

	buf[8] = '\0';

	return buf;
}

char* date_to_string(RTC_date_t *rtc_date) {
	static char buf[9];

	buf[2] = '/';
	buf[5] = '/';

	number_to_string(rtc_date->date,  &buf[0]);
	number_to_string(rtc_date->month, &buf[3]);
	number_to_string(rtc_date->year,  &buf[6]);

	buf[8] = '\0';

	return buf;
}

void number_to_string(uint8_t num, char* buf) {
	if (num < 10) {
		buf[0] = '0';
		buf[1] = num + 48;
	} else if (num >= 10 && num < 99) {
		buf[0] = (num / 10) + 48;
		buf[1] = (num % 10) + 48;
	}
}

extern void initialise_monitor_handles(void);

LCD_Handle_t lcd = {
		.address = LCD_I2C_ADDR
};

DS1307_Handle_t rtc = {
		.address = DS1307_I2C_ADDRESS
};

void set_date_time(DS1307_Handle_t *rtc) {
	rtc->date.date = 15;
	rtc->date.day = MONDAY;
	rtc->date.month = 7;
	rtc->date.year = 25;

	rtc->time.hours = 23;
	rtc->time.minutes = 59;
	rtc->time.seconds = 45;
	rtc->time.time_format = TIME_FORMAT_24HRS;

	ds1307_set_current_date(rtc);
	ds1307_set_current_time(rtc);
}

int main(void) {
	initialise_monitor_handles();
	i2c_pin_config();
	i2c1_init();

	lcd.hi2c = &g_i2c1Handle;
	rtc.hi2c = &g_i2c1Handle;

	if (ds1307_init(&rtc)) {
		printf("RTC init has failed\n");
		while(1);
	}
	init_systick_timer(1);

	set_date_time(&rtc);

	char *am_pm;
	if (rtc.time.time_format != TIME_FORMAT_24HRS) {
		am_pm = (rtc.time.time_format) ? "PM" : "AM";
		printf("Current time = %s %s\n", time_to_string(&rtc.time), am_pm);
	} else {
		printf("Current time = %s\n", time_to_string(&rtc.time));
	}
	printf("Current date = %s <%s>\n", date_to_string(&rtc.date), get_day_of_week(rtc.date.day));

	lcd_init(lcd.hi2c);
	lcd_clear(lcd.hi2c);

	return 0;
}

void SysTick_Handler(void) {
	static uint8_t last_day = 0xFF;

	RTC_time_t current_time = {0};
	RTC_date_t current_date = {0};

	ds1307_get_current_date(&rtc ,&current_date);
	ds1307_get_current_time(&rtc, &current_time);


	if (current_date.day != last_day) {
	        last_day = current_date.day;

	        lcd_clear(lcd.hi2c);

	        // Reescreve a hora (linha 0)
	        lcd_gotoxy(lcd.hi2c, 9, 1);
	        lcd_puts(lcd.hi2c, get_day_of_week(current_date.day));
	}
	lcd_gotoxy(lcd.hi2c, 0, 0);
	lcd_puts(lcd.hi2c, time_to_string(&current_time));
	lcd_gotoxy(lcd.hi2c, 0, 1);
	lcd_puts(lcd.hi2c, date_to_string(&current_date));

//	char *am_pm;
//	if (current_time.time_format != TIME_FORMAT_24HRS) {
//			am_pm = (current_time.time_format) ? "PM" : "AM";
//			printf("Current time = %s %s\n", time_to_string(&current_time), am_pm);
//		} else {
//			printf("Current time = %s\n", time_to_string(&current_time));
//		}

//	printf("Current date = %s <%s>\n", date_to_string(&current_date), get_day_of_week(current_date.day));
}
