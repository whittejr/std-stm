/*
 * stm32f103xx_spi_driver.h
 *
 *  Created on: Mar 14, 2025
 *      Author: alessandro.davi
 */

#include "stm32f103xx.h"

#ifndef INC_STM32F103XX_SPI_DRIVER_H_
#define INC_STM32F103XX_SPI_DRIVER_H_


/*
 * This is a Configuration structure for SPI
 */
typedef struct {
    uint8_t SPI_DeviceMode;        // Modo: Master/Slave
    uint8_t SPI_BusConfig;        // Modo: Master/Slave
    uint8_t SPI_SClkSpeed;    // Prescaler para definir a velocidade
    uint8_t SPI_CPOL;        // Polaridade do clock
    uint8_t SPI_CPHA;        // Fase do clock
    uint8_t SPI_DFF;         // Data Frame Format (8 ou 16 bits)
    uint8_t SPI_SSM;
    uint8_t SPI_FirstBit;
} SPI_Config_t;


/*
 * This is a Handle structure for SPI
 */
typedef struct {
    SPI_RegDef_t *pSPIx;  // Ponteiro para os registradores do SPI
    SPI_Config_t Config;     // Configuração do SPI
} SPI_Handle_t;



/*
 * Pheripheral Clock Setup
 */
void SPI_PCLKControl(SPI_RegDef_t *pSPIx, uint8_t En_Di);

/*
 * Init and De-init
 */
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);


/*
 * Data Send and Receive
 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);


/*
 * IRQ Configuration and ISR Handling
 */
void SPI_IRQITConfig(uint8_t IRQNumber, uint8_t En_Di);
void SPI_IRQHandling(SPI_Handle_t *pHandle);
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);


/*
 * Other peripheral control APIS
 */
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t En_Di);
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t En_Di);
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t En_Di);
uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName);
/*
 * SPI MACROS
 */

/*
 * @SPI_DeviceMode
 */
#define SPI_DEVICE_MODE_MASTER 1
#define SPI_DEVICE_MODE_SLAVE  0


/*
 * @SPI_BusConfig
 */
#define SPI_BUS_CONFIG_FD				1
#define SPI_BUS_CONFIG_HD				2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY	3


/*
 * @SPI_SClkSpeed
 */
#define SPI_SCLK_SPEED_DIV2				0
#define SPI_SCLK_SPEED_DIV4				1
#define SPI_SCLK_SPEED_DIV8				2
#define SPI_SCLK_SPEED_DIV16 			3
#define SPI_SCLK_SPEED_DIV32			4
#define SPI_SCLK_SPEED_DIV64			5
#define SPI_SCLK_SPEED_DIV128			6
#define SPI_SCLK_SPEED_DIV256			7

/*
 * @SPI_DFF
 */
#define SPI_DFF_8BITS					0
#define SPI_DFF_16BITS					1

/*
 * @SPI_CPOL
 */
#define SPI_CPOL_HIGH					1
#define SPI_CPOL_LOW					0

/*
 * @SPI_CPHA
 */
#define SPI_CPHA_HIGH					1
#define SPI_CPHA_LOW					0


/*
 * @SPI_SSM
 */
#define SPI_SSM_EN						1
#define SPI_SSM_DI						0


/*
 * SPI related status flags definitions
 */
#define SPI_TXE_FLAG					( 1 << SPI_SR_TXE)
#define SPI_RXNE_FLAG					( 1 << SPI_SR_RXNE)
#define SPI_BUSY_FLAG					( 1 << SPI_SR_BSY)


#define SPI_FIRSTBIT_MSB	0
#define SPI_FIRSTBIT_LSB	1

#endif /* INC_STM32F103XX_SPI_DRIVER_H_ */
