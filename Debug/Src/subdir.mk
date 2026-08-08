################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/alert.c \
../Src/circular_buffer.c \
../Src/dma.c \
../Src/gpioinit.c \
../Src/i2cinit.c \
../Src/main.c \
../Src/ssd1306.c \
../Src/syscalls.c \
../Src/sysmem.c \
../Src/systeminit.c \
../Src/timerinit.c \
../Src/uartinit.c 

OBJS += \
./Src/alert.o \
./Src/circular_buffer.o \
./Src/dma.o \
./Src/gpioinit.o \
./Src/i2cinit.o \
./Src/main.o \
./Src/ssd1306.o \
./Src/syscalls.o \
./Src/sysmem.o \
./Src/systeminit.o \
./Src/timerinit.o \
./Src/uartinit.o 

C_DEPS += \
./Src/alert.d \
./Src/circular_buffer.d \
./Src/dma.d \
./Src/gpioinit.d \
./Src/i2cinit.d \
./Src/main.d \
./Src/ssd1306.d \
./Src/syscalls.d \
./Src/sysmem.d \
./Src/systeminit.d \
./Src/timerinit.d \
./Src/uartinit.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F1 -DSTM32F103C8Tx -c -I../Inc -I/home/armomollo/BAREMETAL/CMSIS/cmsis-core/CMSIS/Core/Include -I/home/armomollo/BAREMETAL/CMSIS/cmsis-device-f1/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/alert.cyclo ./Src/alert.d ./Src/alert.o ./Src/alert.su ./Src/circular_buffer.cyclo ./Src/circular_buffer.d ./Src/circular_buffer.o ./Src/circular_buffer.su ./Src/dma.cyclo ./Src/dma.d ./Src/dma.o ./Src/dma.su ./Src/gpioinit.cyclo ./Src/gpioinit.d ./Src/gpioinit.o ./Src/gpioinit.su ./Src/i2cinit.cyclo ./Src/i2cinit.d ./Src/i2cinit.o ./Src/i2cinit.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/ssd1306.cyclo ./Src/ssd1306.d ./Src/ssd1306.o ./Src/ssd1306.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su ./Src/systeminit.cyclo ./Src/systeminit.d ./Src/systeminit.o ./Src/systeminit.su ./Src/timerinit.cyclo ./Src/timerinit.d ./Src/timerinit.o ./Src/timerinit.su ./Src/uartinit.cyclo ./Src/uartinit.d ./Src/uartinit.o ./Src/uartinit.su

.PHONY: clean-Src

