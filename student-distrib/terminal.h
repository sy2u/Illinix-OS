#ifndef _TERMINAL_H
#define _TERMINAL_H

#include "lib.h"
#include "keyboard.h"

#define BUF_SIZE 128
struct terminal{
    char buf[BUF_SIZE];
    int len;
    int flag;
    int screen_x;
    int screen_y;
};
typedef struct terminal terminal;

int32_t terminal_open (const uint8_t* filename);
int32_t terminal_close (int32_t fd);
int32_t terminal_read (int32_t fd, void* buf, int32_t nbytes);
int32_t terminal_write (int32_t fd, const void* buf, int32_t nbytes);

int32_t illegal_open (const uint8_t* filename);
int32_t illegal_close (int32_t fd);
int32_t illegal_read (int32_t fd, void* buf, int32_t nbytes);
int32_t illegal_write (int32_t fd, const void* buf, int32_t nbytes);

#endif
