CC ?= gcc
CFLAGS = -m32 -ffreestanding -fno-stack-protector -fno-pic -O2 -Wall -Wextra
LDFLAGS = -m32 -nostdlib -no-pie -T linker.ld -Wl,-z,noexecstack

all: ami-kernel.elf

boot.o: boot.S
	$(CC) $(CFLAGS) -c $< -o $@

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c $< -o $@

ami-kernel.elf: boot.o kernel.o linker.ld
	$(CC) $(LDFLAGS) boot.o kernel.o -o $@

test: ami-kernel.elf
	timeout 20 qemu-system-i386 -kernel ami-kernel.elf -display none -serial stdio -no-reboot > serial.log || true
	grep -q AMI_KERNEL_OK serial.log
	grep -q AMI_EXC_OK serial.log
	grep -q AMI_PMM_OK serial.log
	grep -q AMI_TIMER_OK serial.log

clean:
	rm -f *.o ami-kernel.elf serial.log

.PHONY: all test clean
