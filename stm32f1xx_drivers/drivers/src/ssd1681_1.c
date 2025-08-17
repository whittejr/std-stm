/*
 * ssd1681.c
 *
 *  Created on: Apr 13, 2025
 *      Author: alere
 */

#include "stm32f103xx.h"
#include "stm32f103xx_gpio_driver.h"
#include "ssd1681_1.h"
#include "epdfont.h"
#include "stm32f103xx_spi_driver.h"

// epaper module
// res pin  -> pa8
// busy pin -> pa15
// d/c pin  -> pb14
// cs pin   -> pb12
// sck pin  -> pb13
// mosi pin -> pb15

//EPD_PAINT EPD_Paint;

static uint8_t _hibernating = 1;

static const unsigned char lut_partial[] = { 0x0, 0x40, 0x0, 0x0, 0x0, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x0, 0x0, 0x80, 0x80, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x40, 0x40, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
		0x0, 0x0, 0x80, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0A, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x2, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x22, 0x22, 0x22,
		0x22, 0x22, 0x22, 0x0, 0x0, 0x0, };

/*
 * FUNCTIONS
 */
#include <stdint.h>

void delay_1ms() {
	volatile uint32_t i;
	for (i = 0; i < 1140; i++) {
		// Espera vazia
	}
}

void delay_10ms() {
	for (int j = 0; j < 10; j++) {
		delay_1ms();
	}
}

void delay_50ms() {
	for (int j = 0; j < 50; j++) {
		delay_1ms();
	}
}

void delay_100ms() {
	for (int j = 0; j < 100; j++) {
		delay_1ms();
	}
}

void delay_1000ms() {
	for (int j = 0; j < 1000; j++) {
		delay_1ms();
	}
}

void delay_5000ms() {
	for (int j = 0; j < 5000; j++) {
		delay_1ms();
	}
}

void epd_res_set(epd_config_t *epd) {
	GPIO_SetPin(epd->pins.rst.port, epd->pins.rst.pin);
}

void epd_res_reset(epd_config_t *epd) {
	GPIO_ResetPin(epd->pins.rst.port, epd->pins.rst.pin);
}

void epd_dc_set(epd_config_t *epd) {
	GPIO_SetPin(epd->pins.dc.port, epd->pins.dc.pin);
}

void epd_dc_reset(epd_config_t *epd) {
	GPIO_ResetPin(epd->pins.dc.port, epd->pins.dc.pin);
}

void epd_cs_set(epd_config_t *epd) {
	GPIO_SetPin(epd->pins.cs.port, epd->pins.cs.pin);
}

void epd_cs_reset(epd_config_t *epd) {
	GPIO_ResetPin(epd->pins.cs.port, epd->pins.cs.pin);
}

uint8_t epd_is_busy(epd_config_t *epd) {
	return GPIO_ReadFromInputPin(epd->pins.busy.port, epd->pins.busy.pin) == RESET ? 0 : 1;
}

