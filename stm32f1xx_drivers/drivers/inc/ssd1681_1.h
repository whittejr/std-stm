/*
 * ssd1681.h
 *
 *  Created on: Apr 13, 2025
 *      Author: alere
 */
#ifndef INC_SSD1681_H_
#define INC_SSD1681_H_

#include "stm32f103xx.h"

#define EPD_154
#define EPD_SPI SPI2

#ifdef EPD_154
#define EPD_W 200
#define EPD_H 200
#endif

#define EPD_OK 0
#define EPD_ERROR 1

#define EPD_ROTATE_0 0
#define EPD_ROTATE_90 90
#define EPD_ROTATE_180 180
#define EPD_ROTATE_270 270

#define EPD_COLOR_WHITE 0xFF
#define EPD_COLOR_BLACK 0x00
#define EPD_COLOR_RED EPD_COLOR_BLACK

#define EPD_FONT_SIZE8x6 (8)
#define EPD_FONT_SIZE12x6 (12)
#define EPD_FONT_SIZE16x8 (16)
#define EPD_FONT_SIZE24x12 (24)

#define EPD_DEEPSLEEP_MODE1 (0x01)
#define EPD_DEEPSLEEP_MODE2 (0x03)
#define EPD_W_BUFF_SIZE ((EPD_W % 8 == 0) ? (EPD_W / 8) : (EPD_W / 8 + 1))

//typedef struct {
//	uint8_t *Image;
//	uint16_t Width;
//	uint16_t Height;
//	uint16_t WidthMemory;
//	uint16_t HeightMemory;
//	uint16_t Color;
//	uint16_t Rotate;
//	uint16_t WidthByte;
//	uint16_t HeightByte;
//} EPD_PAINT;
//extern EPD_PAINT EPD_Paint;

// *********************************** //
typedef struct {
    GPIO_RegDef_t *port;
    uint16_t pin;
} epd_pin_t;

typedef struct {
    epd_pin_t rst;
    epd_pin_t dc;
    epd_pin_t cs;
    epd_pin_t busy;
} epd_pins_t;

/*
 * Configuração principal do display e lógica de pintura
 */
typedef struct {
    epd_pins_t pins;
    SPI_RegDef_t *spi;

    uint16_t width;
    uint16_t height;
    uint8_t *framebuffer;

    // Lógica de pintura
    uint16_t rotate;
    uint16_t color;
    uint16_t width_memory;
    uint16_t height_memory;
    uint16_t width_byte;
    uint16_t height_byte;
} epd_config_t;

void epd_io_init(epd_config_t *epd);
uint8_t epd_init(epd_config_t *epd);
uint8_t epd_init_partial(epd_config_t *epd);
void epd_enter_deepsleepmode(epd_config_t *epd, uint8_t mode);
uint8_t epd_power_on(epd_config_t *epd);
uint8_t epd_power_off(epd_config_t *epd);
void epd_reset(epd_config_t *epd);
void epd_init_internalTempSensor(epd_config_t *epd);
void epd_update(epd_config_t *epd);
void epd_update_partial(epd_config_t *epd);
void epd_address_set(epd_config_t *epd, uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end);
void epd_setpos(epd_config_t *epd, uint16_t x, uint16_t y);
//void epd_display(uint8_t *Image1, uint8_t *Image2);
void epd_displayBW(epd_config_t *epd, uint8_t *Image);
void epd_displayBW_partial(epd_config_t *epd, uint8_t *Image);
void epd_displayRED(epd_config_t *epd, uint8_t *Image);
void epd_paint_newimage(epd_config_t *epd, uint8_t *image, uint16_t width, uint16_t height, uint16_t rotate, uint16_t color);
void epd_paint_setpixel(epd_config_t *epd, uint16_t Xpoint, uint16_t Ypoint, uint16_t Color);
void epd_paint_selectimage(epd_config_t *epd, uint8_t *image);
void epd_paint_clear(epd_config_t *epd, uint16_t color);
void epd_paint_drawPoint(epd_config_t *epd, uint16_t Xpoint, uint16_t Ypoint, uint16_t Color);
void epd_paint_drawLine(epd_config_t *epd, uint16_t Xstart, uint16_t Ystart, uint16_t Xend, uint16_t Yend, uint16_t Color);
void epd_paint_drawRectangle(epd_config_t *epd, uint16_t Xstart, uint16_t Ystart, uint16_t Xend, uint16_t Yend, uint16_t Color, uint8_t mode);
void epd_paint_drawCircle(epd_config_t *epd, uint16_t X_Center, uint16_t Y_Center, uint16_t Radius, uint16_t Color, uint8_t mode);
void epd_paint_showChar(epd_config_t *epd, uint16_t x, uint16_t y, uint16_t chr, uint16_t size1, uint16_t color);
void epd_paint_showString(epd_config_t *epd, uint16_t x, uint16_t y, uint8_t *chr, uint16_t size1, uint16_t color);
void epd_paint_showNum(epd_config_t *epd, uint16_t x, uint16_t y, uint32_t num, uint16_t len, uint16_t size1, uint16_t color);
void epd_paint_showChinese(epd_config_t *epd, uint16_t x, uint16_t y, uint16_t num, uint16_t size1, uint16_t color);
void epd_paint_showPicture(epd_config_t *epd, uint16_t x, uint16_t y, uint16_t sizex, uint16_t sizey, const uint8_t BMP[], uint16_t Color);

void delay_1ms();
void delay_10ms();
void delay_500ms();
void delay_100ms();
void delay_1000ms();
void delay_5000ms();
#endif /* INC_SSD1681_H_ */
