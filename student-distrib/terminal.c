#include "terminal.h"

terminal term;
#define min(a, b) (a<b?a:b)

/* terminal_open
 * Description: Initialize variables for terminal
 * Inputs: filename - ignored
 * Outputs: None
 * Side Effects: None
 * Return Value: None
 */
int32_t terminal_open (const uint8_t* filename) {
    term.flag = 0;
    memset(term.buf, 0, sizeof(term.buf));
    term.len = 0;
    return 0;
}

/* terminal_close
 * Description: Nothing
 * Inputs: fd - ignored
 * Outputs: None
 * Side Effects: None
 * Return Value: None
 */
int32_t terminal_close (int32_t fd) {
    return 0;
}

/* terminal_read
 * Description: read from keyboard buffer to a specific bufffer
 * Inputs: fd - ignored
 *         buf - place to hold reading
 *         nbytes - number of bytes read
 * Outputs: None
 * Side Effects: None
 * Return Value: the actual length read from keyboard buffer
 */
int32_t terminal_read (int32_t fd, void* buf, int32_t nbytes) {
    // sanity check
    if( buf==NULL ){ return 0; }
    // read from kb buffer
    term.flag = 1;
    while (term.flag==1);
    int len = min(nbytes, term.len);
    memcpy(buf, term.buf, len);
    if( ((char*)buf)[len-1]!='\n'){ ((char*)buf)[len-1]='\n'; }
    // reset kb buffer
    term.flag = 0;
    memset(term.buf, 0, sizeof(term.buf));
    term.len = 0;
    return len;
}

/* terminal_write
 * Description: write from buffer to screen
 * Inputs: fd - ignored
 *         buf - place to hold reading
 *         nbytes - number of bytes read
 * Outputs: None
 * Side Effects: None
 * Return Value: the actual length written to screen
 */
int32_t terminal_write (int32_t fd, const void* buf, int32_t nbytes) {
    int i, j;
    // sanity check
    if( buf==NULL ){ return 0; }
    // write to VRAM
    for (i = 0; i < min(nbytes, strlen(buf)); i++){
        char text = ((char*)buf)[i];
        if( text != '\0' ){ // not print NUL char
            if( text == TAB ){ for( j = 0; j < 4; j++) putc(' '); }
            else{ putc(text); }
        }
    }
    return min(nbytes, strlen(buf));
}