void epd_io_init(epd_config_t *epd) {
    GPIO_Handle_t GPIOHandle = { 0 };
    SPI_Handle_t SPIHandle = { 0 };

    // --- RESET pin ---
    GPIOHandle.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIOHandle.GPIO_Pin = epd->pins.rst.pin;
    GPIOHandle.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(epd->pins.rst.port, &GPIOHandle);
    GPIO_WriteToOutputPin(epd->pins.rst.port, epd->pins.rst.pin, SET);

    // --- BUSY pin ---
    GPIOHandle.GPIO_Mode = GPIO_Mode_IPD;
    GPIOHandle.GPIO_Pin = epd->pins.busy.pin;
    GPIO_Init(epd->pins.busy.port, &GPIOHandle);

    // --- DC pin ---
    GPIOHandle.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIOHandle.GPIO_Pin = epd->pins.dc.pin;
    GPIOHandle.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(epd->pins.dc.port, &GPIOHandle);

    // --- SPI SDA (MOSI) ---
    GPIOHandle.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIOHandle.GPIO_Pin = GPIO_PIN_NO_15;  // fixo no seu hardware
    GPIOHandle.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIOHandle);

    // --- SPI SCK ---
    GPIOHandle.GPIO_Pin = GPIO_PIN_NO_13;
    GPIO_Init(GPIOB, &GPIOHandle);

    // --- CS pin ---
    GPIOHandle.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIOHandle.GPIO_Pin = epd->pins.cs.pin;
    GPIOHandle.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(epd->pins.cs.port, &GPIOHandle);
    GPIO_WriteToOutputPin(epd->pins.cs.port, epd->pins.cs.pin, SET);

    // --- SPI Config ---
    SPIHandle.pSPIx = epd->spi;
    SPIHandle.Config.SPI_DFF        = SPI_DFF_8BITS;
    SPIHandle.Config.SPI_SClkSpeed  = SPI_SCLK_SPEED_DIV32;
    SPIHandle.Config.SPI_BusConfig  = SPI_BUS_CONFIG_FD;
    SPIHandle.Config.SPI_FirstBit   = SPI_FIRSTBIT_MSB;
    SPIHandle.Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
    SPIHandle.Config.SPI_CPOL       = SPI_CPOL_HIGH;
    SPIHandle.Config.SPI_CPHA       = SPI_CPHA_HIGH;
    SPIHandle.Config.SPI_SSM        = SPI_SSM_EN;

    SPI_Init(&SPIHandle);
    SPI_SSOEConfig(epd->spi, ENABLE);
    SPI_PeripheralControl(epd->spi, ENABLE);
}


/************************************************************
 * @fn				- epd_write_reg
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			- Blocking call
 */
void epd_write_reg(epd_config_t *epd, uint8_t reg) {
	epd_dc_reset(epd);
	epd_cs_reset(epd);

	SPI_SendData(epd->spi, &reg, 1);

	epd_cs_set(epd);
	epd_dc_set(epd);
}

/************************************************************
 * @fn				- epd_write_data
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			- Blocking call
 */
void epd_write_data(epd_config_t *epd, uint8_t data) {
	epd_cs_reset(epd);

	SPI_SendData(epd->spi, &data, 1);

	epd_cs_set(epd);
}

void _epd_write_data(epd_config_t *epd, uint8_t data) {

//  while (SPI_I2S_GetFlagStatus(EPD_SPI, SPI_I2S_FLAG_TXE) == RESET);
//  SPI_I2S_SendData(EPD_SPI, data);
	SPI_SendData(epd->spi, &data, 1);

}

void _epd_write_data_over(epd_config_t *epd) {
	while (SPI_GetFlagStatus(epd->spi, SPI_BUSY_FLAG) != 0)
		;
}

/************************************************************
 * @fn				- epd_wait_busy
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			- Blocking call
 */
uint8_t epd_wait_busy(epd_config_t *epd) {
	uint32_t timeout = 0;
	while (epd_is_busy(epd)) {
		timeout++;
		if (timeout > 40000) {
			return 1;
		}
		delay_1ms();
	}
	return 0;
}

/************************************************************
 * @fn				- epd_reset
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			- Blocking call
 */
void epd_reset(epd_config_t *epd) {
	epd_res_reset(epd);
	delay_50ms();
	epd_res_set(epd);
	delay_50ms();
	_hibernating = 0;
}

