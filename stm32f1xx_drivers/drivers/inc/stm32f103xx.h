/*
 * stm32f103xx.h
 *
 *  Created on: Feb 23, 2025
 *      Author: alere
 */

#ifndef INC_STM32F103XX_H_
#define INC_STM32F103XX_H_

#include <stdint.h>

#define __vo volatile

/********************* START: Processor Specific Details ******************** */
/*
 * ARM Cortex Mx Processor NVIC ISERx register addresses
 */

#define NVIC_ISER0					((__vo uint32_t*) 0xE000E100)
#define NVIC_ISER1					((__vo uint32_t*) 0xE000E104)
#define NVIC_ISER2					((__vo uint32_t*) 0xE000E108)
#define NVIC_ISER3					((__vo uint32_t*) 0xE000E10C)

/*
 * ARM Cortex Mx Processor NVIC ICERx register addresses
 */

#define NVIC_ICER0					((__vo uint32_t*) 0xE000E180)
#define NVIC_ICER1					((__vo uint32_t*) 0xE000E184)
#define NVIC_ICER2					((__vo uint32_t*) 0xE000E188)
#define NVIC_ICER3					((__vo uint32_t*) 0xE000E18C)

/*
 * ARM Cortex Mx Processor Priority Register Address Calculation
 */
#define NVIC_PR_BASE_ADDR			((__vo uint32_t*) 0xE000E400)

/*
 * ARM Cortex Mx Processor number of priority bits implemented in Priority Register
 */
#define NO_PR_BITS_IMPLEMENTED		4

/*
 * base addresses of Flash and SRAM memories
 */
#define FLASH_BASEADDR				0x08000000U
#define SRAM1_BASEADDR				0x20000000U
//#define SRAM2_BASEADDR
#define ROM							0x1FFFF000U
#define SRAM 						SRAM1_BASEADDR

/*
 * AHBx and APBx Bus Peripheral base addresses
 */
#define PERIPH_BASE					0x40000000U
#define APB1PERIPH_BASE				PERIPH_BASE
#define APB2PERIPH_BASE				0x40010000U
#define AHBPERIPH_BASE  			0x40020000U  // ✅ CORRETO!
//#define AHBPERIPH_BASE				0x40018000U

/*
 * Base addresses of peripherals which are hanging on APB2 bus
 * TODO: Complete for all other peripherals
 */

/*
 * GPIOS
 */
#define AFIO_BASEADDR				(APB2PERIPH_BASE + 0x0000)  // 0x40010000
#define GPIOA_BASEADDR				(APB2PERIPH_BASE + 0x0800)
#define GPIOB_BASEADDR			    (APB2PERIPH_BASE + 0x0C00)
#define GPIOC_BASEADDR			    (APB2PERIPH_BASE + 0x1000)

/*
 * ADCs
 */
#define ADC1_BASEADDR				(APB2PERIPH_BASE + 0x2400)
#define ADC2_BASEADDR				(APB2PERIPH_BASE + 0x2800)
#define ADC3_BASEADDR				(APB2PERIPH_BASE + 0x3C00)

/*
 * Timers
 */
#define TIM1_BASEADDR				(APB2PERIPH_BASE + 0x2C00)
#define TIM8_BASEADDR				(APB2PERIPH_BASE + 0x3400)
#define TIM9_BASEADDR				(APB2PERIPH_BASE + 0x4C00)
#define TIM10_BASEADDR				(APB2PERIPH_BASE + 0x5000)
#define TIM11_BASEADDR				(APB2PERIPH_BASE + 0x5400)

/*
 * SPI
 */
#define SPI1_BASEADDR								(APB2PERIPH_BASE + 0x3000)
#define SPI2_BASEADDR              	(APB1PERIPH_BASE + 0x3800)
#define SPI3_BASEADDR              	(APB1PERIPH_BASE + 0x3C00)

/*
 * I2C
 */
#define I2C1_BASEADDR								(APB1PERIPH_BASE + 0x5400)
#define I2C2_BASEADDR 							(APB1PERIPH_BASE + 0x5800)

/*
 * USART
 */
#define USART1_BASEADDR				(APB2PERIPH_BASE + 0x3800)
#define USART2_BASEADDR				(APB1PERIPH_BASE + 0x4400)
#define USART3_BASEADDR				(APB1PERIPH_BASE + 0x4800)
#define UART4_BASEADDR				(APB1PERIPH_BASE + 0x4C00)
#define UART5_BASEADDR				(APB1PERIPH_BASE + 0x5000)

