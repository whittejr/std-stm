/*
 * stm32f103xx_gpio_driver.c
 *
 *  Created on: Feb 23, 2025
 *      Author: alere
 */

#include "stm32f103xx_gpio_driver.h"
#include <stdint.h>
#include <stdio.h>
//extern void initialise_monitor_handles(void);


/************************************************************
 * @fn				- GPIO_PCLKControl
 * @brief			- This function enables or disables peripheral clock for given the GPIO port
 *
 * @param[in]		- base address of the gpio peripheral
 * @param[in]		- ENABLE or DISABLE macros
 * @param[in]		-
 *
 * @return 			- none
 *
 * @note			- none
 */
void GPIO_PCLKControl(GPIO_RegDef_t *pGPIOx, uint8_t En_Di)
{
	if (En_Di == ENABLE)
	{
		if (pGPIOx == GPIOA) {
			GPIOA_PCLK_EN();
		} else if (pGPIOx == GPIOB) {
			GPIOB_PCLK_EN();
		} else if (pGPIOx == GPIOC) {
			GPIOC_PCLK_EN();
		} else {
		// TODO
		}
	}
}


/************************************************************
 * @fn				- GPIO_Init
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */

void GPIO_Init(GPIO_RegDef_t *pGPIOx, GPIO_Handle_t *pGPIOHandle)
{
	GPIO_PCLKControl(pGPIOx, ENABLE);

    uint32_t currentmode = 0x00, pos = 0x00;
    uint32_t tmpreg = 0x00, pinmask = 0x00;

    // Extrai o modo de operação do pino
    currentmode = (uint32_t) pGPIOHandle->GPIO_Mode & (uint32_t) 0x0F; //pega os 4 bits menos significantes

    // Se o pino de configuração incluir uma velocidade, adicione a configuração de velocidade
    if (((uint32_t)pGPIOHandle->GPIO_Mode) & (uint32_t)0x10) // verifica se é saída
    {
        currentmode |= (uint32_t)pGPIOHandle->GPIO_Speed;
    }

    // Verifique se o pino está no intervalo de 0 a 7 (CRL)
    if (pGPIOHandle->GPIO_Pin < 8)
    {
        tmpreg = pGPIOx->CRL;

        // Identifica a posição do pino (desloca o pino corretamente dentro do CRL)
        pos = pGPIOHandle->GPIO_Pin * 4;

        // Limpa os 4 bits correspondentes ao pino
        pinmask = (0x0F) << pos;
        tmpreg &= ~pinmask;

        // Aplica a configuração do pino
        tmpreg |= (currentmode << pos);

        // Aplica a configuração no CRL
        pGPIOx->CRL = tmpreg;

        // Se o modo for de entrada, configura o tipo de entrada (pull-up, pull-down)
        if (pGPIOHandle->GPIO_Mode == GPIO_Mode_IPD)
        {
        	pGPIOx->BSRR = (1 << pGPIOHandle->GPIO_Pin);  // Reseta o pino (pull-down)
        }
        else if (pGPIOHandle->GPIO_Mode == GPIO_Mode_IPU)
        {
        	pGPIOx->BSRR = (1 << (pGPIOHandle->GPIO_Pin + 16));  // Set pino (pull-up)
        }
    }
    // Verifique se o pino está no intervalo de 8 a 15 (CRH)
    else if (pGPIOHandle->GPIO_Pin < 16)
    {
        tmpreg = pGPIOx->CRH;

        // Identifica a posição do pino (desloca corretamente)
        pos = (pGPIOHandle->GPIO_Pin - 8) * 4;

        // Limpa os 4 bits correspondentes ao pino
        pinmask = (0x0F) << pos;
        tmpreg &= ~pinmask;

        // Aplica a configuração do pino
        tmpreg |= (currentmode << pos);

        // Aplica a configuração no CRH
        pGPIOx->CRH = tmpreg;

        // Se o modo for de entrada, configura o tipo de entrada (pull-up, pull-down)
        if (pGPIOHandle->GPIO_Mode == GPIO_Mode_IPD)
        {
        	pGPIOx->BSRR = (1 << pGPIOHandle->GPIO_Pin);  // Reseta o pino (pull-down)
        }
        else if (pGPIOHandle->GPIO_Mode == GPIO_Mode_IPU)
        {
        	pGPIOx->BSRR = (1 << (pGPIOHandle->GPIO_Pin + 16));  // Set pino (pull-up)
        }
    }
}




//void GPIO_Init(GPIO_RegDef_t *GP)


/************************************************************
 * @fn				- GPIO_DeInit
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
	if (pGPIOx == GPIOA) {
		GPIOA_REG_RST();
	} else if (pGPIOx == GPIOB) {
		GPIOB_REG_RST();
	} else if (pGPIOx == GPIOC) {
		GPIOC_REG_RST();
	} else {
	// TODO
		}
}

/************************************************************
 * @fn				- GPIO_ReadFromInputPin
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	uint8_t value;
	value = (uint8_t) ((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return value;
}

/************************************************************
 * @fn				- GPIO_ReadFromInputPort
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
	uint16_t value;
	value = (uint8_t) pGPIOx->IDR;
	return value;
}

/************************************************************
 * @fn				- GPIO_ReadFromOutputPin
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value)
{
	if (Value == GPIO_PIN_SET) {
		// write 1 to the otput data register at the bit field corresponding pinNumber
		pGPIOx->ODR |= (1 << PinNumber);
	} else {
		pGPIOx->ODR &= ~(1 << PinNumber);
		// write 0 to the otput data register at the bit field corresponding pinNumber
	}
}

/************************************************************
 * @fn				- GPIO_ReadFromOutputPort
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value)
{
	pGPIOx->ODR = Value;
}

/************************************************************
 * @fn				- GPIO_ToggleOutputPin
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	pGPIOx->ODR ^= (1 << PinNumber);
}


/************************************************************
 * @fn				- GPIO_SetPin
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */

