#include "terminal.h"

terminal term;
#define min(a, b) (a<b?a:b)

int32_t terminal_open (const uint8_t* filename) {
    term.flag = 0;
    return 0;
}
int32_t terminal_close (int32_t fd) {
    return 0;
}
// int32_t terminal_read (int32_t fd, void* buf, int32_t nbytes) {
//     while (term.flag==0);
//     int len = min(nbytes, strlen(term.buf));
//     memcpy(buf, term.buf, len);
//     term.flag = 0;
// }
// int32_t terminal_write (int32_t fd, const void* buf, int32_t nbytes) {
//     int i;
//     for (i = 0; i < min(nbytes, strlen(buf)); i++)
//         putc((char)buf[i]);
// }