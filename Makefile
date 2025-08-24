# Makefile for AVR bare-metal Victron project
MCU = atmega2560
F_CPU = 16000000UL
CC = avr-gcc
OBJCOPY = avr-objcopy
OBJDUMP = avr-objdump
SIZE = avr-size
PROGRAMMER = arduino
PORT = /dev/ttyUSB0

CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=c99
CFLAGS += -ffunction-sections -fdata-sections -mcall-prologues
CFLAGS += -funsigned-char -funsigned-bitfields -fpack-struct -fshort-enums

LDFLAGS = -mmcu=$(MCU) -Wl,--gc-sections

TARGET = victron_monitor
SOURCES = main.c uart.c w5100.c ds18b20.c mq8.c rtc.c sd.c victron_parser.c http_client.c

OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET).hex size

$(TARGET).elf: $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

size: $(TARGET).elf
	@echo "Size:"
	@$(SIZE) --format=avr --mcu=$(MCU) $(TARGET).elf

upload: $(TARGET).hex
	avrdude -p$(MCU) -c$(PROGRAMMER) -P$(PORT) -U flash:w:$(TARGET).hex

clean:
	rm -f *.o *.elf *.hex

.PHONY: all size upload clean