void GPIO_SetPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber) {
    pGPIOx->BSRR |= (1 << PinNumber); // Escreve diretamente: atômico
}

/************************************************************
 * @fn				- GPIO_ResetPin
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */

void GPIO_ResetPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber) {
	pGPIOx->BSRR |= (1 << (PinNumber + 16)); // Bits 16–31 do BSRR fazem reset
}

/*
 * IRQ Configuration and ISR handling
 */


/************************************************************
 * @fn				- GPIO_IRQConfig
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */
void GPIO_IRQITConfig(uint8_t IRQNumber, uint8_t En_Di)
{
	if (En_Di == ENABLE) {

		if (IRQNumber <= 31) {
			// program ISER0 register | 0 to 31
			*NVIC_ISER0 |= (1 << IRQNumber);

		} else if (IRQNumber > 31 && IRQNumber < 64) {
			// program ISER1 register | 32 to 63
			*NVIC_ISER1 |= (1 << (IRQNumber % 32));

		} else if (IRQNumber >= 64 && IRQNumber < 96) {
			// program ISER2 register | 64 to 95
			*NVIC_ISER2 |= (1 << (IRQNumber % 64));
		}
	} else {
		if (IRQNumber <= 31) {
			// program ICER0 register | 0 to 31
			*NVIC_ICER0 |= (1 << IRQNumber);

		} else if (IRQNumber > 31 && IRQNumber < 64) {
			// program ICER1 register | 32 to 63
			*NVIC_ICER1 |= (1 << (IRQNumber % 32));

		} else if (IRQNumber >= 64 && IRQNumber < 96) {
			// program ICER2 register | 64 to 95
			*NVIC_ICER2 |= (1 << (IRQNumber % 64));

		}
	}
}

void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority) {
	// 1. find out the IPR register
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);

	*(NVIC_PR_BASE_ADDR + (iprx *  4)) |= (IRQPriority << shift_amount);
	printf("%p", NVIC_PR_BASE_ADDR);
}

/************************************************************
 * @fn				- GPIO_IRQHandling
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */
void GPIO_IRQHandling(uint8_t PinNumber)
{
	if (EXTI->PR  & (1 << PinNumber))
		EXTI->PR |= (1 << PinNumber);
}




/************************************************************
 * @fn				- AFIO_Config
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */
//void AFIO_Config(GPIO_Handle_t* GPIOx, uint8_t EXTINum) {
//    uint8_t exti_reg_index = EXTINum / 4;      // Determina qual EXTICR (registrador) usar
//    uint8_t exti_line_shift = (EXTINum % 4) * 4; // Define a posição do pino dentro do EXTICR
//
//    // Limpa a configuração existente do EXTICR para o pino
//    AFIO->EXTICR[exti_reg_index] &= ~(0x0F << exti_line_shift); // Limpa os 4 bits relacionados ao pino
//
//    // Determina o número do GPIO para configurar (ex: GPIOB seria 1, GPIOC seria 2...)
////    uint8_t gpioPortNumber = GPIOx->pGPIOx == GPIOB ? 1 :
////                             (GPIOx->pGPIOx == GPIOC ? 2 : 0); // Adapte conforme os pinos que usa
//
//    // Mapeia o pino do GPIO para o EXTI correspondente
//    AFIO->EXTICR[exti_reg_index] |= (gpioPortNumber << exti_line_shift); // Mapeia o pino de GPIO para EXTI
//}
//


/************************************************************
 * @fn				- EXTI_Config
 * @brief			-
 *
 * @param[in]		-
 * @param[in]		-
 * @param[in]		-
 *
 * @return 			-
 *
 * @note			-
 */
void EXTI_Config(GPIO_Handle_t* GPIOx, uint8_t EXTINum, uint8_t edgeType) {
    // 1. Configura o pino GPIO para o EXTI via AFIO (isso já é feito na função AFIO_Config)
    AFIO_Config(GPIOx, EXTINum);

    // 2. Configura a borda de disparo para o EXTI (Borda de subida ou borda de descida)
    if (edgeType == FALLING_EDGE) {
        EXTI->FTSR |= (1 << EXTINum);  // Habilita a borda de descida para EXTI
        EXTI->RTSR &= ~(1 << EXTINum); // Desabilita a borda de subida para EXTI
    } else if (edgeType == RISING_EDGE) {
        EXTI->RTSR |= (1 << EXTINum);  // Habilita a borda de subida para EXTI
        EXTI->FTSR &= ~(1 << EXTINum); // Desabilita a borda de descida para EXTI
    } else if (edgeType == BOTH_EDGE) {
        EXTI->RTSR |= (1 << EXTINum);  // Habilita a borda de subida para EXTI
        EXTI->FTSR |= (1 << EXTINum);  // Habilita a borda de descida para EXTI
    }

    // 3. Habilita a máscara de interrupção no EXTI (habilita o pino específico para gerar interrupção)
    EXTI->IMR |= (1 << EXTINum);
}
