/*
 * teste_epaper.c
 *
 *  Created on: Apr 13, 2025
 *      Author: alere
 */

#include "ssd1681_1.h"
#include "bmp.h"
#include <stdio.h>

// define for White Black Red Epaper Module
//#define EPD_BWR
#define EPD_154

uint8_t image_bw[EPD_W_BUFF_SIZE * EPD_H];
#ifdef EPD_BWR
uint8_t image_red[EPD_W_BUFF_SIZE * EPD_H];
#endif


/*********************************************************************
 * @fn      main
 *
 * @brief   Main program.
 *
 * @return  none
 */

/**
 * @brief Limpa toda a tela para branco e atualiza o display
 *
 * Esta função preenche o buffer de imagem com branco e
 * realiza uma atualização completa do display
 */

//void test_epaper_refresh(void) {
//    // Inicializa o hardware
//    epd_io_init();
//
//    // Inicializa o display
//    epd_init();
//
//    // Inicializa buffer de imagem
//    epd_paint_newimage(image_bw, EPD_W, EPD_H, EPD_ROTATE_180, EPD_COLOR_WHITE);
//
//    // Loop de atualização para visualização do refresh
//    for (int i = 0; i < 5; i++) {  // 5 ciclos de atualização
//        // 1. Preenche o buffer com branco
//        epd_paint_clear(EPD_COLOR_WHITE);
//
//        // Atualiza display (modo completo para ver o flickering)
//        epd_displayBW(image_bw);
//
//        // Aguarda para visualização
//        delay_5000ms();
//
//        // 2. Preenche o buffer com preto
//        epd_paint_clear(EPD_COLOR_BLACK);
//
//        // Atualiza display
//        epd_displayBW(image_bw);
//
//        // Aguarda para visualização
//        delay_5000ms();
//    }
//
//    // Deixa o display em estado conhecido (branco)
//    epd_paint_clear(EPD_COLOR_WHITE);
//    epd_displayBW(image_bw);
//
//    // Opcional: coloca o display em modo de baixo consumo após o teste
//    epd_enter_deepsleepmode(EPD_DEEPSLEEP_MODE1);
//}

