CROSS_COMPILE = arm-none-eabi-
CC = $(CROSS_COMPILE)gcc
ASFLAGS = -mcpu=cortex-m0plus -mthumb
CPPFLAGS = -isystem "$(dir $(lastword $(MAKEFILE_LIST)))" -isystem CMSIS/Include -isystem UM321x/system -isystem UM321x/driver -isystem COMMON
CFLAGS = $(ASFLAGS) $(CPPFLAGS)
LDFLAGS = $(ASFLAGS) --specs=nosys.specs --specs=nano.specs -T "$(dir $(lastword $(MAKEFILE_LIST)))um321x.ld"

OBJS += $(dir $(lastword $(MAKEFILE_LIST)))startup_gcc.o


main.elf: $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@

%.o: %.s
	$(CC) $(ASFLAGS) -c $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: flash clean
flash: main.elf
	pyocd flash --script=$(dir $(lastword $(MAKEFILE_LIST)))pyocd_user.py --target=um321x $<

clean:
	rm main.elf $(OBJS)
