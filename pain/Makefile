CC ?= gcc
CFLAGS := -std=c11 -O2 -ffreestanding -fno-builtin -fno-pic -fno-pie \
          -fno-stack-protector -fno-asynchronous-unwind-tables -Wall -Wextra
LDFLAGS := -nostdlib -static -no-pie -Wl,-z,noexecstack

.PHONY: all clean test

all: pain

pain: src/zero.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

test: pain
	@echo "pain: linked OK ($$(stat -c %s pain) bytes)"

clean:
	rm -f pain
