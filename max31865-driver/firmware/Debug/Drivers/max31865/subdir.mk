################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/max31865/debug.c \
../Drivers/max31865/max31865.c 

OBJS += \
./Drivers/max31865/debug.o \
./Drivers/max31865/max31865.o 

C_DEPS += \
./Drivers/max31865/debug.d \
./Drivers/max31865/max31865.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/max31865/%.o Drivers/max31865/%.su Drivers/max31865/%.cyclo: ../Drivers/max31865/%.c Drivers/max31865/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F401xC -c -I../Core/Inc -I"C:/Users/mugam/Desktop/projects/STM32-embedded-fundamentals/max31865-driver/firmware/Drivers/max31865" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-max31865

clean-Drivers-2f-max31865:
	-$(RM) ./Drivers/max31865/debug.cyclo ./Drivers/max31865/debug.d ./Drivers/max31865/debug.o ./Drivers/max31865/debug.su ./Drivers/max31865/max31865.cyclo ./Drivers/max31865/max31865.d ./Drivers/max31865/max31865.o ./Drivers/max31865/max31865.su

.PHONY: clean-Drivers-2f-max31865

