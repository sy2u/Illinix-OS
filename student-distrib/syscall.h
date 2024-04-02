#ifndef _SYSCALL_H
#define _SYSCALL_H

#include "filesystem.h"
#include "terminal.h"
#include "paging.h"

#define MAX_DESCS           8
#define MAX_PIDS            6
#define MAX_CMD             128
#define EIGHT_MB            0x80000
#define EIGHT_KB            0x2000
#define PROGRAM_IMAGE       0x08048000

uint8_t pid_list[MAX_PIDS] = {0,0,0,0,0,0}; // 0 for free, 1 for busy

typedef struct pcb_t { 
    // don't need cur_pid, cause cur_pid and phys_addr is one-to-one mapping
    file_descriptor_t fds[MAX_DESCS];
    uint32_t cur_pid;
    uint32_t parent_pid;
    uint32_t exe_esp;
    uint32_t exe_ebp;
    char args[BUF_SIZE];
} pcb_t;

pcb_t* get_pcb(uint32_t pid);
pcb_t* get_cur_pcb();

// system call function interface from Appendix B
int32_t execute (const uint8_t* command);
int32_t halt (uint8_t status);
