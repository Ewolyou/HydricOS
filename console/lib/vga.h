#ifndef VGA_H
#define VGA_H
#include "types.h"

#define default_color 0x07 // black bg, light grey text
#define default_color_str "07"
#define VGA_CTRL 0x3D4
#define VGA_DATA 0x3D5
extern vga_color kcolor;
void ksetcolor(vga_color color);
vga_color kcombine_color(vga_color bg, vga_color fg);
typedef struct {
	char color;
	vga_color color_code;
} Colors;

#endif
