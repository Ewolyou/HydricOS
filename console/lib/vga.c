#include "vga.h"
#include "types.h"

void ksetcolor(vga_color color) {kcolor = color;}
vga_color kcombine_color(vga_color bg, vga_color fg) {
	return ((bg & 0x0F) << 4) | (fg & 0x0F);
}
vga_color kcolor = default_color;
