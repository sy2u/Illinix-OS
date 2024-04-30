#include <stdint.h>

#include "ece391support.h"
#include "ece391syscall.h"

#define BUFSIZE 32
#define OPSIZE  5

int main(){
    int32_t fd, cnt, ret;
    uint8_t buf[BUFSIZE], op_msg[BUFSIZE];

    if (0 != ece391_getargs (buf, BUFSIZE)) {
        ece391_fdputs (1, (uint8_t*)"could not read argument\n");
        return 3;
    }

    // check if this file exists
    if (-1 == (fd = ece391_open (buf))) {
        ece391_fdputs (1, (uint8_t*)"file not found\n");
	return 2;
    }

    // get content
    ece391_fdputs (1, (uint8_t*)"please enter the content\n");
    if (-1 == (cnt = ece391_read (0, buf, BUFSIZE-1))) {
        ece391_fdputs (1, (uint8_t*)"Can't read content from keyboard.\n");
        return 3;
    }

    // get writing mode
    ece391_fdputs (1, (uint8_t*)"please enter writing mode: 0 for appending, 1 for overwrite\n");
    if (-1 == (cnt = ece391_read (0, op_msg, BUFSIZE-1))) {
        ece391_fdputs (1, (uint8_t*)"Can't read content from keyboard.\n");
        return 3;
    }

    if( op_msg[0] == 0 ){
        ret = ece391_write(fd, buf, -ece391_strlen(buf));
    } else {
        ret = ece391_write(fd, buf, ece391_strlen(buf));
    }

    if( ret == -1 ){ 
        ece391_fdputs (1, (uint8_t*)"Date writing failed\n");
        return 3;
    } else {
        ece391_fdputs (1, (uint8_t*)"Date writing succeed\n");
        return 0;
    }

}
