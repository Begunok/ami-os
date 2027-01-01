# Ami kernel (experimental)

A from-scratch x86 kernel written in C and assembly. It is a research lab and
is **not** part of the Basic, Server or Business images, which still run on the
Linux kernel from Alpine.

## Current state (0.0.3)

- Multiboot entry, 16 KiB stack, jump into C with the bootloader magic and info pointer.
- Output to the COM1 serial port and the VGA text buffer.
- Flat 32-bit GDT, IDT, PIC remapped to vectors 32-47, PIT timer at 100 Hz.
- CPU exception handlers for vectors 0-31. A breakpoint (`int3`) returns; any other exception prints `AMI_PANIC` with the vector, error code and EIP, then halts.
- Physical memory manager: a page bitmap built from the Multiboot memory map, with page allocate and free.

Boot markers on the serial port: `AMI_KERNEL_OK`, `AMI_EXC_OK`, `AMI_PMM_OK`, `AMI_TIMER_OK`.

The kernel compiles locally. A QEMU boot run is performed by the `Kernel lab`
workflow and has not been confirmed yet. The physical manager covers memory up
to 4 GiB and does not protect the Multiboot info structure or modules.

Not implemented yet: paging, kernel heap, scheduler, a file system, drivers,
user space, 64-bit mode.

## Build and test

On Linux with `gcc` (32-bit support) and `qemu-system-i386`:

```sh
make
make test
```

`make test` passes only when all four markers appear on the serial port.

## Roadmap

1. Paging and a kernel heap.
2. Kernel threads and a scheduler.
3. System calls and a first user-space program.
4. A simple file system and a disk driver.
5. x86-64 long mode and UEFI boot.
