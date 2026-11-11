#ifndef GUI_H
#define GUI_H
#include "types.h"

#define TRANSPARENT 0x00000000
#define BLACK 0xFF000000
#define WHITE 0xFFFFFFFF
	
#define LIGHT_GRAY 0xFFBBBBBB
#define GRAY 0xFF999999
#define DARK_GRAY 0xFF555555

#define RED 0xFFFF0000
#define ORANGE 0xFFFF9900
#define YELLOW 0xFFFFFF00
#define GREEN 0xFF00FF00
#define CYAN 0xFF00FFFF
#define BLUE 0xFF0000FF
#define PURPLE 0xFF8800DD
#define MAGENTA 0xFFFF00FF
#define PINK 0xFFFF00BB

#define DARK_RED 0xFF770000
#define BROWN 0xFF884400
#define DARK_YELLOW 0xFF777700
#define DARK_GREEN 0xFF007700
#define TEAL 0xFF007777
#define DARK_BLUE 0xFF000077
#define DARK_PURPLE 0xFF550077
#define DARK_MAGENTA 0xFF770077
#define DARK_PINK 0xFF880055

#define default_color_bg 0xFF000000 // black bg
#define default_color_fg 0xFFBBBBBB //light grey text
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
void draw_bmp32(u8 *data, int pos_x, int pos_y, u8 overwrite);
void save_bg(int x, int y, int width, int height, u32 *dest);
void restore_bg(int x, int y, int width, int height, u32 *src);

#endif