/*
 * EXT
 */
#define EXTI_BASEADDR				(APB2PERIPH_BASE + 0x0400)

// -------------------------------------------------------------------

/*
 * Base addresses of peripherals which are hanging on AHB bus
 * TODO: Complete for all other peripherals
 */

/*
 * RCC
 */
#define RCC_BASEADDR				(AHBPERIPH_BASE + 0x1000)

/****************************** f register definition structures ********************/

typedef struct {
	__vo uint32_t CRL;
	__vo uint32_t CRH;
	__vo uint32_t IDR;
	__vo uint32_t ODR;
	__vo uint32_t BSRR;
	__vo uint32_t BRR;
	__vo uint32_t LCKR;
} GPIO_RegDef_t;

/*
 * peripheral definitions (peripheral base addresses typecasted to xxx_RegDef_t)
 */
#define GPIOA	((GPIO_RegDef_t*) GPIOA_BASEADDR)
#define GPIOB	((GPIO_RegDef_t*) GPIOB_BASEADDR)
#define GPIOC	((GPIO_RegDef_t*) GPIOC_BASEADDR)

#define RCC		((RCC_RegDef_t*)  RCC_BASEADDR)
#define EXTI	((EXTI_RegDef_t*) EXTI_BASEADDR)
#define AFIO	((AFIO_RegDef_t*) AFIO_BASEADDR)

#define SPI1 	((SPI_RegDef_t *)SPI1_BASEADDR)
#define SPI2 	((SPI_RegDef_t *)SPI2_BASEADDR)
#define SPI3 	((SPI_RegDef_t *)SPI3_BASEADDR)

#define I2C1 	((I2C_RegDef_t *) I2C1_BASEADDR)
#define I2C2 	((I2C_RegDef_t *) I2C2_BASEADDR)

#define USART1	((USART_RegDef_t *) USART1_BASEADDR)
#define USART2	((USART_RegDef_t *) USART2_BASEADDR)
#define USART3	((USART_RegDef_t *) USART3_BASEADDR)
#define UART4	((USART_RegDef_t *) UART4_BASEADDR)
#define UART5	((USART_RegDef_t *) UART5_BASEADDR)
/****************************** peripheral register definition structures for RCC ********************/

typedef struct {
	__vo uint32_t CR;
	__vo uint32_t CFGR;
	__vo uint32_t CIR;
	__vo uint32_t APB2RSTR;
	__vo uint32_t APB1RSTR;
	__vo uint32_t AHBENR;
	__vo uint32_t APB2ENR;
	__vo uint32_t APB1ENR;
	__vo uint32_t BDCR;
	__vo uint32_t CSR;
	__vo uint32_t AHBSTR;
	__vo uint32_t CFGR2;
} RCC_RegDef_t;

/****************************** peripheral register definition structures for EXTI ********************/

typedef struct {
	__vo uint32_t IMR; /*!< Description>			Addres offset: 0x00 */
	__vo uint32_t EMR; /*!< Description>			Addres offset: 0x04 */
	__vo uint32_t RTSR; /*!< Description>			Addres offset: 0x08 */
	__vo uint32_t FTSR; /*!< Description>			Addres offset: 0x0C */
	__vo uint32_t SWIER; /*!< Description>			Addres offset: 0x0x */
	__vo uint32_t PR; /*!< Description>			Addres offset: 0x0x */
} EXTI_RegDef_t;

typedef struct {
	__vo uint32_t EVCR; /*!< Description>			Addres offset: 0x00 */
	__vo uint32_t MAPR; /*!< Description>			Addres offset: 0x04 */
	__vo uint32_t EXTICR[4]; /*!< Description>			Addres offset: 0x08 */
	__vo uint32_t MAPR2; /*!< Description>			Addres offset: 0x0C */
} AFIO_RegDef_t;

/****************************** peripheral register definition structures for I2C ********************/
typedef struct {
	__vo uint32_t CR1;
	__vo uint32_t CR2;
	__vo uint32_t OAR1;
	__vo uint32_t OAR2;
	__vo uint32_t DR;
	__vo uint32_t SR1;
	__vo uint32_t SR2;
	__vo uint32_t CCR;
	__vo uint32_t TRISE;
} I2C_RegDef_t;

