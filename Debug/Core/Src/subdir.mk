################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/jelly_adc.c \
../Core/Src/jelly_psram.c \
../Core/Src/jelly_sd.c \
../Core/Src/jelly_shift.c \
../Core/Src/jelly_system.c \
../Core/Src/jelly_testElectrode.c \
../Core/Src/jelly_usart.c \
../Core/Src/jelly_usb.c \
../Core/Src/main.c \
../Core/Src/stm32h7xx_hal_msp.c \
../Core/Src/stm32h7xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32h7xx.c 

OBJS += \
./Core/Src/jelly_adc.o \
./Core/Src/jelly_psram.o \
./Core/Src/jelly_sd.o \
./Core/Src/jelly_shift.o \
./Core/Src/jelly_system.o \
./Core/Src/jelly_testElectrode.o \
./Core/Src/jelly_usart.o \
./Core/Src/jelly_usb.o \
./Core/Src/main.o \
./Core/Src/stm32h7xx_hal_msp.o \
./Core/Src/stm32h7xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32h7xx.o 

C_DEPS += \
./Core/Src/jelly_adc.d \
./Core/Src/jelly_psram.d \
./Core/Src/jelly_sd.d \
./Core/Src/jelly_shift.d \
./Core/Src/jelly_system.d \
./Core/Src/jelly_testElectrode.d \
./Core/Src/jelly_usart.d \
./Core/Src/jelly_usb.d \
./Core/Src/main.d \
./Core/Src/stm32h7xx_hal_msp.d \
./Core/Src/stm32h7xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32h7xx.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7B0xx -c -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/jelly_adc.cyclo ./Core/Src/jelly_adc.d ./Core/Src/jelly_adc.o ./Core/Src/jelly_adc.su ./Core/Src/jelly_psram.cyclo ./Core/Src/jelly_psram.d ./Core/Src/jelly_psram.o ./Core/Src/jelly_psram.su ./Core/Src/jelly_sd.cyclo ./Core/Src/jelly_sd.d ./Core/Src/jelly_sd.o ./Core/Src/jelly_sd.su ./Core/Src/jelly_shift.cyclo ./Core/Src/jelly_shift.d ./Core/Src/jelly_shift.o ./Core/Src/jelly_shift.su ./Core/Src/jelly_system.cyclo ./Core/Src/jelly_system.d ./Core/Src/jelly_system.o ./Core/Src/jelly_system.su ./Core/Src/jelly_testElectrode.cyclo ./Core/Src/jelly_testElectrode.d ./Core/Src/jelly_testElectrode.o ./Core/Src/jelly_testElectrode.su ./Core/Src/jelly_usart.cyclo ./Core/Src/jelly_usart.d ./Core/Src/jelly_usart.o ./Core/Src/jelly_usart.su ./Core/Src/jelly_usb.cyclo ./Core/Src/jelly_usb.d ./Core/Src/jelly_usb.o ./Core/Src/jelly_usb.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/stm32h7xx_hal_msp.cyclo ./Core/Src/stm32h7xx_hal_msp.d ./Core/Src/stm32h7xx_hal_msp.o ./Core/Src/stm32h7xx_hal_msp.su ./Core/Src/stm32h7xx_it.cyclo ./Core/Src/stm32h7xx_it.d ./Core/Src/stm32h7xx_it.o ./Core/Src/stm32h7xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32h7xx.cyclo ./Core/Src/system_stm32h7xx.d ./Core/Src/system_stm32h7xx.o ./Core/Src/system_stm32h7xx.su

.PHONY: clean-Core-2f-Src

