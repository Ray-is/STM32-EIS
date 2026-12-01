################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/Src/sal/stm32_sal_xspi.c 

OBJS += \
./Drivers/Src/sal/stm32_sal_xspi.o 

C_DEPS += \
./Drivers/Src/sal/stm32_sal_xspi.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/Src/sal/%.o Drivers/Src/sal/%.su Drivers/Src/sal/%.cyclo: ../Drivers/Src/sal/%.c Drivers/Src/sal/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m55 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32N657xx -c -I../Core/Inc -I../../Drivers/STM32N6xx_HAL_Driver/Inc -I../../Drivers/CMSIS/Device/ST/STM32N6xx/Include -I../../Drivers/STM32N6xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -mcmse -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-Src-2f-sal

clean-Drivers-2f-Src-2f-sal:
	-$(RM) ./Drivers/Src/sal/stm32_sal_xspi.cyclo ./Drivers/Src/sal/stm32_sal_xspi.d ./Drivers/Src/sal/stm32_sal_xspi.o ./Drivers/Src/sal/stm32_sal_xspi.su

.PHONY: clean-Drivers-2f-Src-2f-sal

