typedef unsigned char u8;
typedef unsigned short u16;

#define COM1 0x3F8
#define VGA ((volatile u16 *)0xB8000)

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

static void vga_clear(void) {
	for (int i = 0; i < 80 * 25; i++) VGA[i] = 0x0720;
}

static int vga_pos;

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

void kmain(void) {
	serial_init();
	vga_clear();
	puts_k("Ami kernel 0.0.1 (experimental)\n");
	puts_k("AMI_KERNEL_OK\n");
}
