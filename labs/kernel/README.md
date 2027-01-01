# Ami kernel (experimental)

A from-scratch x86 kernel written in C and assembly. It is a research lab and
is **not** part of the Basic, Server or Business images, which still run on the
Linux kernel from Alpine.

## Current state (0.0.2)

- Multiboot entry, 16 KiB stack, jump into C.
- Output to the COM1 serial port and the VGA text buffer.
- Flat 32-bit GDT, IDT with a default handler, PIC remapped to vectors 32-47.
- PIT timer at 100 Hz; the kernel waits for 10 ticks and prints `AMI_TIMER_OK`.

The kernel compiles locally. A QEMU boot run is performed by the
`Kernel lab` workflow and is not yet confirmed. The default handler does not
handle CPU exceptions that push an error code.

Not implemented yet: exception handlers, memory management, scheduler, a
file system, drivers, user space, 64-bit mode.

## Build and test

On Linux with `gcc` (32-bit support) and `qemu-system-i386`:

```sh
make
make test
```

`make test` passes only when both `AMI_KERNEL_OK` and `AMI_TIMER_OK` appear on the serial port.

## Roadmap

1. CPU exception handlers and panic output.
2. Physical and virtual memory manager.
3. Kernel threads and a scheduler.
4. System calls and a first user-space program.
5. A simple file system and a disk driver.
6. x86-64 long mode and UEFI boot.
