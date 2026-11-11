#include "types.h"
#include "console.h"
#include "vga.h"

#define KEYBOARD_PORT 0x60

int cursor = 0;
extern char cmd_history[20][256];
extern int cmd_history_count;
extern int cmd_history_i;
extern char *prompt;

static inline void outb(u16 port, u8 val)
{
	__asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline u8 inb(u16 port)
{
	u8 ret;
	__asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
	return ret;
}

static void update_hw_cursor(int pos)
{
	outb(VGA_CTRL, 0x0F);
	outb(VGA_DATA, (u8)(pos & 0xFF));
	outb(VGA_CTRL, 0x0E);
	outb(VGA_DATA, (u8)((pos >> 8) & 0xFF));
}

void kclear(void)
{
	u16* vga = (u16*)0xB8000;

	for(int i = 0; i < 80 * 25; i++) {
		vga[i] = (kcolor << 8) | ' ';
	}
	cursor = 0;
	update_hw_cursor(cursor);
}

void kclear_line(void) {
	u16* vga = (u16*)0xB8000;
	cursor = (cursor / 80) * 80;
	for(int i = cursor; i < cursor + 80; i++)
		vga[i] = (kcolor << 8) | ' ';
	update_hw_cursor(cursor);
}
void kprint(const char* str)
{
	u16* vga = (u16*)0xB8000;
	int i = 0;
	while(str[i]) {
		if(str[i] == '\n') {
			cursor = cursor - (cursor % 80) + 80;
			if(cursor >= 80 * 25) {
				for(int y = 1; y < 25; y++)
					for(int x = 0; x < 80; x++)
						vga[(y - 1) * 80 + x] = vga[y * 80 + x];
				for(int x = 0; x < 80; x++)
					vga[24 * 80 + x] = (kcolor << 8) | ' ';
				cursor = 24 * 80;
			}
			i++;
			continue;
		}
		else if(str[i] == '\t') {
			int i = 0;
			do {vga[cursor] = (kcolor << 8) | ' ';
				cursor++; i++;
			} while(i < TAB_WIDTH);
			continue;
		}
		else if (str[i] == '\b' && (cursor % 80 > 2)) {
			cursor--;
			vga[cursor] = (kcolor << 8) | ' ';
		}
		else if(str[i] == '\r') {
			cursor = (cursor / 80) * 80;
			i++;
			continue;
		}
		vga[cursor] = (kcolor << 8) | str[i];
		i++;
		cursor++;

		if(cursor >= 80 * 25) {
			for(int y = 1; y < 25; y++)
				for(int x = 0; x < 80; x++)
					vga[(y - 1) * 80 + x] = vga[y * 80 + x];
			for(int x = 0; x < 80; x++)
				vga[24 * 80 + x] = (kcolor << 8) | ' ';
			cursor = 24 * 80;
		}
	}
	update_hw_cursor(cursor);
}

void kprint_color(const char* str, vga_color color)
{
	u16* vga = (u16*)0xB8000;
	int i = 0;
	while(str[i]) {
		if(str[i] == '\n') {
			cursor = cursor - (cursor % 80) + 80;
			if(cursor >= 80 * 25) {
				for(int y = 1; y < 25; y++)
					for(int x = 0; x < 80; x++)
						vga[(y - 1) * 80 + x] = vga[y * 80 + x];
				for(int x = 0; x < 80; x++)
					vga[24 * 80 + x] = (kcolor << 8) | ' ';
				cursor = 24 * 80;
			}
			i++;
			continue;
		}
		else if(str[i] == '\t') {
			int i = 0;
			do {vga[cursor] = (color << 8) | ' ';
				cursor++; i++;
			} while(i < TAB_WIDTH);
			continue;
		}
		else if (str[i] == '\b' && (cursor % 80 > prompt_len)) {
			cursor--;
			vga[cursor] = (kcolor << 8) | ' ';
		}
		else if(str[i] == '\r') {
			cursor = (cursor / 80) * 80;
			i++;
			continue;
		}
		vga[cursor] = (color << 8) | str[i];
		i++;
		cursor++;

		if(cursor >= 80 * 25) {
			for(int y = 1; y < 25; y++)
				for(int x = 0; x < 80; x++)
					vga[(y - 1) * 80 + x] = vga[y * 80 + x];
			for(int x = 0; x < 80; x++)
				vga[24 * 80 + x] = (kcolor << 8) | ' ';
			cursor = 24 * 80;
		}
	}
	update_hw_cursor(cursor);
}

void kmvcursor(int pos_cell)
{
    if(pos_cell < 0)
        pos_cell = 0;

    if(pos_cell >= 80 * 25)
        pos_cell = 80 * 25 - 1;
	
    cursor = pos_cell;
    update_hw_cursor(pos_cell);
}

//                                 SCANCODE MAPS

static char scancode_to_ascii[128] =
{
	0,  27, '1','2','3','4','5','6','7','8','9','0', '-', '=', '\b',
	'\t','q','w','e','r','t','y','u','i','o','p', '[',']','\n',
	0, 'a','s','d','f','g','h','j','k','l', ';','\'','#',
	0,'\\','z','x','c','v','b','n','m', ',', '.', '/', 0,
	0, 0, ' '
};

static char scancode_shift[128] =
{
	0,  27, '!','"', 0,'$','%','^','&','*','(',')', '_','+', '\b',
	'\t','Q','W','E','R','T','Y','U','I','O','P', '{','}','\n',
	0, 'A','S','D','F','G','H','J','K','L', ':','@','~',
	0,'|','Z','X','C','V','B','N','M', '<','>','?', 0,
	0, 0, ' '
};

static char scancode_caps[128] =
{
	0,  27, '1','2','3','4','5','6','7','8','9','0', '-', '=', '\b',
	'\t','Q','W','E','R','T','Y','U','I','O','P', '[',']','\n',
	0, 'A','S','D','F','G','H','J','K','L', ';','\'','#',
	0,'\\','Z','X','C','V','B','N','M', ',', '.', '/', 0,
	0, 0, ' '
};

//                                  INPUT STATE

static char input_buffer[256];
static int buf_index = 0;
static int shift = 0;
static int caps = 0;
static char draft_buffer[256];
volatile int line_done = 0;

void kclear_buffer(void)
{
    buf_index = 0;
    input_buffer[0] = 0;
}

void kputc(char c)
{
    u16* vga = (u16*)0xB8000;

    if (c == '\n') {
        cursor = ((cursor / 80) + 1) * 80;
    }
    else if (c == '\b' && (cursor % 80 > prompt_len)) {
		cursor--;
        vga[cursor] = (kcolor << 8) | ' ';
    }
    else if(c == '\t') {
		int i = 0;
		do {vga[cursor] = (kcolor << 8) | ' ';
			cursor++; i++;
		} while(i < TAB_WIDTH);
	}
	else if(c == '\r') {
		cursor = (cursor / 80) * 80;
	}
    else {
        vga[cursor] = (kcolor << 8) | c;
        cursor++;
    }

    if(cursor >= 80 * 25) {
		for(int y = 1; y < 25; y++)
			for(int x = 0; x < 80; x++)
				vga[(y - 1) * 80 + x] = vga[y * 80 + x];
		for(int x = 0; x < 80; x++)
			vga[24 * 80 + x] = (kcolor << 8) | ' ';
		cursor = 24 * 80;
	}
    update_hw_cursor(cursor);
}

//      *****************************************  KEYBOARD IRQ1  *******************************************************

void keyboard_handler(void)
{
	u8 sc = inb(KEYBOARD_PORT);

	if (sc & 0x80) {
		if (sc == 0xAA || sc == 0xB6)
			shift = 0;
		return;
	}
	
	if (sc == 0x2A || sc == 0x36) {
		shift = 1;
	return;
    }
    
    if (sc == 0x3A)
	{
		caps = !caps;
		return;
	}

	// arrow keys (scancode set 1)
	switch (sc) {
		case 0x48: // UP
			if(cmd_history_i > 0) {
				if(cmd_history_i == cmd_history_count)
					kstrcpy(draft_buffer, input_buffer);
				kclear_line(); kprint(prompt);
				kstrcpy(input_buffer, cmd_history[--cmd_history_i]);
				buf_index = kstrlen(input_buffer);
				kprint(cmd_history[cmd_history_i]);
			} return;
		case 0x50: // DOWN
			if(cmd_history_i < cmd_history_count - 1) {
				kclear_line(); kprint(prompt);
				kstrcpy(input_buffer, cmd_history[++cmd_history_i]);
				buf_index = kstrlen(input_buffer);
				kprint(cmd_history[cmd_history_i]);
			} else if(cmd_history_i == cmd_history_count - 1) {
				cmd_history_i = cmd_history_count;
				kclear_line(); kprint(prompt);
				kstrcpy(input_buffer, draft_buffer);
				buf_index = kstrlen(input_buffer);
				kprint(input_buffer);
			} return;
		//case 0x4B: kprint("\nLEFT\n"); return; // LEFT
		//case 0x4D: kprint("\nRIGHT\n"); return; // RIGHT
	}
	
	int uppercase = shift ^ caps;
	char c;
    if(uppercase && caps) c = scancode_caps[sc];
    else c = uppercase ? scancode_shift[sc] : scancode_to_ascii[sc];

    if (!c) return;

    // backspace
    if (c == '\b') {
        if (buf_index > 0 && (cursor % 80 > prompt_len)) {
            buf_index--;
            input_buffer[buf_index] = 0;
            kputc('\b');
        }
        return;
    }
    else if(c == '\n') {
		line_done = 1;
	}
    else {
        input_buffer[buf_index++] = c;
    }

    input_buffer[buf_index] = 0;

    kputc(c);
}

const char* kget_buffer(void) {
    return input_buffer;
}

//                    STRINGS
int kstrcmp(const char *a, const char *b)
{
	while(*a && (*a == *b)) {
		a++;
		b++;
	}
	return (u8)*a - (u8)*b;
}

int kstrncmp(const char *a, const char *b, int n)
{
	int i = 0;
	while(*a && (*a == *b) && (i < n)) {
		a++;
		b++;
		i++;
	}
	
	if(i == n)
		return 0;
	return (u8)*a - (u8)*b;
}

char *kstrcpy(char *dest, const char *src) {
	
	char *orig_dest = dest;
	while(*src) {
		*dest = *src;
		src++;
		dest++;
	}
	*dest = '\0';
	return orig_dest;
}

size_t kstrlen(const char *str) {
	if(!str) return 0;
	size_t i = 0;
	while(str[i] != '\0') i++;
	return (size_t)i;
}

extern int prompt_len;

void ksetprompt(const char *prompt_str) {
	kprint(prompt_str);
	prompt_len = kstrlen(prompt_str);
	kstrcpy(prompt, prompt_str);
	line_done = 0;
}

void kclear_2d_arr(const char *arr[], int size/*, int cmd_count*/) {
	for(int i = 0; i < size; i++) arr[i] = NULL;
}
