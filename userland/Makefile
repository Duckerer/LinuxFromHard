CC ?= gcc
CFLAGS := -std=c11 -O2 -ffreestanding -fno-builtin -fno-pic -fno-pie \
          -fno-stack-protector -fno-asynchronous-unwind-tables -Wall -Wextra
LDFLAGS := -nostdlib -static -no-pie -Wl,-z,noexecstack

.PHONY: all clean test

all: lfh-core

lfh-core: src/lfh-core.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

test: lfh-core
	./lfh-core echo hello lfh | grep -q hello
	./lfh-core seq 1 3 | ./lfh-core wc -l | grep -q 3
	./lfh-core uname -s | grep -q Linux
	@echo "userland: OK"

clean:
	rm -f lfh-core