uint8_t epd_init(epd_config_t *epd) {
	if (_hibernating)
		epd_reset(epd);

	if (epd_wait_busy(epd))
		return 1;

	epd_write_reg(epd, 0x12); // SWRESET
	delay_10ms();

	if (epd_wait_busy(epd))
		return 1;

#if defined(EPD_29) || defined(EPD_213) || defined(EPD_154)
	epd_write_reg(epd, 0x01); // Driver output control

	epd_write_data(epd, 0xC7);
	epd_write_data(epd, 0x00);
	epd_write_data(epd, 0x01);
#endif

	epd_write_reg(epd, 0x11); // data entry mode
	epd_write_data(epd, 0x01);

	epd_write_reg(epd, 0x44); // set Ram-X address start/end position
	epd_write_data(epd, 0x00);
	epd_write_data(epd, 0x18);

	epd_write_reg(epd, 0x45);  // set Ram-Y address start/end position
	epd_write_data(epd, 0xC7);
	epd_write_data(epd, 0x00);
	epd_write_data(epd, 0x00);
	epd_write_data(epd, 0x00);

	epd_write_reg(epd, 0x3C); // BorderWavefrom
	epd_write_data(epd, 0x05);

	epd_write_reg(epd, 0x18); // Read built-in temperature sensor
	epd_write_data(epd, 0x80);

	epd_setpos(epd, 0, 0);

	if (epd_power_on(epd))
		return 1;

	return 0;
}

uint8_t epd_init_partial(epd_config_t *epd) {
	if (epd_init(epd))
		return 1;

	return 0;
}

void epd_enter_deepsleepmode(epd_config_t *epd, uint8_t mode) {
	epd_power_off(epd);
	epd_write_reg(epd, 0x10);
	epd_write_data(epd, mode);
	_hibernating = 1;
}

uint8_t epd_power_on(epd_config_t *epd) {
	epd_write_reg(epd, 0x22); // Display Update Control
	epd_write_data(epd, 0xc7);

	epd_write_reg(epd, 0x20); // Activate Display Update Sequence

	return epd_wait_busy(epd);
}

uint8_t epd_power_off(epd_config_t *epd) {
	epd_write_reg(epd, 0x22); // Display Update Control
	epd_write_data(epd, 0x83);
	epd_write_reg(epd, 0x20); // Activate Display Update Sequence
	delay_100ms();

	return epd_wait_busy(epd);
}

void epd_init_internalTempSensor(epd_config_t *epd) {
	epd_write_reg(epd, 0x18);
	epd_write_data(epd, 0x80);

	epd_write_reg(epd, 0x1A);
	epd_write_data(epd, 0x7F);
}

void epd_update(epd_config_t *epd) {
	epd_write_reg(epd, 0x22); // Display Update Control
	epd_write_data(epd, 0xF4);

	epd_write_reg(epd, 0x20); // Activate Display Update Sequence

	epd_wait_busy(epd);
}

void epd_update_partial(epd_config_t *epd) {
	epd_write_reg(epd, 0x22); // Display Update Control
	epd_write_data(epd, 0xFC);

	epd_write_reg(epd, 0x20); // Activate Display Update Sequence

	epd_wait_busy(epd);
}

void epd_address_set(epd_config_t *epd, uint16_t x_start, uint16_t y_start, uint16_t x_end,
		uint16_t y_end) {
	epd_write_reg(epd, 0x44); // SET_RAM_X_ADDRESS_START_END_POSITION
	epd_write_data(epd,(x_start >> 3) & 0xFF);
	epd_write_data(epd, (x_end >> 3) & 0xFF);

	epd_write_reg(epd, 0x45); // SET_RAM_Y_ADDRESS_START_END_POSITION
	epd_write_data(epd, y_start & 0xFF);
	epd_write_data(epd, (y_start >> 8) & 0xFF);
	epd_write_data(epd, y_end & 0xFF);
	epd_write_data(epd, (y_end >> 8) & 0xFF);
}

void epd_setpos(epd_config_t *epd, uint16_t x, uint16_t y) {
	uint8_t _x;
	uint16_t _y;

	_x = x / 8;

	_y = 199 - y;

	epd_write_reg(epd, 0x4E); // set RAM x address count to 0;
	epd_write_data(epd, _x);
	epd_write_reg(epd, 0x4F); // set RAM y address count to 0x127;
	epd_write_data(epd, _y & 0xff);
	epd_write_data(epd, _y >> 8 & 0x01);
}

