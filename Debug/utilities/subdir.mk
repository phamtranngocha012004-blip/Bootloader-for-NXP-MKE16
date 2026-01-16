################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../utilities/fsl_assert.c \
../utilities/fsl_debug_console.c \
../utilities/fsl_str.c 

C_DEPS += \
./utilities/fsl_assert.d \
./utilities/fsl_debug_console.d \
./utilities/fsl_str.d 

OBJS += \
./utilities/fsl_assert.o \
./utilities/fsl_debug_console.o \
./utilities/fsl_str.o 


# Each subdirectory must supply rules for building sources it contributes
utilities/%.o: ../utilities/%.c utilities/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DCPU_MKE16Z64VLF4 -DCPU_MKE16Z64VLF4_cm0plus -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -D__REDLIB__ -I"C:\Users\ADMIN\Documents\MCUXpressoIDE_11.9.0_2144\workspace\Pham_Tran_Ngoc_Ha_Mock\board" -I"C:\Users\ADMIN\Documents\MCUXpressoIDE_11.9.0_2144\workspace\Pham_Tran_Ngoc_Ha_Mock\source" -I"C:\Users\ADMIN\Documents\MCUXpressoIDE_11.9.0_2144\workspace\Pham_Tran_Ngoc_Ha_Mock\drivers" -I"C:\Users\ADMIN\Documents\MCUXpressoIDE_11.9.0_2144\workspace\Pham_Tran_Ngoc_Ha_Mock\component\lists" -I"C:\Users\ADMIN\Documents\MCUXpressoIDE_11.9.0_2144\workspace\Pham_Tran_Ngoc_Ha_Mock\component\uart" -I"C:\Users\ADMIN\Documents\MCUXpressoIDE_11.9.0_2144\workspace\Pham_Tran_Ngoc_Ha_Mock\component\serial_manager" -I"C:\Users\ADMIN\Documents\MCUXpressoIDE_11.9.0_2144\workspace\Pham_Tran_Ngoc_Ha_Mock\utilities" -I"C:\Users\ADMIN\Documents\MCUXpressoIDE_11.9.0_2144\workspace\Pham_Tran_Ngoc_Ha_Mock\device" -I"C:\Users\ADMIN\Documents\MCUXpressoIDE_11.9.0_2144\workspace\Pham_Tran_Ngoc_Ha_Mock\CMSIS" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0plus -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-utilities

clean-utilities:
	-$(RM) ./utilities/fsl_assert.d ./utilities/fsl_assert.o ./utilities/fsl_debug_console.d ./utilities/fsl_debug_console.o ./utilities/fsl_str.d ./utilities/fsl_str.o

.PHONY: clean-utilities

