################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../System/LED.c \
../System/SinLUT.c \
../System/adc.c \
../System/crc.c \
../System/dac.c \
../System/dma.c \
../System/fdcan.c \
../System/fmc.c \
../System/gpio.c \
../System/i2c.c \
../System/joystick.c \
../System/quadspi.c \
../System/spi.c \
../System/tim.c \
../System/usart.c 

C_DEPS += \
./System/LED.d \
./System/SinLUT.d \
./System/adc.d \
./System/crc.d \
./System/dac.d \
./System/dma.d \
./System/fdcan.d \
./System/fmc.d \
./System/gpio.d \
./System/i2c.d \
./System/joystick.d \
./System/quadspi.d \
./System/spi.d \
./System/tim.d \
./System/usart.d 

OBJS += \
./System/LED.o \
./System/SinLUT.o \
./System/adc.o \
./System/crc.o \
./System/dac.o \
./System/dma.o \
./System/fdcan.o \
./System/fmc.o \
./System/gpio.o \
./System/i2c.o \
./System/joystick.o \
./System/quadspi.o \
./System/spi.o \
./System/tim.o \
./System/usart.o 


# Each subdirectory must supply rules for building sources it contributes
System/%.o System/%.su System/%.cyclo: ../System/%.c System/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_FULL_LL_DRIVER -DUSE_HAL_DRIVER -DSTM32G474xx -c -I../Core/Inc -I../USB_Device/App -I../USB_Device/Target -I../Drivers/STM32G4xx_HAL_Driver/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32G4xx/Include -I../Drivers/CMSIS/Include -I../Drivers/external/Inc -I"C:/Users/zanpe/Desktop/misko/miskostein/System/Include" -Og -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-System

clean-System:
	-$(RM) ./System/LED.cyclo ./System/LED.d ./System/LED.o ./System/LED.su ./System/SinLUT.cyclo ./System/SinLUT.d ./System/SinLUT.o ./System/SinLUT.su ./System/adc.cyclo ./System/adc.d ./System/adc.o ./System/adc.su ./System/crc.cyclo ./System/crc.d ./System/crc.o ./System/crc.su ./System/dac.cyclo ./System/dac.d ./System/dac.o ./System/dac.su ./System/dma.cyclo ./System/dma.d ./System/dma.o ./System/dma.su ./System/fdcan.cyclo ./System/fdcan.d ./System/fdcan.o ./System/fdcan.su ./System/fmc.cyclo ./System/fmc.d ./System/fmc.o ./System/fmc.su ./System/gpio.cyclo ./System/gpio.d ./System/gpio.o ./System/gpio.su ./System/i2c.cyclo ./System/i2c.d ./System/i2c.o ./System/i2c.su ./System/joystick.cyclo ./System/joystick.d ./System/joystick.o ./System/joystick.su ./System/quadspi.cyclo ./System/quadspi.d ./System/quadspi.o ./System/quadspi.su ./System/spi.cyclo ./System/spi.d ./System/spi.o ./System/spi.su ./System/tim.cyclo ./System/tim.d ./System/tim.o ./System/tim.su ./System/usart.cyclo ./System/usart.d ./System/usart.o ./System/usart.su

.PHONY: clean-System