void epd_writedata(epd_config_t *epd, uint8_t *Image1, uint32_t length) {
	epd_cs_reset(epd);
	for (uint32_t j = 0; j < length; j++) {
		_epd_write_data(epd, Image1[j]);
	}
	_epd_write_data_over(epd);
	epd_cs_set(epd);
}

void epd_writedata2(epd_config_t *epd, uint8_t data, uint32_t length) {
	epd_cs_reset(epd);
	for (uint32_t j = 0; j < length; j++) {
		_epd_write_data(epd, data);
	}
	_epd_write_data_over(epd);
	epd_cs_set(epd);
}

//void epd_display(uint8_t *Image1, uint8_t *Image2) {
//	uint32_t Width, Height, i, j;
//	uint32_t k = 0;
//	Width = EPD_H;
//	Height = EPD_W_BUFF_SIZE;
//
//	epd_setpos(0, 0);
//
//	epd_write_reg(0x24);
//	epd_writedata(Image1, Width * Height);
//
//	epd_setpos(0, 0);
//
//	epd_write_reg(0x26);
//	k = 0;
//	epd_cs_reset();
//	for (j = 0; j < Height; j++) {
//		for (i = 0; i < Width; i++) {
//			_epd_write_data(~Image2[k]);
//			k++;
//		}
//	}
//	_epd_write_data_over();
//	epd_cs_set();
//
//	epd_update();
//}

void epd_displayBW(epd_config_t *epd, uint8_t *Image) {
	uint32_t Width, Height;

	Width = EPD_H;
	Height = EPD_W_BUFF_SIZE;

	epd_setpos(epd, 0, 0);
	epd_write_reg(epd, 0x26);
	epd_writedata(epd, Image, Width * Height);

	epd_setpos(epd, 0, 0);
	epd_write_reg(epd, 0x24);
	epd_writedata(epd, Image, Width * Height);

	epd_update(epd);
}

void epd_displayBW_partial(epd_config_t *epd, uint8_t *Image) {
	uint32_t Width, Height;

	Width = EPD_H;
	Height = EPD_W_BUFF_SIZE;

	epd_setpos(epd, 0, 0);
	epd_write_reg(epd, 0x24);
	epd_writedata(epd, Image, Width * Height);

	epd_update_partial(epd);

	epd_setpos(epd, 0, 0);
	epd_write_reg(epd, 0x26);
	epd_writedata(epd, Image, Width * Height);
}

void epd_displayRED(epd_config_t *epd, uint8_t *Image) {
	uint32_t Width, Height;

	Width = EPD_H;
	Height = EPD_W_BUFF_SIZE;

	epd_setpos(epd, 0, 0);

	epd_write_reg(epd, 0x26);
	epd_writedata(epd, Image, Width * Height);

	epd_update(epd);
}

void epd_paint_newimage(epd_config_t *epd, uint8_t *image,
                        uint16_t width, uint16_t height,
                        uint16_t rotate, uint16_t color) {
    epd->framebuffer = image;

    epd->width_memory = width;
    epd->height_memory = height;
    epd->color = color;
    epd->width_byte = (width % 8 == 0) ? (width / 8) : (width / 8 + 1);
    epd->height_byte = height;
    epd->rotate = rotate;

    if (rotate == EPD_ROTATE_0 || rotate == EPD_ROTATE_180) {
        epd->width = height;
        epd->height = width;
    } else {
        epd->width = width;
        epd->height = height;
    }
}


