ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
CC   ?= gcc
AR   ?= ar

CFLAGS := -std=c11 -O2 -ffreestanding -fno-builtin \
          -fno-stack-protector -fno-asynchronous-unwind-tables \
          -fno-pic -fno-pie -I"$(ROOT)/include" -Wall -Wextra

OBJS := src/start.o src/mem.o src/sys.o

.PHONY: all clean test

all: liblfhc.a

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.S
	$(CC) $(CFLAGS) -c $< -o $@

liblfhc.a: $(OBJS)
	$(AR) rcs $@ $(OBJS)

test: liblfhc.a
	$(CC) -std=c11 -O2 -nostdlib -static -ffreestanding -fno-builtin \
		-fno-stack-protector -fno-asynchronous-unwind-tables \
		-fno-pic -no-pie -Wl,--gc-sections -Wl,-z,noexecstack \
		-Wl,-e,_start -I"$(ROOT)/include" test.c liblfhc.a -o test-bin
	./test-bin

clean:
	rm -f $(OBJS) liblfhc.a test-bin
