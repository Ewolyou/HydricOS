#ifndef TYPES_H
#define TYPES_H

#define NULL ((void*)0)
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long size_t;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef signed char i8;
typedef signed short i16;
typedef signed int i32;

typedef struct __attribute__((packed))
{
    unsigned int framebuffer;
    unsigned short width; // 800
    unsigned short height; // 600
    unsigned char bpp;
    unsigned short pitch;

} BootInfo;

#endif
