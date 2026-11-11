#include "lib/vga.h"
#include "lib/console.h"
#include "lib/types.h"
#include "shell.h"
#include "lib/system.h"

/* COLORS
0x0 Black
0x1 Blue
0x2 Green
0x3 Cyan
0x4 Red
0x5 Magenta
0x6 Brown
0x7 Light Grey
0x8 Dark Grey
0x9 Light Blue
0xA Light Green
0xB Light Cyan
0xC Light Red
0xD Light Magenta
0xE Yellow
0xF White
*/

static inline void outb(unsigned short port, unsigned char val) {
    asm volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline unsigned char inb(unsigned short port) {
    unsigned char ret;
    asm volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

extern void pic_remap();
extern void idt_init();

u8 disk_buffer[HFILE_MAX_SIZE];
u8 disk_bufferc[HFILE_MAX_SIZE];
hDir hydfs[MAX_HDIRS];

void kernel_main(void)
{
	kclear();
	
	// hydfs init
	read_table(hydfs);
	
	// other init
	pic_remap();
	idt_init();
	
	// enable interrupts
    __asm__ volatile ("sti");
	
    kprint_color("HydricCore kernel loaded...\n", 0x03); kprint("Running HydricShell...");
	hydricshell_run(hydfs, disk_buffer, disk_bufferc);
	while (1) __asm__ volatile ("hlt");
}
