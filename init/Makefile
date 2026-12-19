CC ?= gcc
CFLAGS := -std=c11 -O2 -ffreestanding -fno-builtin -fno-pic -fno-pie \
          -fno-stack-protector -fno-asynchronous-unwind-tables -Wall -Wextra
LDFLAGS := -nostdlib -static -no-pie -Wl,-z,noexecstack

.PHONY: all clean

all: lfh-init lfh-logd lfh-svcs lfh-devd lfh-sh lfh-ls lfh-cat lfh-ip lfh-ping

lfh-init: src/init_zero.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

lfh-logd: src/logd_zero.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

lfh-svcs: src/svcs_zero.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

lfh-devd: src/devd_zero.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

lfh-sh: src/sh_final.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

lfh-ls: src/ls_zero.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

lfh-cat: src/cat_zero.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

lfh-ip: src/ip_zero.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

lfh-ping: src/ping_zero.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

lfh-sh-libc: src/sh_libc.c ../libc/liblfhc.a
	$(CC) $(CFLAGS) $(LDFLAGS) -Wl,--gc-sections -Wl,-e,_start \
		-I"../libc/include" -o $@ $< ../libc/liblfhc.a

clean:
	rm -f lfh-init lfh-logd lfh-svcs lfh-devd lfh-sh lfh-ls lfh-cat lfh-ip lfh-ping