void epd_paint_setpixel(epd_config_t *epd, uint16_t Xpoint, uint16_t Ypoint, uint16_t Color) {
	uint16_t X, Y;
	uint32_t Addr;
	uint8_t Rdata;

	switch (epd->rotate) {
	case 0:
		X = epd->width_memory - Ypoint - 1;
		Y = Xpoint;
		break;
	case 90:
		X = epd->width_memory - Xpoint - 1;
		Y = epd->height_memory - Ypoint - 1;
		break;
	case 180:
		X = Ypoint;
		Y = epd->height_memory - Xpoint - 1;
		break;
	case 270:
		X = Xpoint;
		Y = Ypoint;
		break;
	default:
		return;
	}

	Addr = X / 8 + Y * epd->width_byte;

	Rdata = epd->framebuffer[Addr];
	if (Color == EPD_COLOR_BLACK) {
		epd->framebuffer[Addr] = Rdata & ~(0x80 >> (X % 8));
	} else {
		epd->framebuffer[Addr] = Rdata | (0x80 >> (X % 8));
	}
}


void epd_paint_clear(epd_config_t *epd, uint16_t color) {
	uint16_t x, y;
	uint32_t addr;

	for (y = 0; y < epd->height_byte; y++) {
		for (x = 0; x < epd->width_byte; x++) {
			addr = x + y * epd->width_byte;
			epd->framebuffer[addr] = (uint8_t) color;
		}
	}
}


void epd_paint_selectimage(epd_config_t *epd, uint8_t *image) {
	epd->framebuffer = image;
}

void epd_paint_drawPoint(epd_config_t *epd, uint16_t Xpoint, uint16_t Ypoint, uint16_t Color) {
	if (Xpoint > 0 && Ypoint > 0 &&
	    Xpoint <= epd->height_memory &&
	    Ypoint <= epd->width_memory) {
		epd_paint_setpixel(epd, Xpoint - 1, Ypoint - 1, Color);
	}
}

void epd_paint_drawLine(epd_config_t *epd, uint16_t Xstart, uint16_t Ystart, uint16_t Xend,
		uint16_t Yend, uint16_t Color) {
	uint16_t Xpoint, Ypoint;
	int32_t dx, dy;
	int32_t XAddway, YAddway;
	int32_t Esp;
	char Dotted_Len;
	Xpoint = Xstart;
	Ypoint = Ystart;
	dx = (int) Xend - (int) Xstart >= 0 ? Xend - Xstart : Xstart - Xend;
	dy = (int) Yend - (int) Ystart <= 0 ? Yend - Ystart : Ystart - Yend;

	XAddway = Xstart < Xend ? 1 : -1;
	YAddway = Ystart < Yend ? 1 : -1;

	Esp = dx + dy;
	Dotted_Len = 0;

	for (;;) {
		Dotted_Len++;
		epd_paint_drawPoint(epd, Xpoint, Ypoint, Color);
		if (2 * Esp >= dy) {
			if (Xpoint == Xend)
				break;
			Esp += dy;
			Xpoint += XAddway;
		}
		if (2 * Esp <= dx) {
			if (Ypoint == Yend)
				break;
			Esp += dx;
			Ypoint += YAddway;
		}
	}
}

void epd_paint_drawRectangle(epd_config_t *epd, uint16_t Xstart, uint16_t Ystart, uint16_t Xend,
		uint16_t Yend, uint16_t Color, uint8_t mode) {
	uint16_t i;
	if (mode) {
		for (i = Ystart; i < Yend; i++) {
			epd_paint_drawLine(epd, Xstart, i, Xend, i, Color);
		}
	} else {
		epd_paint_drawLine(epd, Xstart, Ystart, Xend, Ystart, Color);
		epd_paint_drawLine(epd, Xstart, Ystart, Xstart, Yend, Color);
		epd_paint_drawLine(epd, Xend, Yend, Xend, Ystart, Color);
		epd_paint_drawLine(epd, Xend, Yend, Xstart, Yend, Color);
	}
}

