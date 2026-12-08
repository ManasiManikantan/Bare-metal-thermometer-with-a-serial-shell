TOOLCHAIN = $(HOME)/tools/avr8-gnu-toolchain-darwin_universal/bin
CC      = $(TOOLCHAIN)/avr-gcc
OBJCOPY = $(TOOLCHAIN)/avr-objcopy

MACH   = atmega328p
F_CPU  = 16000000UL
CFLAGS = -mmcu=$(MACH) -DF_CPU=$(F_CPU) -Os 

all: main.hex ringBuffer.elf

main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o main.o

main.elf: main.o
	$(CC) $(CFLAGS) main.o -o main.elf

main.hex: main.elf
	$(OBJCOPY) -O ihex -R .eeprom main.elf main.hex

ringBuffer.o: ringBuffer.c
	$(CC) $(CFLAGS) -c ringBuffer.c -o ringBuffer.o

ringBuffer.elf: ringBuffer.o
	$(CC) $(CFLAGS) ringBuffer.o -o ringBuffer.elf

clean:
	rm -f *.o *.elf *.hex