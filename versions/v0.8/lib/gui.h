#ifndef GUI_H
#define GUI_H
#include "types.h"

#define BLACK 0x000000
#define WHITE 0xFFFFFF
	
#define RED 0xFF0000
#define ORANGE 0xFF9900
#define YELLOW 0xFFFF00
#define GREEN 0x00FF00
#define CYAN 0x00FFFF
#define BLUE 0x0000FF
#define PURPLE 0x8800DD
#define MAGENTA 0xFF00FF
#define PINK 0xFF00BB

#define DARK_RED 0x770000
#define BROWN 0x884400
#define DARK_YELLOW 0x777700
#define DARK_GREEN 0x007700
#define TEAL 0x007777
#define DARK_BLUE 0x000077
#define DARK_PURPLE 0x550077
#define DARK_MAGENTA 0x770077
#define DARK_PINK 0x880055
	
#define LIGHT_GRAY 0xBBBBBB
#define GRAY 0x999999
#define DARK_GRAY 0x555555

#define default_color_bg 0x000000 // black bg
#define default_color_fg 0xBBBBBB //light grey text
#define default_color_str "07"
#define VGA_CTRL 0x3D4
#define VGA_DATA 0x3D5

extern u32 kcolor_bg;
extern u32 kcolor_fg;
void ksetcolor(u32 bg, u32 fg);
typedef struct {
	char color;
	u32 color_code;
} Colors;

// BY dhepper on GitHub, font8x8, font8x8_basic.h
extern char font8x8_basic[128][8];

void draw_pixel(int x, int y, u32 color);
void fill_screen(u32 color);
void draw_char(int x, int y, char c, u32 color);
void draw_str(int x, int y, char *str, u32 color);
void draw_box(int startx, int starty, int endx, int endy, u32 color);
void draw_square(int startx, int starty, int size, u32 color);
void draw_rect(int startx, int starty, int sizex, int sizey, u32 color);
extern u32 spectrum[3][10];
void draw_spectrum(int startx, int starty, int sizex, int sizey, int type);

#endif
