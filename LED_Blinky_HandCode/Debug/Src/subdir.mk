################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/Comm_Config.c \
../Src/Comm_Helper.c \
../Src/GPIO_Config.c \
../Src/GPIO_Helper.c \
../Src/RCC_Config.c \
../Src/SysTick_Config.c \
../Src/main.c \
../Src/syscalls.c \
../Src/sysmem.c 

OBJS += \
./Src/Comm_Config.o \
./Src/Comm_Helper.o \
./Src/GPIO_Config.o \
./Src/GPIO_Helper.o \
./Src/RCC_Config.o \
./Src/SysTick_Config.o \
./Src/main.o \
./Src/syscalls.o \
./Src/sysmem.o 

C_DEPS += \
./Src/Comm_Config.d \
./Src/Comm_Helper.d \
./Src/GPIO_Config.d \
./Src/GPIO_Helper.d \
./Src/RCC_Config.d \
./Src/SysTick_Config.d \
./Src/main.d \
./Src/syscalls.d \
./Src/sysmem.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RETx -DNUCLEO_F446RE -c -I../Inc -I"C:/Users/HP/Desktop/GIT_STM32/STM32_HomeProjects_Chanukya/LED_Blinky_HandCode/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/Comm_Config.cyclo ./Src/Comm_Config.d ./Src/Comm_Config.o ./Src/Comm_Config.su ./Src/Comm_Helper.cyclo ./Src/Comm_Helper.d ./Src/Comm_Helper.o ./Src/Comm_Helper.su ./Src/GPIO_Config.cyclo ./Src/GPIO_Config.d ./Src/GPIO_Config.o ./Src/GPIO_Config.su ./Src/GPIO_Helper.cyclo ./Src/GPIO_Helper.d ./Src/GPIO_Helper.o ./Src/GPIO_Helper.su ./Src/RCC_Config.cyclo ./Src/RCC_Config.d ./Src/RCC_Config.o ./Src/RCC_Config.su ./Src/SysTick_Config.cyclo ./Src/SysTick_Config.d ./Src/SysTick_Config.o ./Src/SysTick_Config.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su

.PHONY: clean-Src

