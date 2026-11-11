#ifndef CONSOLE_H
#define CONSOLE_H

#define TAB_WIDTH 4
#define default_prompt "> "

void kputc(const char c);
void kputi(int n);
void kprint(const char *str);
void kprint_2(const char *str1, const char *str2);
void kprint_color(const char* str, vga_color color);

void kclear(void);
void kclear_line(void);
void kmvcursor(int x, int y);

void keyboard_handler(void);
void kclear_buffer(void);
const char* kget_buffer(void);
const char kgetc(void);

int kstrcmp(const char *a, const char *b);
int kstrncmp(const char *a, const char *b, int n);
char *kstrcpy(char *dest, const char *src);
size_t kstrlen(const char *str);
char *kstrcat(char *dest, const char *src);
extern int cursor;
extern char *prompt;
extern int prompt_len;
void ksetprompt(const char *prompt_str);
const char* kget_input(const char *prompt_str);
//void kclear_cmd_history(const char *history_buffer[], int size, int cmd_count);

#endif
