#ifndef API_H
#define API_H

#include "types.h"
#define KEYBOARD_PORT 0x60

typedef struct {
	void (*print)(const char*);
	void (*print_color)(const char*, u32);
	void (*print_2)(const char*, const char*);
	void (*putc)(const char);
	void (*puti)(int);
	void (*clear)(void);
	void (*clear_line)(void);
	void (*clear_buffer)(void);
	void (*mvcursor)(int, int);
	const char *(*get_buffer)(void);
	const char (*getc)(void);
	int (*strcmp)(const char*, const char*);
	int (*strncmp)(const char*, const char*, int);
	char *(*strcpy)(char*, const char*);
	char *(*strcat)(char*, const char*);
	size_t (*strlen)(const char*);
	void (*setprompt)(const char*);
	const char* (*get_input)(const char*);
	void (*setcolor)(u32,u32);
	volatile int *line_done;
	volatile u8 *char_done;
} API;

#endif
