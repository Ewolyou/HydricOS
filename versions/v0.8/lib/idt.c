#include "types.h"
#include "console.h"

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

static inline void outb(u16 port, u8 val)
{
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}
extern void irq1_stub();
extern void irq0_stub();
void timer_handler(void)
{
    outb(0x20, 0x20); // EOI
}

static void set_gate(int n, u32 handler)
{
    idt[n].low = handler & 0xFFFF;
    idt[n].high = (handler >> 16) & 0xFFFF;
    idt[n].sel = 0x08;
    idt[n].zero = 0;
    idt[n].flags = 0x8E;
}

void idt_init()
{
    idtr.limit = sizeof(idt) - 1;
    idtr.base = (u32)&idt;
    
    set_gate(32, (u32)irq0_stub);
    set_gate(33, (u32)irq1_stub);

    __asm__ volatile ("lidt %0" : : "m"(idtr));
}