/****************************** peripheral register definition structures for SPI ********************/
typedef struct {
	__vo uint32_t CR1;
	__vo uint32_t CR2;
	__vo uint32_t SR;
	__vo uint32_t DR;
	__vo uint32_t CRCPR;
	__vo uint32_t RXCRCR;
	__vo uint32_t TXCRCR;
	__vo uint32_t I2SCFGR;
	__vo uint32_t I2SPR;
} SPI_RegDef_t;

/****************************** peripheral register definition structures for USART ********************/
typedef struct {
	__vo uint32_t SR;
	__vo uint32_t DR;
	__vo uint32_t BRR;
	__vo uint32_t CR1;
	__vo uint32_t CR2;
	__vo uint32_t CR3;
	__vo uint32_t GTPR;
} USART_RegDef_t;

// ------- ENABLE MACROS --------------------

/*
 * Clock Enable Macros for GPIOx peripherals
 */
#define AFIO_PCLK_EN()	( RCC->APB2ENR |= (1 << 0) )
#define GPIOA_PCLK_EN()	( RCC->APB2ENR |= (1 << 2) )
#define GPIOB_PCLK_EN()	( RCC->APB2ENR |= (1 << 3) )
#define GPIOC_PCLK_EN()	( RCC->APB2ENR |= (1 << 4) )

/*
 * Clock Enable Macros for I2Cx peripherals
 */
#define I2C1_PCLK_EN()	( RCC->APB1ENR |= (1 << 21) )
#define I2C2_PCLK_EN()	( RCC->APB1ENR |= (1 << 22) )

/*
 * Clock Enable Macros for SPIx peripherals
 */
#define SPI1_PCLK_EN()	( RCC->APB2ENR |= (1 << 12) )
#define SPI2_PCLK_EN()	( RCC->APB1ENR |= (1 << 14) )
#define SPI3_PCLK_EN()	( RCC->APB1ENR |= (1 << 15) )

/*
 * Clock Enable Macros for USARTx peripherals
 */
#define USART1_PCLK_EN()	( RCC->APB2ENR |= (1 << 14) )
#define USART2_PCLK_EN()	( RCC->APB1ENR |= (1 << 17) )
#define USART3_PCLK_EN()	( RCC->APB1ENR |= (1 << 18) )
#define UART4_PCLK_EN()		( RCC->APB1ENR |= (1 << 19) )
#define UART5_PCLK_EN()		( RCC->APB1ENR |= (1 << 20) )

/*
 * Clock Enable Macros for SYSCFG peripheral
 */
//#define SYSCFG_PCLK_EN()	( )
// ------- DISABLE MACROS --------------------
/*
 * Clock Disable Macros for GPIOx peripherals
 */
#define AFIO_PCLK_DI()	( RCC->APB2ENR &= ~(1 << 0) )
#define GPIOA_PCLK_DI()	( RCC->APB2ENR &= ~(1 << 2) )
#define GPIOB_PCLK_DI()	( RCC->APB2ENR &= ~(1 << 3) )
#define GPIOC_PCLK_DI()	( RCC->APB2ENR &= ~(1 << 4) )

/*
 * Clock Disable Macros for I2Cx peripherals
 */
#define I2C1_PCLK_DI()	( RCC->APB1ENR &= ~(1 << 21) )
#define I2C2_PCLK_DI()	( RCC->APB1ENR &= ~(1 << 22) )

/*
 * Clock Disable Macros for SPIx peripherals
 */
#define SPI1_PCLK_DI()	( RCC->APB2ENR &= ~(1 << 12) )
#define SPI2_PCLK_DI()	( RCC->APB1ENR &= ~(1 << 14) )

/*
 * Clock Disable Macros for USARTx peripherals
 */
#define USART1_PCLK_DI()	( RCC->APB2ENR &= ~(1 << 14) )
#define USART2_PCLK_DI()	( RCC->APB1ENR &= ~(1 << 17) )
#define USART3_PCLK_DI()	( RCC->APB1ENR &= ~(1 << 18)

/*
 * Macros to reset GPIOx peripherals
 */