void epd_paint_drawCircle(epd_config_t *epd, uint16_t X_Center, uint16_t Y_Center, uint16_t Radius,
		uint16_t Color, uint8_t mode) {
	uint16_t Esp, sCountY;
	uint16_t XCurrent, YCurrent;
	XCurrent = 0;
	YCurrent = Radius;
	Esp = 3 - (Radius << 1);
	if (mode) {
		while (XCurrent <= YCurrent) { // Realistic circles
			for (sCountY = XCurrent; sCountY <= YCurrent; sCountY++) {
				epd_paint_drawPoint(epd, X_Center + XCurrent, Y_Center + sCountY,
						Color); // 1
				epd_paint_drawPoint(epd, X_Center - XCurrent, Y_Center + sCountY,
						Color); // 2
				epd_paint_drawPoint(epd, X_Center - sCountY, Y_Center + XCurrent,
						Color); // 3
				epd_paint_drawPoint(epd, X_Center - sCountY, Y_Center - XCurrent,
						Color); // 4
				epd_paint_drawPoint(epd, X_Center - XCurrent, Y_Center - sCountY,
						Color); // 5
				epd_paint_drawPoint(epd, X_Center + XCurrent, Y_Center - sCountY,
						Color); // 6
				epd_paint_drawPoint(epd, X_Center + sCountY, Y_Center - XCurrent,
						Color); // 7
				epd_paint_drawPoint(epd, X_Center + sCountY, Y_Center + XCurrent,
						Color);
			}
			if ((int) Esp < 0)
				Esp += 4 * XCurrent + 6;
			else {
				Esp += 10 + 4 * (XCurrent - YCurrent);
				YCurrent--;
			}
			XCurrent++;
		}
	} else { // Draw a hollow circle
		while (XCurrent <= YCurrent) {
			epd_paint_drawPoint(epd, X_Center + XCurrent, Y_Center + YCurrent,
					Color); // 1
			epd_paint_drawPoint(epd, X_Center - XCurrent, Y_Center + YCurrent,
					Color); // 2
			epd_paint_drawPoint(epd, X_Center - YCurrent, Y_Center + XCurrent,
					Color); // 3
			epd_paint_drawPoint(epd, X_Center - YCurrent, Y_Center - XCurrent,
					Color); // 4
			epd_paint_drawPoint(epd, X_Center - XCurrent, Y_Center - YCurrent,
					Color); // 5
			epd_paint_drawPoint(epd, X_Center + XCurrent, Y_Center - YCurrent,
					Color); // 6
			epd_paint_drawPoint(epd, X_Center + YCurrent, Y_Center - XCurrent,
					Color); // 7
			epd_paint_drawPoint(epd, X_Center + YCurrent, Y_Center + XCurrent,
					Color); // 0
			if ((int) Esp < 0)
				Esp += 4 * XCurrent + 6;
			else {
				Esp += 10 + 4 * (XCurrent - YCurrent);
				YCurrent--;
			}
			XCurrent++;
		}
	}
}

void epd_paint_showChar(epd_config_t *epd, uint16_t x, uint16_t y, uint16_t chr, uint16_t size1,
		uint16_t color) {
	uint16_t i, m, temp, size2, chr1;
	uint16_t x0, y0;
	x += 1, y += 1, x0 = x, y0 = y;
	if (x - size1 > EPD_H)
		return;
	if (size1 == 8)
		size2 = 6;
	else
		size2 = (size1 / 8 + ((size1 % 8) ? 1 : 0)) * (size1 / 2);
	chr1 = chr - ' ';
	for (i = 0; i < size2; i++) {
		if (size1 == 8) {
			temp = asc2_0806[chr1][i];
		} // 0806
		else if (size1 == 12) {
			temp = asc2_1206[chr1][i];
		} // 1206
		else if (size1 == 16) {
			temp = asc2_1608[chr1][i];
		} // 1608
		else if (size1 == 24) {
			temp = asc2_2412[chr1][i];
		} // 2412
		else
			return;
		for (m = 0; m < 8; m++) {
			if (temp & 0x01)
				epd_paint_drawPoint(epd, x, y, color);
			else
				epd_paint_drawPoint(epd, x, y, !color);
			temp >>= 1;
			y++;
		}
		x++;
		if ((size1 != 8) && ((x - x0) == size1 / 2)) {
			x = x0;
			y0 = y0 + 8;
		}
		y = y0;
	}
}

