################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/src/epd_user_cfg.c \
../drivers/src/ssd1681.c \
../drivers/src/ssd1681_1.c \
../drivers/src/stm32f103xx_gpio_driver.c \
../drivers/src/stm32f103xx_i2c_driver.c \
../drivers/src/stm32f103xx_rcc_driver.c \
../drivers/src/stm32f103xx_spi_driver.c \
../drivers/src/stm32f103xx_usart_driver.c 

OBJS += \
./drivers/src/epd_user_cfg.o \
./drivers/src/ssd1681.o \
./drivers/src/ssd1681_1.o \
./drivers/src/stm32f103xx_gpio_driver.o \
./drivers/src/stm32f103xx_i2c_driver.o \
./drivers/src/stm32f103xx_rcc_driver.o \
./drivers/src/stm32f103xx_spi_driver.o \
./drivers/src/stm32f103xx_usart_driver.o 

C_DEPS += \
./drivers/src/epd_user_cfg.d \
./drivers/src/ssd1681.d \
./drivers/src/ssd1681_1.d \
./drivers/src/stm32f103xx_gpio_driver.d \
./drivers/src/stm32f103xx_i2c_driver.d \
./drivers/src/stm32f103xx_rcc_driver.d \
./drivers/src/stm32f103xx_spi_driver.d \
./drivers/src/stm32f103xx_usart_driver.d 


# Each subdirectory must supply rules for building sources it contributes
drivers/src/%.o drivers/src/%.su drivers/src/%.cyclo: ../drivers/src/%.c drivers/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F1 -DSTM32F103C8Tx -c -I../Inc -I"C:/Users/alessandro.davi/Desktop/std-stm/stm32f1xx_drivers/drivers/inc" -I"C:/Users/alessandro.davi/Desktop/std-stm/stm32f1xx_drivers/bsp" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-drivers-2f-src

clean-drivers-2f-src:
	-$(RM) ./drivers/src/epd_user_cfg.cyclo ./drivers/src/epd_user_cfg.d ./drivers/src/epd_user_cfg.o ./drivers/src/epd_user_cfg.su ./drivers/src/ssd1681.cyclo ./drivers/src/ssd1681.d ./drivers/src/ssd1681.o ./drivers/src/ssd1681.su ./drivers/src/ssd1681_1.cyclo ./drivers/src/ssd1681_1.d ./drivers/src/ssd1681_1.o ./drivers/src/ssd1681_1.su ./drivers/src/stm32f103xx_gpio_driver.cyclo ./drivers/src/stm32f103xx_gpio_driver.d ./drivers/src/stm32f103xx_gpio_driver.o ./drivers/src/stm32f103xx_gpio_driver.su ./drivers/src/stm32f103xx_i2c_driver.cyclo ./drivers/src/stm32f103xx_i2c_driver.d ./drivers/src/stm32f103xx_i2c_driver.o ./drivers/src/stm32f103xx_i2c_driver.su ./drivers/src/stm32f103xx_rcc_driver.cyclo ./drivers/src/stm32f103xx_rcc_driver.d ./drivers/src/stm32f103xx_rcc_driver.o ./drivers/src/stm32f103xx_rcc_driver.su ./drivers/src/stm32f103xx_spi_driver.cyclo ./drivers/src/stm32f103xx_spi_driver.d ./drivers/src/stm32f103xx_spi_driver.o ./drivers/src/stm32f103xx_spi_driver.su ./drivers/src/stm32f103xx_usart_driver.cyclo ./drivers/src/stm32f103xx_usart_driver.d ./drivers/src/stm32f103xx_usart_driver.o ./drivers/src/stm32f103xx_usart_driver.su

.PHONY: clean-drivers-2f-src

