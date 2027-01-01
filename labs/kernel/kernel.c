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
extern u32 isr_table[32];
extern u8 _kernel_end[];

struct frame {
	u32 edi, esi, ebp, esp, ebx, edx, ecx, eax;
	u32 int_no, err, eip, cs, eflags;
};

static void put_hex(u32 v) {
	const char *h = "0123456789ABCDEF";
	puts_k("0x");
	for (int i = 28; i >= 0; i -= 4) put(h[(v >> i) & 0xF]);
}

static void put_dec(u32 v) {
	char buf[11];
	int n = 0;
	if (v == 0) buf[n++] = '0';
	while (v) { buf[n++] = (char)('0' + v % 10); v /= 10; }
	while (n) put(buf[--n]);
}

static volatile u32 bp_hits;

void exception_handler(struct frame *f) {
	if (f->int_no == 3) {
		bp_hits++;
		return;
	}
	puts_k("AMI_PANIC exception=");
	put_dec(f->int_no);
	puts_k(" err=");
	put_hex(f->err);
	puts_k(" eip=");
	put_hex(f->eip);
	put('\n');
	for (;;) __asm__ volatile("cli; hlt");
}

struct mb_info {
	u32 flags, mem_lower, mem_upper, boot_device, cmdline, mods_count, mods_addr;
	u32 syms[4];
	u32 mmap_length, mmap_addr;
} __attribute__((packed));

struct mb_mmap {
	u32 size, base_low, base_high, len_low, len_high, type;
} __attribute__((packed));

#define PAGE 4096u
#define MAX_PAGES (1024u * 1024u)
static u32 bitmap[MAX_PAGES / 32];
static u32 free_pages;

static void page_mark_free(u32 p) {
	if (!(bitmap[p / 32] & (1u << (p % 32)))) return;
	bitmap[p / 32] &= ~(1u << (p % 32));
	free_pages++;
}

static void page_mark_used(u32 p) {
	if (bitmap[p / 32] & (1u << (p % 32))) return;
	bitmap[p / 32] |= 1u << (p % 32);
	free_pages--;
}

static void pmm_init(struct mb_info *mbi) {
	for (u32 i = 0; i < MAX_PAGES / 32; i++) bitmap[i] = 0xFFFFFFFFu;
	free_pages = 0;
	if (!(mbi->flags & (1u << 6))) return;
	u32 kend = ((u32)_kernel_end + PAGE - 1) / PAGE * PAGE;
	u32 addr = mbi->mmap_addr, end = mbi->mmap_addr + mbi->mmap_length;
	while (addr < end) {
		struct mb_mmap *m = (struct mb_mmap *)addr;
		if (m->type == 1 && m->base_high == 0) {
			u32 base = m->base_low;
			u32 len = m->len_high ? 0xFFFFFFFFu - base : m->len_low;
			if (len > 0xFFFFFFFFu - base) len = 0xFFFFFFFFu - base;
			u32 start = (base + PAGE - 1) / PAGE * PAGE;
			u32 stop = (base + len) / PAGE * PAGE;
			if (start < 0x100000u) start = 0x100000u;
			if (start < kend) start = kend;
			for (u32 a = start; a < stop; a += PAGE) {
				u32 p = a / PAGE;
				if (p >= MAX_PAGES) break;
				page_mark_free(p);
				if (a + PAGE < a) break;
			}
		}
		addr += m->size + 4;
	}
}

static u32 pmm_alloc(void) {
	for (u32 i = 0; i < MAX_PAGES / 32; i++) {
		if (bitmap[i] == 0xFFFFFFFFu) continue;
		for (u32 b = 0; b < 32; b++) {
			if (!(bitmap[i] & (1u << b))) {
				u32 p = i * 32 + b;
				page_mark_used(p);
				return p * PAGE;
			}
		}
	}
	return 0;
}

static void pmm_free(u32 addr) {
	page_mark_free(addr / PAGE);
}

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
	for (int i = 0; i < 32; i++) idt_set(i, isr_table[i]);
	idt_set(32, (u32)irq0_stub);
	idtp.limit = sizeof(idt) - 1;
	idtp.base = (u32)&idt;
	idt_flush((u32)&idtp);
}

void kmain(u32 magic, struct mb_info *mbi) {
	serial_init();
	vga_clear();
	puts_k("Ami kernel 0.0.3 (experimental)\n");
	puts_k("AMI_KERNEL_OK\n");
	gdt_init();
	puts_k("GDT loaded\n");
	pic_remap();
	idt_init();
	puts_k("IDT loaded\n");
	__asm__ volatile("int3");
	if (bp_hits == 1) puts_k("AMI_EXC_OK\n");
	if (magic == 0x2BADB002u) {
		pmm_init(mbi);
		puts_k("Free pages: ");
		put_dec(free_pages);
		put('\n');
		u32 a = pmm_alloc(), b = pmm_alloc();
		pmm_free(a);
		u32 c = pmm_alloc();
		if (a && b && a != b && c == a) puts_k("AMI_PMM_OK\n");
	}
	pit_init(100);
	__asm__ volatile("sti");
	while (ticks < TICKS_GOAL) __asm__ volatile("hlt");
	puts_k("AMI_TIMER_OK\n");
	for (;;) __asm__ volatile("cli; hlt");
}
