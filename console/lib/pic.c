#include "types.h"

#define PIC1 0x20
#define PIC2 0xA0
#define PIC1_CMD 0x20
#define PIC1_DATA 0x21
#define PIC2_CMD 0xA0
#define PIC2_DATA 0xA1

static inline void outb(u16 port, u8 val)
{
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void pic_remap()
{
	outb(PIC1_CMD, 0x11);
	outb(PIC2_CMD, 0x11);
	
	outb(PIC1_DATA, 0x20);
	outb(PIC2_DATA, 0x28);
	
	outb(PIC1_DATA, 4);
	outb(PIC2_DATA, 2);
	
	outb(PIC1_DATA, 0x01);
	outb(PIC2_DATA, 0x01);
	
	// mask
	outb(PIC1_DATA, 0xFD);
	outb(PIC2_DATA, 0xFF);
}
