#include "lib/gui.h"
#include "lib/console.h"
#include "lib/types.h"
#include "lib/mouse.h"
#include "shell.h"
#include "lib/system.h"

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
extern volatile int line_done;
u8 disk_buffer[HFILE_MAX_SIZE];
u8 disk_bufferc[HFILE_MAX_SIZE];
hDir hydfs[MAX_HDIRS];
BootInfo *info;

void kernel_main(BootInfo *boot_info)
{
	info = boot_info;

	kclear();

	// hydfs init
	read_table(hydfs);
	
	// other init
	pic_remap();
	idt_init();
	mouse_init();
	// enable interrupts
    __asm__ volatile ("sti");
	
	// load shell
	kprint_color("HydricCore kernel loaded...\n", TEAL); kprint("Running HydricShell...\n");
	hydricshell_run(hydfs, disk_buffer, disk_bufferc);
	
	while (1) __asm__ volatile ("hlt");
}