int main(void) {
	uint8_t text[20];

//    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
//    SystemCoreClockUpdate();
//    systick_config();
//    USART_Printf_Init(115200);
//    board_button_init();
//    board_led_init();

	epd_io_init();

	epd_init();

//	test_epaper_refresh();



	// ----------------------------------------------- //
#ifdef EPD_BWR
	#ifdef EPD_42
  epd_paint_newimage(image_bw, EPD_W, EPD_H, EPD_ROTATE_270, EPD_COLOR_WHITE);
  epd_paint_newimage(image_red, EPD_W, EPD_H, EPD_ROTATE_270, EPD_COLOR_WHITE);
	#else
    epd_paint_newimage(image_bw, EPD_W, EPD_H, EPD_ROTATE_180, EPD_COLOR_WHITE);
    epd_paint_newimage(image_red, EPD_W, EPD_H, EPD_ROTATE_180, EPD_COLOR_WHITE);
	#endif

    epd_paint_selectimage(image_bw);
    epd_paint_clear(EPD_COLOR_WHITE);

    epd_paint_selectimage(image_red);
    epd_paint_clear(EPD_COLOR_WHITE);

	#ifdef EPD_42
		epd_paint_showPicture((EPD_W - 250) / 2, (EPD_H - 122) / 2, 250, 122, gImage_4, EPD_COLOR_WHITE);
		#else
	epd_paint_showPicture((EPD_H - 250) / 2, (EPD_W - 122) / 2, 250, 122, gImage_4, EPD_COLOR_WHITE);
	#endif

    epd_display(image_bw, image_red);
	epd_enter_deepsleepmode(EPD_DEEPSLEEP_MODE1);

    delay(8000);

	epd_init();

    epd_paint_selectimage(image_bw);
    epd_paint_clear(EPD_COLOR_WHITE);
#ifdef EPD_213
    epd_paint_showString(10, 0, (uint8_t *)&"2.13 Epaper Module", EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);
    epd_paint_showString(10, 50, (uint8_t *)&"with 250 x 122 resolution", EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);
#endif
#ifdef EPD_29
	epd_paint_showString(10, 0, (uint8_t *)&"2.9 Epaper Module", EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);
	epd_paint_showString(10, 50, (uint8_t *)&"with 296 x 128 resolution", EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);
#endif
#ifdef EPD_42
	epd_paint_showString(10, 0, (uint8_t *)&"4.2 Inch Epaper Module", EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);
	epd_paint_showString(10, 50, (uint8_t *)&"with 400 x 300 resolution", EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);
#endif
	epd_paint_showString(10, 29, (uint8_t *)&"Designed By WeAct Studio", EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);

    epd_paint_selectimage(image_red);
    epd_paint_clear(EPD_COLOR_WHITE);

    sprintf((char *)&text, ">> Hello World.");
    epd_paint_showString(10, 71, text, EPD_FONT_SIZE24x12, EPD_COLOR_RED);

#if 1
    epd_paint_showString(10,100,(uint8_t *)&"CH32F103C8T6 Example",EPD_FONT_SIZE16x8,EPD_COLOR_RED);
#else
	epd_paint_drawRectangle(10, 103, EPD_H - 10, 116, EPD_COLOR_RED, 1);
#endif

    epd_display(image_bw, image_red);

#else
#ifdef EPD_42
  epd_paint_newimage(image_bw, EPD_W, EPD_H, EPD_ROTATE_270, EPD_COLOR_WHITE);
#else
	epd_paint_newimage(image_bw, EPD_W, EPD_H, EPD_ROTATE_180, EPD_COLOR_WHITE);
#endif

	epd_paint_selectimage(image_bw);

#ifdef EPD_154
  epd_paint_clear(EPD_COLOR_WHITE);
	#else
	epd_paint_clear(EPD_COLOR_WHITE);
#ifdef EPD_42
		epd_paint_showPicture((EPD_W - 250) / 2, (EPD_H - 122) / 2, 250, 122, gImage_4, EPD_COLOR_WHITE);
		#else
	epd_paint_showPicture((EPD_H - 250) / 2, (EPD_W - 122) / 2, 250, 122,
			gImage_4, EPD_COLOR_WHITE);
#endif
#endif

	epd_displayBW(image_bw);
//	epd_enter_deepsleepmode(EPD_DEEPSLEEP_MODE1);

//	delay(5000);
	delay_5000ms();

	epd_init_partial();

	epd_paint_selectimage(image_bw);
	epd_paint_clear(EPD_COLOR_WHITE);
#ifdef EPD_154
  epd_paint_showString(10, 0, (uint8_t *)&"Alessandro Davi", EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);
	epd_paint_showString(10, 23, (uint8_t *)&"Teste Imagem", EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);
	epd_paint_showString(10, 48, (uint8_t *)&"Medic Wealth", EPD_FONT_SIZE12x6, EPD_COLOR_BLACK);
	epd_paint_showString(10, 60, (uint8_t *)&"EUREKA", EPD_FONT_SIZE12x6, EPD_COLOR_BLACK);
	epd_paint_showPicture((EPD_H - 200) / 2,130,200,64,gImage_5,EPD_COLOR_WHITE);
#endif
#ifdef EPD_213
    epd_paint_showString(10, 0, (uint8_t *)&"2.13 Epaper Module", EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);
    epd_paint_showString(10, 50, (uint8_t *)&"with 250 x 122 resolution", EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);
    epd_paint_showString(10, 29, (uint8_t *)&"Designed By WeAct Studio", EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);
#endif
#ifdef EPD_29
	epd_paint_showString(10, 0, (uint8_t *)&"2.9 Epaper Module", EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);
	epd_paint_showString(10, 50, (uint8_t *)&"with 296 x 128 resolution", EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);
	epd_paint_showString(10, 29, (uint8_t *)&"Designed By WeAct Studio", EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);
#endif
#ifdef EPD_42
	epd_paint_showString(10, 0, (uint8_t *)&"4.2 Inch Epaper Module", EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);
	epd_paint_showString(10, 50, (uint8_t *)&"with 400 x 300 resolution", EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);
	epd_paint_showString(10, 29, (uint8_t *)&"Designed By WeAct Studio", EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);
#endif
#if 1
	epd_paint_showString(10, 100, (uint8_t*) &"CH32F103C8T6 Example",
	EPD_FONT_SIZE16x8, EPD_COLOR_BLACK);
#else
	epd_paint_drawRectangle(10, EPD_W-20, EPD_H - 10, EPD_W-6, EPD_COLOR_BLACK, 1);
#endif

	sprintf((char*) &text, ">> Partial Mode");
	epd_paint_showString(10, 71, text, EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);

	epd_displayBW_partial(image_bw);

//	delay(1000);
	delay_1000ms();

	for (uint32_t i = 123; i < 8 * 123; i += 123) {
//		sprintf((char*) &text, ">> Num=%d     ", i);
		epd_paint_showString(10, 71, text, EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);

		epd_displayBW_partial(image_bw);

//		delay(100);
		delay_100ms();
	}

	sprintf((char*) &text, ">> Hello World.");
	epd_paint_showString(10, 71, text, EPD_FONT_SIZE24x12, EPD_COLOR_BLACK);
	epd_displayBW_partial(image_bw);

//	delay(1000);
	delay_1000ms();

	epd_update();
#endif

//	epd_enter_deepsleepmode(EPD_DEEPSLEEP_MODE1);

//	uint32_t tick, toggle_tick;
//	tick = 0;
//	toggle_tick = 250;

	while (1);

//	while (1) {
//		tick++;
//		if (tick % toggle_tick == 0) {
//			board_led_toggle();
//		}
//		if (board_button_getstate()) {
//			while (board_button_getstate()) {
//				Delay_Ms(50);
//			}
//			if (toggle_tick == 250) {
//				toggle_tick = 100;
//			} else {
//				toggle_tick = 250;
//			}
//		}
//		delay(1);
//	}
}

