################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Re-BOOT-Firmware/init/bootloader.c 

OBJS += \
./Re-BOOT-Firmware/init/bootloader.o 

C_DEPS += \
./Re-BOOT-Firmware/init/bootloader.d 


# Each subdirectory must supply rules for building sources it contributes
Re-BOOT-Firmware/init/%.o Re-BOOT-Firmware/init/%.su Re-BOOT-Firmware/init/%.cyclo: ../Re-BOOT-Firmware/init/%.c Re-BOOT-Firmware/init/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"/home/subhajitroy005/Documents/Projects/Firmware/Bootloader/Re-BOOT-Firmware-Demo/Bootloader_Test/Re-BOOT-Firmware/include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Re-2d-BOOT-2d-Firmware-2f-init

clean-Re-2d-BOOT-2d-Firmware-2f-init:
	-$(RM) ./Re-BOOT-Firmware/init/bootloader.cyclo ./Re-BOOT-Firmware/init/bootloader.d ./Re-BOOT-Firmware/init/bootloader.o ./Re-BOOT-Firmware/init/bootloader.su

.PHONY: clean-Re-2d-BOOT-2d-Firmware-2f-init