#define GPIOA_REG_RST()		do {(RCC->APB2RSTR |= (1 << 2)); (RCC->APB2RSTR &= ~(1 << 2)); } while(0)
#define GPIOB_REG_RST()		do {(RCC->APB2RSTR |= (1 << 3)); (RCC->APB2RSTR &= ~(1 << 3)); } while(0)
#define GPIOC_REG_RST()		do {(RCC->APB2RSTR |= (1 << 4)); (RCC->APB2RSTR &= ~(1 << 4)); } while(0)

/*
 * Returns port code for given GPIOx base address
 */
#define GPIO_BASE_ADDR_TO_CODE(x)	   ((x == GPIOA)? 0 : \
										(x == GPIOB)? 1 : \
										(x == GPIOC)? 2 : 0)

/*
 * Definição das IRQs para EXTI no STM32F103C8T6
 */
#define IRQ_NO_EXTI0      6   // EXTI0 Interrupt
#define IRQ_NO_EXTI1      7   // EXTI1 Interrupt
#define IRQ_NO_EXTI2      8   // EXTI2 Interrupt
#define IRQ_NO_EXTI3      9   // EXTI3 Interrupt
#define IRQ_NO_EXTI4      10  // EXTI4 Interrupt
#define IRQ_NO_EXTI9_5    23  // EXTI5 até EXTI9 Interrupt
#define IRQ_NO_EXTI15_10  40  // EXTI10 até EXTI15 Interrupt
#define IRQ_NO_SPI1		  35
#define IRQ_NO_SPI2		  36
#define IRQ_NO_SPI3		  51
#define IRQ_NO_I2C1_EV	  31
#define IRQ_NO_I2C1_ER	  32
#define IRQ_NO_I2C2_EV	  33
#define IRQ_NO_I2C2_ER	  34

#define NVIC_IRQ_PRI0		0
#define NVIC_IRQ_PRI15		15

// generic macros

#define ENABLE 			1
#define DISABLE 		0
#define SET				ENABLE
#define RESET 			DISABLE
#define GPIO_PIN_SET	SET
#define GPIO_PIN_RESET	RESET
#define FLAG_RESET		RESET
#define FLAG_SET 		SET

/****************************************************************
 * Bit position definitions of SPI peripheral
 ****************************************************************/

/*
 * Bit position definitions of CR1
 */
#define SPI_CR1_CPHA 		0
#define SPI_CR1_CPOL 		1
#define SPI_CR1_MSTR 		2
#define SPI_CR1_BR 	 		3
#define SPI_CR1_SPE  		6
#define SPI_CR1_LSBFIRST 	7
#define SPI_CR1_SSI  		8
#define SPI_CR1_SSM  		9
#define SPI_CR1_RXONLY  	10
#define SPI_CR1_DFF  		11
#define SPI_CR1_CRCNEXT  	12
#define SPI_CR1_CRCEN  		13
#define SPI_CR1_BIDIOE  	14
#define SPI_CR1_BIDIMODE  	15

/*
 * Bit position definitions SPI_CR2
 */
#define SPI_CR2_RXDMAEN		 			0
#define SPI_CR2_TXDMAEN				 	1
#define SPI_CR2_SSOE				 	2
//#define SPI_CR2_FRF					4
#define SPI_CR2_ERRIE					5
#define SPI_CR2_RXNEIE				 	6
#define SPI_CR2_TXEIE					7

/*
 * Bit position definitions of SR
 */
#define SPI_SR_RXNE 		0
#define SPI_SR_TXE 			1
#define SPI_SR_CHSIDE 		2
#define SPI_SR_UDR 	 		3
#define SPI_SR_CRCERR  		4
#define SPI_SR_MODF 		5
#define SPI_SR_OVR  		6
#define SPI_SR_BSY  		7
//#define SPI_SR_RESERVED  	8

/****************************************************************
 * Bit position definitions of I2C peripheral
 ****************************************************************/

/*
 * Bit position definitions of CR1
 */
#define I2C_CR1_PE							0
#define I2C_CR1_SMBUS						1
#define I2C_CR1_SMBTYPE					3
#define I2C_CR1_ENARP						4
#define I2C_CR1_ENPEC						5
#define I2C_CR1_ENGC						6
#define I2C_CR1_NOSTRETCH				7
#define I2C_CR1_START						8
#define I2C_CR1_STOP						9
#define I2C_CR1_ACK							10
#define I2C_CR1_POS							11
#define I2C_CR1_PEC							12
#define I2C_CR1_ALERT						13
#define I2C_CR1_SWRST						15

