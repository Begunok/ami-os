# Ami kernel (experimental)

A from-scratch x86 kernel written in C and assembly. It is a research lab and
is **not** part of the Basic, Server or Business images, which still run on the
Linux kernel from Alpine.

## Current state

- Multiboot entry, 16 KiB stack, jump into C.
- Output to the COM1 serial port and the VGA text buffer.
- Prints `AMI_KERNEL_OK` on boot.

Not implemented yet: GDT/IDT, interrupts, memory management, scheduler, a
file system, drivers, user space, 64-bit mode.

## Build and test

On Linux with `gcc` (32-bit support) and `qemu-system-i386`:

```sh
make
make test
```

## Roadmap

1. GDT, IDT, PIC and timer interrupts.
2. Physical and virtual memory manager.
3. Kernel threads and a scheduler.
4. System calls and a first user-space program.
5. A simple file system and a disk driver.
6. x86-64 long mode and UEFI boot.
