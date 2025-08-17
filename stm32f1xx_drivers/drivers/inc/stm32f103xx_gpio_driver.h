/*
 * stm32f103xx_gpio_driver.h
 *
 *  Created on: Feb 23, 2025
 *      Author: alere
 */

#ifndef INC_STM32F103XX_GPIO_DRIVER_H_
#define INC_STM32F103XX_GPIO_DRIVER_H_

#include "stm32f103xx.h"
#include <stdint.h>

/*
 * This is Configuration structure for a GPIO pin
 */
typedef struct
{
    uint8_t GPIO_PinNumber;       /*!< Possible values from @GPIO_PIN_NUMBERS */
    uint8_t GPIO_PinMode;         /*!< Possible values from @GPIO_PIN_MODES */
    uint8_t GPIO_PinINType;       /*!< Possible values from @GPIO_IN_TYPE (only for input mode) */
    uint8_t GPIO_PinOPType;       /*!< Possible values from @GPIO_OUT_TYPE (only for output mode) */
    uint8_t GPIO_PinAltFunMode;   /*!< Alternate function mode (if applicable) */
} GPIO_PinConfig_t;



/*
 * This is a Handle structure for a GPIO pin
 */

//typedef struct
//{
//    // Pointer to hold the base address of the GPIO peripheral
//    GPIO_RegDef_t *pGPIOx;         /*!< Base address of the GPIO port to which the pin belongs */
//    GPIO_PinConfig_t GPIO_PinConfig;  /*!< Configuration of the GPIO pin */
//    AFIO_RegDef_t *pAFIOx;           /*!< Pointer to the AFIO base address for alternate function configurations */
//    EXTI_RegDef_t *pEXTI;            /*!< Pointer to the EXTI base address for external interrupt configuration */
//} GPIO_Handle_t;

/* Output Maximum frequency selection */
typedef enum
{
  GPIO_Speed_10MHz = 1,
  GPIO_Speed_2MHz,
  GPIO_Speed_50MHz
}GPIOSpeed_TypeDef;

/* Configuration Mode enumeration */
typedef enum
{ GPIO_Mode_AIN = 0x0,
  GPIO_Mode_IN_FLOATING = 0x04,
  GPIO_Mode_IPD = 0x28,
  GPIO_Mode_IPU = 0x48,
  GPIO_Mode_Out_OD = 0x14,
  GPIO_Mode_Out_PP = 0x10,
  GPIO_Mode_AF_OD = 0x1C,
  GPIO_Mode_AF_PP = 0x18
}GPIOMode_TypeDef;

typedef struct {
	uint16_t GPIO_Pin;
	GPIO_RegDef_t *GPIOx;
	GPIOSpeed_TypeDef GPIO_Speed;
	GPIOMode_TypeDef GPIO_Mode;
} GPIO_Handle_t;


 /* -------------------- Function Prototypes -------------------- */

/*
 * Pheripheral Clock Setup
 */
void GPIO_PCLKControl(GPIO_RegDef_t *pGPIOx, uint8_t En_Di);

/*
 * Init and De-init
 */
void GPIO_Init(GPIO_RegDef_t *pGPIOx, GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);



/*
 * Data read and write
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value);
void GPIO_SetPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
void GPIO_ResetPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);



void AFIO_Config(GPIO_Handle_t* GPIOx, uint8_t EXTINum);
void EXTI_Config(GPIO_Handle_t* GPIOx, uint8_t EXTINum, uint8_t edgeType);
/*
 * IRQ Configuration and ISR handling
 */
void GPIO_IRQITConfig(uint8_t IRQNumber, uint8_t En_Di);
void GPIO_IRQHandling(uint8_t PinNumber);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);



// ------------------- MODEy ------------------- //

/*
 * @GPIO_PIN_NUMBERS
 * GPIO pin numbers
 */
#define GPIO_PIN_NO_0				0
#define GPIO_PIN_NO_1				1
#define GPIO_PIN_NO_2				2
#define GPIO_PIN_NO_3				3
#define GPIO_PIN_NO_4				4
#define GPIO_PIN_NO_5				5
#define GPIO_PIN_NO_6				6
#define GPIO_PIN_NO_7				7
#define GPIO_PIN_NO_8				8
#define GPIO_PIN_NO_9				9
#define GPIO_PIN_NO_10				10
#define GPIO_PIN_NO_11				11
#define GPIO_PIN_NO_12				12
#define GPIO_PIN_NO_13				13
#define GPIO_PIN_NO_14				14
#define GPIO_PIN_NO_15				15


/*
 * @GPIO_PIN_MODES
 * GPIO pin possible modes
 */
#define IN   						0
#define OUT_10  					1
#define OUT_2  						2
#define OUT_5  						3
#define GPIO_MODE_IT_FT				4
#define GPIO_MODE_IT_RT				5
#define GPIO_MODE_IT_RFT			6


#define FALLING_EDGE				0
#define RISING_EDGE					1
#define BOTH_EDGE					2

// ------------------- CNFy ------------------- //

/*
 * @GPIO_IN_TYPE
 * GPIO pin possible INPUT types
 */
#define GPIO_IN_ANALOG       		0			/*!< ANALOG - OUTPUT */
#define GPIO_IN_FLOATING     		1			/*!< FLOATING - OUTPUT */
#define GPIO_IN_PUD         		2			/*!< PULLUP / PULLDOWN - OUTPUT */


/*
 * @GPIO_OUT_TYPE
 * GPIO pin possible OUTPUT types
 */
#define GPIO_OUT_PP       			0			/*!< PUSH-PULL - OUTPUT */
#define GPIO_OUT_OD     			1			/*!< OPEN DRAIN - OUTPUT */
#define GPIO_OUT_AF_PP         		2			/*!< ALTERNATE FUNCTION PUSH-PULL - OUTPUT */
#define GPIO_OUT_AF_OD				3			/*!< ALTERNATE FUNCTION OPEN DRAIN - OUTPUT */




#endif /* INC_STM32F103XX_GPIO_DRIVER_H_ */
