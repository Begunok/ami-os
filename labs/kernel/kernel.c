typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define COM1 0x3F8
#define VGA ((volatile u16 *)0xB8000)
#define TICKS_GOAL 10

static inline void outb(u16 port, u8 val) {
	__asm__ volatile("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline u8 inb(u16 port) {
	u8 v;
	__asm__ volatile("inb %1, %0" : "=a"(v) : "Nd"(port));
	return v;
}

static void serial_init(void) {
	outb(COM1 + 1, 0x00);
	outb(COM1 + 3, 0x80);
	outb(COM1 + 0, 0x03);
	outb(COM1 + 1, 0x00);
	outb(COM1 + 3, 0x03);
	outb(COM1 + 2, 0xC7);
	outb(COM1 + 4, 0x0B);
}

static void serial_putc(char c) {
	while (!(inb(COM1 + 5) & 0x20)) {}
	outb(COM1, (u8)c);
}

static int vga_pos;

static void vga_clear(void) {
	for (int i = 0; i < 80 * 25; i++) VGA[i] = 0x0720;
	vga_pos = 0;
}

static void put(char c) {
	serial_putc(c);
	if (c == '\n') {
		vga_pos = (vga_pos / 80 + 1) * 80;
	} else {
		VGA[vga_pos++] = (u16)(0x0F00 | (u8)c);
	}
	if (vga_pos >= 80 * 25) vga_pos = 0;
}

static void puts_k(const char *s) {
	while (*s) put(*s++);
}

struct gdt_entry { u16 limit_low, base_low; u8 base_mid, access, gran, base_high; } __attribute__((packed));
struct dt_ptr { u16 limit; u32 base; } __attribute__((packed));
struct idt_entry { u16 off_low, sel; u8 zero, flags; u16 off_high; } __attribute__((packed));

static struct gdt_entry gdt[3];
static struct dt_ptr gdtp;
static struct idt_entry idt[256];
static struct dt_ptr idtp;

extern void gdt_flush(u32);
extern void idt_flush(u32);
extern void irq0_stub(void);
extern void isr_default_stub(void);

static void gdt_set(int i, u8 access, u8 gran) {
	gdt[i].limit_low = 0xFFFF;
	gdt[i].base_low = 0;
	gdt[i].base_mid = 0;
	gdt[i].access = access;
	gdt[i].gran = gran;
	gdt[i].base_high = 0;
}

static void gdt_init(void) {
	gdt_set(0, 0, 0);
	gdt[0].limit_low = 0;
	gdt_set(1, 0x9A, 0xCF);
	gdt_set(2, 0x92, 0xCF);
	gdtp.limit = sizeof(gdt) - 1;
	gdtp.base = (u32)&gdt;
	gdt_flush((u32)&gdtp);
}

static void idt_set(int i, u32 handler) {
	idt[i].off_low = handler & 0xFFFF;
	idt[i].sel = 0x08;
	idt[i].zero = 0;
	idt[i].flags = 0x8E;
	idt[i].off_high = (handler >> 16) & 0xFFFF;
}

static void pic_remap(void) {
	outb(0x20, 0x11); outb(0xA0, 0x11);
	outb(0x21, 0x20); outb(0xA1, 0x28);
	outb(0x21, 0x04); outb(0xA1, 0x02);
	outb(0x21, 0x01); outb(0xA1, 0x01);
	outb(0x21, 0xFE);
	outb(0xA1, 0xFF);
}

static void pit_init(u32 hz) {
	u32 div = 1193182 / hz;
	outb(0x43, 0x36);
	outb(0x40, (u8)(div & 0xFF));
	outb(0x40, (u8)((div >> 8) & 0xFF));
}

static volatile u32 ticks;

void timer_handler(void) {
	ticks++;
	outb(0x20, 0x20);
}

void default_handler(void) {
	outb(0x20, 0x20);
}

static void idt_init(void) {
	for (int i = 0; i < 256; i++) idt_set(i, (u32)isr_default_stub);
	idt_set(32, (u32)irq0_stub);
	idtp.limit = sizeof(idt) - 1;
	idtp.base = (u32)&idt;
	idt_flush((u32)&idtp);
}

void kmain(void) {
	serial_init();
	vga_clear();
	puts_k("Ami kernel 0.0.2 (experimental)\n");
	puts_k("AMI_KERNEL_OK\n");
	gdt_init();
	puts_k("GDT loaded\n");
	pic_remap();
	idt_init();
	puts_k("IDT loaded\n");
	pit_init(100);
	__asm__ volatile("sti");
	while (ticks < TICKS_GOAL) __asm__ volatile("hlt");
	puts_k("AMI_TIMER_OK\n");
	for (;;) __asm__ volatile("cli; hlt");
}