void epd_paint_showString(epd_config_t *epd, uint16_t x, uint16_t y, uint8_t *chr, uint16_t size1,
		uint16_t color) {
	while (*chr != '\0') {
		epd_paint_showChar(epd, x, y, *chr, size1, color);
		chr++;
		if (size1 == 8) {
			x += 6;
			if (x > EPD_H - 6)
				break;
		} else {
			x += size1 / 2;
			if (x > EPD_H - size1 / 2)
				break;
		}
	}
}

static uint32_t _Pow(uint16_t m, uint16_t n) {
	uint32_t result = 1;
	while (n--) {
		result *= m;
	}
	return result;
}

void epd_paint_showNum(epd_config_t *epd, uint16_t x, uint16_t y, uint32_t num, uint16_t len,
		uint16_t size1, uint16_t color) {
	uint8_t t, temp, m = 0;
	if (size1 == 8)
		m = 2;
	for (t = 0; t < len; t++) {
		temp = (num / _Pow(10, len - t - 1)) % 10;
		if (temp == 0) {
			epd_paint_showChar(epd, x + (size1 / 2 + m) * t, y, '0', size1, color);
		} else {
			epd_paint_showChar(epd, x + (size1 / 2 + m) * t, y, temp + '0', size1,
					color);
		}
	}
}

void epd_paint_showChinese(epd_config_t *epd, uint16_t x, uint16_t y, uint16_t num, uint16_t size1,
		uint16_t color) {
	uint16_t m, temp;
	uint16_t x0, y0;
	uint16_t i, size3 = (size1 / 8 + ((size1 % 8) ? 1 : 0)) * size1;
	x += 1, y += 1, x0 = x, y0 = y;
	for (i = 0; i < size3; i++) {
		if (size1 == 16) {
			temp = Hzk1[num][i];
		} // 16*16
		else if (size1 == 24) {
			temp = Hzk2[num][i];
		} // 24*24
		else if (size1 == 32) {
			temp = Hzk3[num][i];
		} // 32*32
		else if (size1 == 64) {
			temp = Hzk4[num][i];
		} // 64*64
		else
			return;
		for (m = 0; m < 8; m++) {
			if (temp & 0x01)
				epd_paint_drawPoint(epd, x, y, color);
			else
				epd_paint_drawPoint(epd, x, y, !color);
			temp >>= 1;
			y++;
		}
		x++;
		if ((x - x0) == size1) {
			x = x0;
			y0 = y0 + 8;
		}
		y = y0;
	}
}

void epd_paint_showPicture(epd_config_t *epd, uint16_t x, uint16_t y, uint16_t sizex,
		uint16_t sizey, const uint8_t BMP[], uint16_t Color) {
	uint16_t j = 0;
	uint16_t i, n = 0, temp = 0, m = 0;
	uint16_t x0 = x;
	uint16_t y0 = y;

	// Calcular o número de bytes horizontais por linha
	uint16_t sizex_bytes = sizex / 8 + ((sizex % 8) ? 1 : 0);

	// Loop por linhas (top to bottom)
	for (n = 0; n < sizey; n++) {
		// Loop por bytes horizontais (da esquerda para a direita)
		for (i = 0; i < sizex_bytes; i++) {
			if (j < (sizex_bytes * sizey)) {
				temp = BMP[j++];
			} else {
				break;
			}

			for (m = 0; m < 8; m++) {
				uint16_t px = x0 + i * 8 + m;
				uint16_t py = y0 + n;

				if (px < EPD_W && py < EPD_H) {
					if (temp & (0x80 >> m)) { // Bit mais significativo primeiro
						epd_paint_drawPoint(epd, px, py, !Color);
					} else {
						epd_paint_drawPoint(epd, px, py, Color);
					}
				}

				// Parar se já desenhou todos os pixels da linha
				if ((i * 8 + m + 1) >= sizex) {
					break;
				}
			}
		}
	}
}
