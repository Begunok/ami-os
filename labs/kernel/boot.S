.set MAGIC, 0x1BADB002
.set FLAGS, 0x2
.set CHECKSUM, -(MAGIC + FLAGS)

.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

.section .bss
.align 16
stack_bottom:
.skip 16384
stack_top:

.section .text
.global _start
.type _start, @function
_start:
	mov $stack_top, %esp
	push %ebx
	push %eax
	call kmain
	cli
1:	hlt
	jmp 1b

.global gdt_flush
gdt_flush:
	mov 4(%esp), %eax
	lgdt (%eax)
	mov $0x10, %ax
	mov %ax, %ds
	mov %ax, %es
	mov %ax, %fs
	mov %ax, %gs
	mov %ax, %ss
	ljmp $0x08, $1f
1:	ret

.global idt_flush
idt_flush:
	mov 4(%esp), %eax
	lidt (%eax)
	ret

.global irq0_stub
irq0_stub:
	pusha
	call timer_handler
	popa
	iret

.global isr_default_stub
isr_default_stub:
	pusha
	call default_handler
	popa
	iret

isr0:
	push $0
	push $0
	jmp isr_common
isr1:
	push $0
	push $1
	jmp isr_common
isr2:
	push $0
	push $2
	jmp isr_common
isr3:
	push $0
	push $3
	jmp isr_common
isr4:
	push $0
	push $4
	jmp isr_common
isr5:
	push $0
	push $5
	jmp isr_common
isr6:
	push $0
	push $6
	jmp isr_common
isr7:
	push $0
	push $7
	jmp isr_common
isr8:
	push $8
	jmp isr_common
isr9:
	push $0
	push $9
	jmp isr_common
isr10:
	push $10
	jmp isr_common
isr11:
	push $11
	jmp isr_common
isr12:
	push $12
	jmp isr_common
isr13:
	push $13
	jmp isr_common
isr14:
	push $14
	jmp isr_common
isr15:
	push $0
	push $15
	jmp isr_common
isr16:
	push $0
	push $16
	jmp isr_common
isr17:
	push $17
	jmp isr_common
isr18:
	push $0
	push $18
	jmp isr_common
isr19:
	push $0
	push $19
	jmp isr_common
isr20:
	push $0
	push $20
	jmp isr_common
isr21:
	push $0
	push $21
	jmp isr_common
isr22:
	push $0
	push $22
	jmp isr_common
isr23:
	push $0
	push $23
	jmp isr_common
isr24:
	push $0
	push $24
	jmp isr_common
isr25:
	push $0
	push $25
	jmp isr_common
isr26:
	push $0
	push $26
	jmp isr_common
isr27:
	push $0
	push $27
	jmp isr_common
isr28:
	push $0
	push $28
	jmp isr_common
isr29:
	push $0
	push $29
	jmp isr_common
isr30:
	push $30
	jmp isr_common
isr31:
	push $0
	push $31
	jmp isr_common

isr_common:
	pusha
	push %esp
	call exception_handler
	add $4, %esp
	popa
	add $8, %esp
	iret

.section .data
.global isr_table
isr_table:
	.long isr0
	.long isr1
	.long isr2
	.long isr3
	.long isr4
	.long isr5
	.long isr6
	.long isr7
	.long isr8
	.long isr9
	.long isr10
	.long isr11
	.long isr12
	.long isr13
	.long isr14
	.long isr15
	.long isr16
	.long isr17
	.long isr18
	.long isr19
	.long isr20
	.long isr21
	.long isr22
	.long isr23
	.long isr24
	.long isr25
	.long isr26
	.long isr27
	.long isr28
	.long isr29
	.long isr30
	.long isr31
