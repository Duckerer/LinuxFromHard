
AS   := as
CC   := gcc
LD   := ld

AFLAGS  := --32
CFLAGS  := -m16 -std=c11 -O2 -ffreestanding -fno-builtin \
           -fno-pic -fno-pie -fno-stack-protector -mno-sse -mno-sse2 \
           -mno-mmx -mno-80387 -msoft-float \
           -fno-asynchronous-unwind-tables -fno-unwind-tables -Wall -Wextra
LDFLAGS := -m elf_i386 --oformat binary

.PHONY: all clean check

all: stage1.bin stage2.bin stage3.bin

stage3.o: stage3.S
	$(AS) $(AFLAGS) -o $@ $<

stage3_main.o: stage3.c
	$(CC) -m32 -std=c11 -O2 -ffreestanding -fno-builtin -fno-pic -fno-pie \
		-fno-stack-protector -mno-sse -mno-sse2 -mno-mmx -mno-80387 -msoft-float \
		-fno-asynchronous-unwind-tables -fno-unwind-tables -Wall -Wextra -c $< -o $@

stage3.bin: stage3.o stage3_main.o stage3.ld
	$(LD) $(LDFLAGS) -T stage3.ld -o $@ stage3.o stage3_main.o

stage1.o: stage1.S
	$(AS) $(AFLAGS) -o $@ $<

stage2.o: stage2.S
	$(AS) $(AFLAGS) -o $@ $<

stage2_main.o: stage2.c
	$(CC) $(CFLAGS) -c $< -o $@

stage1.bin: stage1.o stage1.ld
	$(LD) $(LDFLAGS) -T stage1.ld -o $@ stage1.o

stage2.bin: stage2.o stage2_main.o stage2.ld
	$(LD) $(LDFLAGS) -T stage2.ld -o $@ stage2.o stage2_main.o

check: all
	@test "$$(stat -c %s stage1.bin)" -eq 512 && echo "stage1: 512 bytes OK"
	@test "$$(tail -c 2 stage1.bin | od -An -tx1 | tr -d ' \n')" = 55aa \
		&& echo "stage1: signature 0x55AA OK"
	@echo "stage2: $$(stat -c %s stage2.bin) bytes"
	@echo "stage3: $$(stat -c %s stage3.bin) bytes"

clean:
	rm -f *.o *.bin
