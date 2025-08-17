#include "ssd1681_1.h"
#include "bmp.h"
#include <stdio.h>
#include <string.h>

#define EPD_154

#define SECTION_CLOCK_Y  10
#define SECTION_FACE_Y   70
#define SECTION_TEMP_Y   150

#define FONT_WIDTH 12   // largura em pixels da fonte 24x12
#define FONT_HEIGHT 24  // altura da fonte 24x12

int main(void) {
	epd_io_init();
	epd_init();

	uint8_t image[EPD_W_BUFF_SIZE * EPD_H];
	epd_paint_newimage(image, EPD_W, EPD_H, EPD_ROTATE_90, EPD_COLOR_WHITE);
	epd_paint_clear(EPD_COLOR_WHITE);

	char time_str[] = "20:13";
	char temp_str[] = "Temp: 25C";

	// Centraliza texto calculando largura total (largura da fonte * número de caracteres)
	uint16_t center_x_time = (EPD_W - FONT_WIDTH * strlen(time_str)) / 2;
	uint16_t center_x_face = (EPD_W - FONT_WIDTH * 2) / 2; // para ":)" tem 2 caracteres
	uint16_t center_x_temp = (EPD_W - FONT_WIDTH * strlen(temp_str)) / 2;

	// Desenha horário no topo
	epd_paint_showString(center_x_time, SECTION_CLOCK_Y, (uint8_t *)time_str, EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);

	// Desenha linha após horário
	epd_paint_drawLine(0, SECTION_CLOCK_Y + FONT_HEIGHT, EPD_W - 1, SECTION_CLOCK_Y + FONT_HEIGHT, EPD_COLOR_BLACK);

	// Mostra "carinha" na seção central
	epd_paint_showString(center_x_face, SECTION_FACE_Y, (uint8_t *)":)", EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);

	// Desenha linha após rosto
	epd_paint_drawLine(0, SECTION_FACE_Y + FONT_HEIGHT, EPD_W - 1, SECTION_FACE_Y + FONT_HEIGHT, EPD_COLOR_BLACK);

	// Desenha temperatura na parte de baixo
	epd_paint_showString(center_x_temp, SECTION_TEMP_Y, (uint8_t *)temp_str, EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);

	// Desenha linha após temperatura
	epd_paint_drawLine(0, SECTION_TEMP_Y + FONT_HEIGHT, EPD_W - 1, SECTION_TEMP_Y + FONT_HEIGHT, EPD_COLOR_BLACK);

	// Atualiza o display
	epd_displayBW(image);

	epd_enter_deepsleepmode(EPD_DEEPSLEEP_MODE1);

	epd_reset();
	delay_1000ms();
	// Atualiza o display
	epd_displayBW(image);


	return 0;
}
