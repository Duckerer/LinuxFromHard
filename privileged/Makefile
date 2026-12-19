CC ?= gcc
CFLAGS := -std=c11 -O2 -ffreestanding -fno-builtin -fno-pic -fno-pie \
          -fno-stack-protector -fno-asynchronous-unwind-tables -Wall -Wextra
LDFLAGS := -nostdlib -static -no-pie -Wl,-z,noexecstack

.PHONY: all clean

all: lfh-priv

lfh-priv: src/lfh-priv.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

clean:
	rm -f lfh-priv
