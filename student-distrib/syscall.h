#ifndef _SYSCALL_H
#define _SYSCALL_H

#include "filesystem.h"
#include "terminal.h"

#define MAX_DESCS 8
#define EIGHT_MB 0x80000
#define EIGHT_KB 0x2000

typedef struct pcb_t {
    file_descriptor_t fds[MAX_DESCS];
    uint32_t parent_pid;
    uint32_t cur_pid;
    uint32_t exe_esp;
    uint32_t exe_ebp;
    char args[BUF_SIZE];
} pcb_t;

pcb_t* get_pcb(uint32_t pid);

pcb_t* get_cur_pcb();
