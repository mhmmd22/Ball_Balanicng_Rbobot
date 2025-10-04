################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Control/Ball_balancing.c 

OBJS += \
./Control/Ball_balancing.o 

C_DEPS += \
./Control/Ball_balancing.d 


# Each subdirectory must supply rules for building sources it contributes
Control/%.o Control/%.su Control/%.cyclo: ../Control/%.c Control/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Control -O0 -ffunction-sections -fdata-sections -Wall -u _printf_float -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Control

clean-Control:
	-$(RM) ./Control/Ball_balancing.cyclo ./Control/Ball_balancing.d ./Control/Ball_balancing.o ./Control/Ball_balancing.su

.PHONY: clean-Control