/*
 * Bit position definitions of CR2
 */
#define I2C_CR2_FREQ						0
#define I2C_CR2_ITERREN					8
#define I2C_CR2_ITEVTEN					9
#define I2C_CR2_ITBUFEN					10
#define I2C_CR2_DMAEN						11
#define I2C_CR2_LAST						12

/*
 * Bit position definitions of SR1
 */
#define I2C_SR1_SB							0
#define I2C_SR1_ADDR						1
#define I2C_SR1_BTF							2
#define I2C_SR1_ADD10						3
#define I2C_SR1_STOPF						4
#define I2C_SR1_RXNE						6
#define I2C_SR1_TXE							7
#define I2C_SR1_BERR						8
#define I2C_SR1_ARLO						9
#define I2C_SR1_AF							10
#define I2C_SR1_OVR							11
#define I2C_SR1_PECERR					12
#define I2C_SR1_TIMEOUT					14
#define I2C_SR1_SMBALERT				15

/*
 * Bit position definitions of SR2
 */
#define I2C_SR2_MSL							0
#define I2C_SR2_BUSY						1
#define I2C_SR2_TRA							2
#define I2C_SR2_GENCALL					4
#define I2C_SR2_SMBDEFAULT			5
#define I2C_SR2_SMBHOST					6
#define I2C_SR2_DUALF						7
#define I2C_SR2_PEC							8

/*
 * Bit position definitions of CCR
 */
#define I2C_CCR_CCR							0
#define I2C_CCR_DUTY						14
#define I2C_CCR_FS							15

/*
 * Bit position definitions of TRISE
 */
#define I2C_TRISE_TRISE					0

/****************************************************************
 * Bit position definitions of USART peripheral
 ****************************************************************/

/*
 * Bit position definitions of SR
 */
#define USART_SR_PE							0
#define USART_SR_FE							1
#define USART_SR_NE							2
#define USART_SR_ORE						3
#define USART_SR_IDLE						4
#define USART_SR_RXNE						5
#define USART_SR_TC							6
#define USART_SR_TXE						7
#define USART_SR_LBD						8
#define USART_SR_CTS						9

/*
 * Bit position definitions of DR
 */
#define USART_DR_DR							0


/*
 * Bit position definitions of BRR
 */
#define USART_BRR_DIV_Fraction				0
#define USART_BRR_DIV_Mantissa				4

/*
 * Bit position definitions of CR1
 */
#define USART_CR1_SBK						0
#define USART_CR1_RWU						1
#define USART_CR1_RE						2
#define USART_CR1_TE						3
#define USART_CR1_IDLEIE					4
#define USART_CR1_RXNEIE					5
#define USART_CR1_TCIE						6
#define USART_CR1_TXEIE						7
#define USART_CR1_PEIE						8
#define USART_CR1_PS						9
#define USART_CR1_PCE						10
#define USART_CR1_WAKE						11
#define USART_CR1_M							12
#define USART_CR1_UE						13

/*
 * Bit position definitions of CR2
 */
#define USART_CR2_ADD						0
#define USART_CR2_LBDL						5
#define USART_CR2_LBDIE						6
#define USART_CR2_LBCL						8
#define USART_CR2_CPHA						9
#define USART_CR2_CPOL						10
#define USART_CR2_CLK_EN					11
#define USART_CR2_STOP						12
#define USART_CR2_LINEN						14

/*
 * Bit position definitions of CR3
 */
#define USART_CR3_EIE							0
#define USART_CR3_IREN							1
#define USART_CR3_IRLP							2
#define USART_CR3_HDSEL							3
#define USART_CR3_NACK							4
#define USART_CR3_SCEN							5
#define USART_CR3_DMAR							6
#define USART_CR3_DMAT							7
#define USART_CR3_RTSE							8
#define USART_CR3_CTSE							9
#define USART_CR3_CTSIE							10

/*
 * Bit position definitions of GTPR
 */
#define USART_GTPR_PSC							0
#define USART_GTPR_GT							8


#include "stm32f103xx_gpio_driver.h"
#include "stm32f103xx_spi_driver.h"
#include "stm32f103xx_i2c_driver.h"
#include "stm32f103xx_usart_driver.h"
#include "stm32f103xx_rcc_driver.h"

#endif /* INC_STM32F103XX_H_ */
