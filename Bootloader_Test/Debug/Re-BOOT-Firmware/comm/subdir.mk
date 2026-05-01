################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Re-BOOT-Firmware/comm/comm_global.c \
../Re-BOOT-Firmware/comm/transport.c 

OBJS += \
./Re-BOOT-Firmware/comm/comm_global.o \
./Re-BOOT-Firmware/comm/transport.o 

C_DEPS += \
./Re-BOOT-Firmware/comm/comm_global.d \
./Re-BOOT-Firmware/comm/transport.d 


# Each subdirectory must supply rules for building sources it contributes
Re-BOOT-Firmware/comm/%.o Re-BOOT-Firmware/comm/%.su Re-BOOT-Firmware/comm/%.cyclo: ../Re-BOOT-Firmware/comm/%.c Re-BOOT-Firmware/comm/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"/home/subhajitroy005/Documents/Projects/Firmware/Bootloader/Re-BOOT-Firmware-Demo/Bootloader_Test/Re-BOOT-Firmware/include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Re-2d-BOOT-2d-Firmware-2f-comm

clean-Re-2d-BOOT-2d-Firmware-2f-comm:
	-$(RM) ./Re-BOOT-Firmware/comm/comm_global.cyclo ./Re-BOOT-Firmware/comm/comm_global.d ./Re-BOOT-Firmware/comm/comm_global.o ./Re-BOOT-Firmware/comm/comm_global.su ./Re-BOOT-Firmware/comm/transport.cyclo ./Re-BOOT-Firmware/comm/transport.d ./Re-BOOT-Firmware/comm/transport.o ./Re-BOOT-Firmware/comm/transport.su

.PHONY: clean-Re-2d-BOOT-2d-Firmware-2f-comm

