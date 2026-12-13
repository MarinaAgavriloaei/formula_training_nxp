################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/adc_sensor.c \
../src/general_init.c \
../src/main.c \
../src/pwm_led.c \
../src/uart_comm.c 

OBJS += \
./src/adc_sensor.o \
./src/general_init.o \
./src/main.o \
./src/pwm_led.o \
./src/uart_comm.o 

C_DEPS += \
./src/adc_sensor.d \
./src/general_init.d \
./src/main.d \
./src/pwm_led.d \
./src/uart_comm.d 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/adc_sensor.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


