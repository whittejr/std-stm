/*
 * stm32f103xx_spi_driver.c
 *
 *  Created on: Mar 14, 2025
 *      Author: alessandro.davi
 */

#include <stdio.h>
#include "stm32f103xx_spi_driver.h"

//extern void initialise_monitor_handles(void);

//initialise_monitor_handles();
/************************************************************
 * @fn				- SPI_PCLKControl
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
void SPI_PCLKControl(SPI_RegDef_t *pSPIx, uint8_t En_Di) {
	if (En_Di == ENABLE) {
		if (pSPIx == SPI1) {
			SPI1_PCLK_EN();
		} else if (pSPIx == SPI2) {
			SPI2_PCLK_EN();
		} else if (pSPIx == SPI3) {
			SPI3_PCLK_EN();
		}
	}
}

/************************************************************
 * @fn				- SPI_Init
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
void SPI_Init(SPI_Handle_t *pSPIHandle) {
	// Config SPI_CR1 register
	uint32_t tempReg = 0;
//	pSPIHandle->pSPIx = SPI2;

	// Peripheral clock enable
	SPI_PCLKControl(pSPIHandle->pSPIx, ENABLE);
	pSPIHandle->pSPIx->CR1 = 0;  // Zera tudo antes de configurar

	// 1. Configure the device mode
	tempReg |= pSPIHandle->Config.SPI_DeviceMode << SPI_CR1_MSTR;

	// 2. Configure the bus config
	if (pSPIHandle->Config.SPI_BusConfig == SPI_BUS_CONFIG_FD) {

		// bidi mode should be cleared
		tempReg &= ~(1 << SPI_CR1_BIDIMODE);
	} else if (pSPIHandle->Config.SPI_BusConfig == SPI_BUS_CONFIG_HD) {

		// bidi mode should be set
		tempReg |= (1 << SPI_CR1_BIDIMODE);
	} else if (pSPIHandle->Config.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY) {

		// bidi mode should be cleared
		tempReg &= ~(1 << SPI_CR1_BIDIMODE);
		// RXONLY bit must be set
		tempReg |= (1 << SPI_CR1_RXONLY);
	}

//	 3. Configure the clock speed
	tempReg |= pSPIHandle->Config.SPI_SClkSpeed << SPI_CR1_BR;

	// 4. Configure the CPOL
	tempReg |= pSPIHandle->Config.SPI_CPOL << SPI_CR1_CPOL;

	// 5. Configure the CPAH
	tempReg |= pSPIHandle->Config.SPI_CPHA << SPI_CR1_CPHA;

	// 6. Configure the DFF
	tempReg |= pSPIHandle->Config.SPI_DFF << SPI_CR1_DFF;

	// 7. Configure the ssm
	tempReg |= pSPIHandle->Config.SPI_SSM << SPI_CR1_SSM;

	// 8. Configure first bit (MSB/LSB)
	tempReg |= pSPIHandle->Config.SPI_FirstBit << SPI_CR1_LSBFIRST;

	pSPIHandle->pSPIx->CR1 = tempReg;
}

/************************************************************
 * @fn				- SPI_DeInit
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
void SPI_DeInit(SPI_RegDef_t *pSPIx) {

}

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName) {
	if (pSPIx->SR & FlagName) {
		return FLAG_SET;
	}
	return FLAG_RESET;
}

/************************************************************
 * @fn				- SPI_SendData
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
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len) {
	while (Len > 0) {

		// 1. Wait until TXE is set
		while (SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET)
			;

		// 2. Check the DFF bit in CR1
		if (pSPIx->CR1 & (1 << SPI_CR1_DFF)) {

			// 16 bit frame format
			// 1. Load the data into the DR
			pSPIx->DR = *((uint16_t*) pTxBuffer);
			Len -= 2;
			(uint16_t*) pTxBuffer++;
		} else {
			// 8 bit frame format
			pSPIx->DR = *pTxBuffer;
			Len--;
			pTxBuffer++;
		}
	}
	while (SPI_GetFlagStatus(pSPIx, SPI_BUSY_FLAG) == FLAG_SET)
		;
}

/************************************************************
 * @fn				- SPI_PeripheralControl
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
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t En_Di) {
	if (En_Di == ENABLE) {
		pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	} else {
		pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
	}
}

/************************************************************
 * @fn				- SPI_SSIConfig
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
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t En_Di) {
	if (En_Di == ENABLE) {
		pSPIx->CR1 |= (1 << SPI_CR1_SSI);
	} else {
		pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
	}
}

/************************************************************
 * @fn				- SPI_ReceiveData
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
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len) {
	while (Len > 0) {

		// 1. Wait until RNXE is set
		while (SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);

		// 2. Check the DFF bit in CR1
		if (pSPIx->CR1 & (1 << SPI_CR1_DFF)) {

			// 16 bit frame format
			// 1. Load the data from DR to RxBuffer address
			*((uint16_t*) pRxBuffer) = pSPIx->DR;
			Len -= 2;
			(uint16_t*) pRxBuffer++;
		} else {
			// 8 bit frame format
			*pRxBuffer = pSPIx->DR;
			Len--;
			pRxBuffer++;
		}
	}
	while (SPI_GetFlagStatus(pSPIx, SPI_BUSY_FLAG) == FLAG_SET);
}

/************************************************************
 * @fn				- SPI_SSOEConfig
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

void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t En_Di) {
	if (En_Di == ENABLE) {
			pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
		} else {
			pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
		}
}
