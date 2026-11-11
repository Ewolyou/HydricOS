#ifndef MOUSE_H
#define MOUSE_H

#include "types.h"

#define MOUSE_LEFT 0x01
#define MOUSE_RIGHT 0x02
#define MOUSE_MIDDLE 0x04

extern volatile int mouse_x;
extern volatile int mouse_y;
extern volatile int old_mouse_x;
extern volatile int old_mouse_y;
extern volatile u8 mouse_buttons;
extern volatile u8 old_mouse_buttons;
extern volatile u8 mouse_moved;
extern volatile u8 left_clicked;
extern volatile u8 right_clicked;
extern volatile u8 middle_clicked;

void mouse_init(void);
void mouse_handler(void);

#endif
