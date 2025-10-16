################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/GCC/ARM_CM4F/port.c 

OBJS += \
./FreeRTOS/portable/GCC/ARM_CM4F/port.o 

C_DEPS += \
./FreeRTOS/portable/GCC/ARM_CM4F/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/GCC/ARM_CM4F/%.o FreeRTOS/portable/GCC/ARM_CM4F/%.su FreeRTOS/portable/GCC/ARM_CM4F/%.cyclo: ../FreeRTOS/portable/GCC/ARM_CM4F/%.c FreeRTOS/portable/GCC/ARM_CM4F/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F302R8Tx -DSTM32F3 -DNUCLEO_F302R8 -c -I../Inc -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/FreeRTOS" -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/FreeRTOS/include" -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/FreeRTOS/portable" -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/FreeRTOS/portable/GCC" -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/FreeRTOS/portable/MemMang" -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/CMSIS" -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/CMSIS/RTOS" -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/Drivers" -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/Drivers/ST" -I"C:/Users/Bruno/STM32CubeIDE/Workspace_drivers_f070/FreeRTOS_Stm32f302/Drivers/ST/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM4F

clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM4F:
	-$(RM) ./FreeRTOS/portable/GCC/ARM_CM4F/port.cyclo ./FreeRTOS/portable/GCC/ARM_CM4F/port.d ./FreeRTOS/portable/GCC/ARM_CM4F/port.o ./FreeRTOS/portable/GCC/ARM_CM4F/port.su

.PHONY: clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM4F

