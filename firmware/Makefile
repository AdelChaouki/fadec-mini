CC      = arm-none-eabi-gcc
CHIP    = STM32F446RETx
SRC     = main.c uart.c vendor/system_stm32f4xx.c vendor/startup_stm32f446xx.s vendor/init.c

CPU     = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS  = $(CPU) -DSTM32F446xx -isystem vendor -Wall -Wextra -Og -g3 -ffunction-sections -fdata-sections
LDFLAGS = -T stm32f446re.ld -nostartfiles -Wl,--gc-sections

.PHONY: all flash

all: firmware.elf

firmware.elf: $(SRC) uart.h stm32f446re.ld Makefile
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o firmware.elf

flash: firmware.elf
	probe-rs download --chip $(CHIP) firmware.elf
	probe-rs reset --chip $(CHIP)
