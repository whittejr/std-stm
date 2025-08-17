/*
 * stm32f103xx_rcc_driver.h
 *
 *  Created on: May 15, 2025
 *      Author: alessandro.davi
 */

#ifndef INC_STM32F103XX_RCC_DRIVER_H_
#define INC_STM32F103XX_RCC_DRIVER_H_

#include "stm32f103xx.h"


uint32_t RCC_GetPCLK1Value(void);
uint32_t RCC_GetPCLK2Value(void);

#endif /* INC_STM32F103XX_RCC_DRIVER_H_ */
