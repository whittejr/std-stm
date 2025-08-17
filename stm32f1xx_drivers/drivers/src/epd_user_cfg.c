/*
 * epd_user_cfg.c
 *
 *  Created on: Jul 7, 2025
 *      Author: alessandro.davi
 */

#include "ssd1681_1.h"

#define EPD_W 200
#define EPD_H 200

// Framebuffer global
static uint8_t framebuffer[(EPD_W / 8) * EPD_H];

// Instância do display
epd_config_t epd = {
	.pins = {
        .rst = {GPIOA, GPIO_PIN_NO_8},
        .dc    = {GPIOB, GPIO_PIN_NO_14},
        .cs    = {GPIOB, GPIO_PIN_NO_12},
        .busy  = {GPIOA, GPIO_PIN_NO_15}
    },
    .spi = SPI2,

    .width = EPD_W,
    .height = EPD_H,
    .framebuffer = framebuffer,

    .rotate = EPD_ROTATE_0,
    .color = EPD_COLOR_WHITE,
    .width_memory = EPD_W,
    .height_memory = EPD_H,
    .width_byte = (EPD_W % 8 == 0) ? (EPD_W / 8) : (EPD_W / 8 + 1),
    .height_byte = EPD_H
};

