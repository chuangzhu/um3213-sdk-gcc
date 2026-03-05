CROSS_COMPILE = arm-none-eabi-
CC = $(CROSS_COMPILE)gcc
ASFLAGS = -mcpu=cortex-m0plus -mthumb
CPPFLAGS = -isystem CMSIS/Include -isystem UM321x/system -isystem UM321x/driver -isystem COMMON
CFLAGS = $(ASFLAGS) $(CPPFLAGS)
LDFLAGS = $(ASFLAGS) --specs=nosys.specs --specs=nano.specs -T um321x.ld

OBJS = UM321x/system/startup_gcc.o
OBJS += UM321x/system/system_um321x.o UM321x/driver/systick.o UM321x/driver/uart0.o
OBJS += COMMON/common.o APP/app.o APP/main.o


main.elf: $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@

%.o: %.s
	$(CC) $(ASFLAGS) -c $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: flash clean
flash: main.elf
	elf=`readlink -f $<` && cd ../../../IDE/ && pyocd flash --target um321x $$elf

clean:
	rm main.elf $(OBJS)
