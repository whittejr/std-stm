/*
 * epaper_time.c
 *
 *  Created on: Jul 4, 2025
 *      Author: alessandro.davi
 */

#include "ssd1681_1.h"
#include "bmp.h"
#include <stdio.h>

#define EPD_154

int main(void) {
	epd_io_init();
	epd_init();

	uint16_t time = 2025;
	char time_str[10];
	uint8_t image[EPD_W_BUFF_SIZE * EPD_H];

	epd_paint_newimage(image, EPD_W, EPD_H, EPD_ROTATE_90, EPD_COLOR_WHITE);
	epd_paint_clear(EPD_COLOR_WHITE);

	uint16_t x_pos = (EPD_W - 32) / 2;
	uint16_t y_pos = (EPD_H - 32) / 2;
	epd_displayBW(image);

	// Mostrar a logo da Adidas na posição calculada
//	    epd_paint_showPicture(0, 0, 200, 200, logo_bitmap, EPD_COLOR_BLACK);

	// Para uma atualização completa
//	epd_displayBW(image);
//	epd_displayBW_partial(image);

	// Limpa buffer para branco
	epd_paint_clear(EPD_COLOR_WHITE);
	while (1) {
		time += 1;

		sprintf(time_str, "%u", time);



		epd_paint_showString(x_pos, y_pos, (uint8_t*) &time_str, EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);
		epd_displayBW_partial(image);

		delay_1000ms();
//		epd_enter_deepsleepmode(EPD_DEEPSLEEP_MODE2);
	}
}
