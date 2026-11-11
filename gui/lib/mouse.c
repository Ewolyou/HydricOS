#include "mouse.h"
#include "types.h"

static inline void outb(u16 port, u8 val)
{
	asm volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline u8 inb(u16 port)
{
	u8 ret;
	asm volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
	return ret;
}

volatile int mouse_x = 400;
volatile int mouse_y = 300;
volatile int old_mouse_x = 400;
volatile int old_mouse_y = 300;
volatile u8 mouse_buttons = 0;
volatile u8 old_mouse_buttons = 0;
volatile u8 mouse_moved = 0;
volatile u8 left_clicked = 0;
volatile u8 right_clicked = 0;
volatile u8 middle_clicked = 0;

static u8 mouse_cycle = 0;
static i8 mouse_packet[3];

static void mouse_wait(u8 type)
{
	u32 timeout = 100000;

	if(type == 0)
	{
		while(timeout--)
		{
			if((inb(0x64) & 1) != 0)
				return;
		}
	}
	else
	{
		while(timeout--)
		{
			if((inb(0x64) & 2) == 0)
				return;
		}
	}
}

static void mouse_write(u8 data)
{
	mouse_wait(1);
	outb(0x64, 0xD4);

	mouse_wait(1);
	outb(0x60, data);
}

static u8 mouse_read(void)
{
	mouse_wait(0);
	return inb(0x60);
}

void mouse_init(void)
{
	u8 status;

	/* Enable auxiliary mouse device */
	mouse_wait(1);
	outb(0x64, 0xA8);

	/* Read controller command byte */
	mouse_wait(1);
	outb(0x64, 0x20);

	status = mouse_read();

	/* Enable mouse IRQ12 */
	status |= 0x02;

	/* Enable mouse clock */
	status &= ~0x20;

	/* Write controller command byte */
	mouse_wait(1);
	outb(0x64, 0x60);

	mouse_wait(1);
	outb(0x60, status);

	/* Reset mouse to defaults */
	mouse_write(0xF6);
	mouse_read();

	/* Enable mouse data reporting */
	mouse_write(0xF4);
	mouse_read();

	mouse_cycle = 0;
}

void mouse_handler(void)
{
	u8 data = inb(0x60);

	if(mouse_cycle == 0)
	{
		/* First byte must have bit 3 set */
		if((data & 0x08) == 0)
			return;

		mouse_packet[0] = (i8)data;
		mouse_cycle = 1;
	}
	else if(mouse_cycle == 1)
	{
		mouse_packet[1] = (i8)data;
		mouse_cycle = 2;
	}
	else
	{
		mouse_packet[2] = (i8)data;
		mouse_cycle = 0;

		/* Ignore X/Y overflow */
		if(mouse_packet[0] & 0xC0)
			return;
		
		old_mouse_x = mouse_x;
		old_mouse_y = mouse_y;
		
		old_mouse_buttons = mouse_buttons;
		mouse_buttons = mouse_packet[0] & 0x07;

		mouse_x += (i8)mouse_packet[1];
		mouse_y -= (i8)mouse_packet[2];
		
		if(mouse_x != old_mouse_x || mouse_y != old_mouse_y) mouse_moved = 1;
		
		/* Keep cursor inside 800x600 */
		if(mouse_x < 0)
			mouse_x = 0;

		if(mouse_y < 0)
			mouse_y = 0;

		if(mouse_x >= 800)
			mouse_x = 799;

		if(mouse_y >= 600)
			mouse_y = 599;
			
		if((mouse_buttons & MOUSE_LEFT) &&
		     !(old_mouse_buttons & MOUSE_LEFT))
			left_clicked = 1;
			
		if((mouse_buttons & MOUSE_RIGHT) &&
		     !(old_mouse_buttons & MOUSE_RIGHT))
			right_clicked = 1;
		
		if((mouse_buttons & MOUSE_MIDDLE) &&
		     !(old_mouse_buttons & MOUSE_MIDDLE))
			middle_clicked = 1;
	}
}
