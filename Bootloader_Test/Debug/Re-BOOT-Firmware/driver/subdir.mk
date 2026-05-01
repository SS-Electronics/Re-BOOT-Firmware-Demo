################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Re-BOOT-Firmware/driver/drv_can.c \
../Re-BOOT-Firmware/driver/drv_delay.c \
../Re-BOOT-Firmware/driver/drv_flash.c \
../Re-BOOT-Firmware/driver/drv_jump.c \
../Re-BOOT-Firmware/driver/drv_uart.c 

OBJS += \
./Re-BOOT-Firmware/driver/drv_can.o \
./Re-BOOT-Firmware/driver/drv_delay.o \
./Re-BOOT-Firmware/driver/drv_flash.o \
./Re-BOOT-Firmware/driver/drv_jump.o \
./Re-BOOT-Firmware/driver/drv_uart.o 

C_DEPS += \
./Re-BOOT-Firmware/driver/drv_can.d \
./Re-BOOT-Firmware/driver/drv_delay.d \
./Re-BOOT-Firmware/driver/drv_flash.d \
./Re-BOOT-Firmware/driver/drv_jump.d \
./Re-BOOT-Firmware/driver/drv_uart.d 


# Each subdirectory must supply rules for building sources it contributes
Re-BOOT-Firmware/driver/%.o Re-BOOT-Firmware/driver/%.su Re-BOOT-Firmware/driver/%.cyclo: ../Re-BOOT-Firmware/driver/%.c Re-BOOT-Firmware/driver/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"/home/subhajitroy005/Documents/Projects/Firmware/Bootloader/Re-BOOT-Firmware-Demo/Bootloader_Test/Re-BOOT-Firmware/include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Re-2d-BOOT-2d-Firmware-2f-driver

clean-Re-2d-BOOT-2d-Firmware-2f-driver:
	-$(RM) ./Re-BOOT-Firmware/driver/drv_can.cyclo ./Re-BOOT-Firmware/driver/drv_can.d ./Re-BOOT-Firmware/driver/drv_can.o ./Re-BOOT-Firmware/driver/drv_can.su ./Re-BOOT-Firmware/driver/drv_delay.cyclo ./Re-BOOT-Firmware/driver/drv_delay.d ./Re-BOOT-Firmware/driver/drv_delay.o ./Re-BOOT-Firmware/driver/drv_delay.su ./Re-BOOT-Firmware/driver/drv_flash.cyclo ./Re-BOOT-Firmware/driver/drv_flash.d ./Re-BOOT-Firmware/driver/drv_flash.o ./Re-BOOT-Firmware/driver/drv_flash.su ./Re-BOOT-Firmware/driver/drv_jump.cyclo ./Re-BOOT-Firmware/driver/drv_jump.d ./Re-BOOT-Firmware/driver/drv_jump.o ./Re-BOOT-Firmware/driver/drv_jump.su ./Re-BOOT-Firmware/driver/drv_uart.cyclo ./Re-BOOT-Firmware/driver/drv_uart.d ./Re-BOOT-Firmware/driver/drv_uart.o ./Re-BOOT-Firmware/driver/drv_uart.su

.PHONY: clean-Re-2d-BOOT-2d-Firmware-2f-driver

