#include "types.h"

#define PIC1		0x20
#define PIC2		0xA0

#define PIC1_CMD	0x20
#define PIC1_DATA	0x21

#define PIC2_CMD	0xA0
#define PIC2_DATA	0xA1

static inline void outb(u16 port, u8 val)
{
	asm volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void pic_remap(void)
{
	/* Start initialization */
	outb(PIC1_CMD, 0x11);
	outb(PIC2_CMD, 0x11);

	/* IRQ offsets */
	outb(PIC1_DATA, 0x20);
	outb(PIC2_DATA, 0x28);

	/* Tell Master PIC about Slave PIC at IRQ2 */
	outb(PIC1_DATA, 4);
	outb(PIC2_DATA, 2);

	/* 8086 mode */
	outb(PIC1_DATA, 0x01);
	outb(PIC2_DATA, 0x01);

	/*
	 * Enable:
	 * IRQ1 = keyboard
	 * IRQ2 = slave PIC
	 */
	outb(PIC1_DATA, 0xF9);

	/*
	 * Enable:
	 * IRQ12 = PS/2 mouse
	 */
	outb(PIC2_DATA, 0xEF);
}
