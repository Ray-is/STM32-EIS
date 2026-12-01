################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/Src/extmem.c \
../Drivers/Src/main.c \
../Drivers/Src/stm32n6xx_hal_msp.c \
../Drivers/Src/stm32n6xx_it.c \
../Drivers/Src/system_stm32n6xx_fsbl.c 

OBJS += \
./Drivers/Src/extmem.o \
./Drivers/Src/main.o \
./Drivers/Src/stm32n6xx_hal_msp.o \
./Drivers/Src/stm32n6xx_it.o \
./Drivers/Src/system_stm32n6xx_fsbl.o 

C_DEPS += \
./Drivers/Src/extmem.d \
./Drivers/Src/main.d \
./Drivers/Src/stm32n6xx_hal_msp.d \
./Drivers/Src/stm32n6xx_it.d \
./Drivers/Src/system_stm32n6xx_fsbl.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/Src/%.o Drivers/Src/%.su Drivers/Src/%.cyclo: ../Drivers/Src/%.c Drivers/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m55 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32N657xx -c -I../Core/Inc -I../../Drivers/STM32N6xx_HAL_Driver/Inc -I../../Drivers/CMSIS/Device/ST/STM32N6xx/Include -I../../Drivers/STM32N6xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -mcmse -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-Src

clean-Drivers-2f-Src:
	-$(RM) ./Drivers/Src/extmem.cyclo ./Drivers/Src/extmem.d ./Drivers/Src/extmem.o ./Drivers/Src/extmem.su ./Drivers/Src/main.cyclo ./Drivers/Src/main.d ./Drivers/Src/main.o ./Drivers/Src/main.su ./Drivers/Src/stm32n6xx_hal_msp.cyclo ./Drivers/Src/stm32n6xx_hal_msp.d ./Drivers/Src/stm32n6xx_hal_msp.o ./Drivers/Src/stm32n6xx_hal_msp.su ./Drivers/Src/stm32n6xx_it.cyclo ./Drivers/Src/stm32n6xx_it.d ./Drivers/Src/stm32n6xx_it.o ./Drivers/Src/stm32n6xx_it.su ./Drivers/Src/system_stm32n6xx_fsbl.cyclo ./Drivers/Src/system_stm32n6xx_fsbl.d ./Drivers/Src/system_stm32n6xx_fsbl.o ./Drivers/Src/system_stm32n6xx_fsbl.su

.PHONY: clean-Drivers-2f-Src

