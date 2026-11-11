#include "types.h"

#define IDT_SIZE 256

struct idt_entry
{
	u16 low;
	u16 sel;
	u8 zero;
	u8 flags;
	u16 high;
} __attribute__((packed));

struct idt_entry idt[IDT_SIZE];

struct
{
	u16 limit;
	u32 base;
} __attribute__((packed)) idtr;

extern void irq1_stub(void);
extern void irq12_stub(void);

static void set_gate(int n, u32 handler)
{
	idt[n].low = handler & 0xFFFF;
	idt[n].sel = 0x08;
	idt[n].zero = 0;
	idt[n].flags = 0x8E;
	idt[n].high = (handler >> 16) & 0xFFFF;
}

void idt_init(void)
{
	idtr.limit = sizeof(idt) - 1;
	idtr.base = (u32)&idt;

	/* IRQ1 = keyboard -> vector 33 */
	set_gate(33, (u32)irq1_stub);

	/* IRQ12 = mouse -> vector 44 */
	set_gate(44, (u32)irq12_stub);

	asm volatile ("lidt %0" : : "m"(idtr));
}
