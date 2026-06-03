################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_UPPER_SRCS += \
../Lib/startup_stm32l100xc.S 

C_SRCS += \
../Lib/lcd.c \
../Lib/system_stm32l1xx.c 

C_DEPS += \
./Lib/lcd.d \
./Lib/system_stm32l1xx.d 

OBJS += \
./Lib/lcd.o \
./Lib/startup_stm32l100xc.o \
./Lib/system_stm32l1xx.o 

S_UPPER_DEPS += \
./Lib/startup_stm32l100xc.d 


# Each subdirectory must supply rules for building sources it contributes
Lib/%.o Lib/%.su Lib/%.cyclo: ../Lib/%.c Lib/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DSTM32L100xC -c -I./Lib -I../Lib -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"
Lib/%.o: ../Lib/%.S Lib/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m3 -g3 -DDEBUG -DPROJECT_CPP -c -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@" "$<"

clean: clean-Lib

clean-Lib:
	-$(RM) ./Lib/lcd.cyclo ./Lib/lcd.d ./Lib/lcd.o ./Lib/lcd.su ./Lib/startup_stm32l100xc.d ./Lib/startup_stm32l100xc.o ./Lib/system_stm32l1xx.cyclo ./Lib/system_stm32l1xx.d ./Lib/system_stm32l1xx.o ./Lib/system_stm32l1xx.su

.PHONY: clean-Lib

