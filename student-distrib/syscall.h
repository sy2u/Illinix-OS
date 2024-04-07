#ifndef _SYSCALL_H
#define _SYSCALL_H

#include "filesystem.h"
#include "terminal.h"
#include "paging.h"

// #define MAX_DESCS           8        defined in filesystem.h
#define MAX_PIDS            6
#define MAX_CMD             128
#define EIGHT_MB            0x800000
#define EIGHT_KB            0x2000
#define PROGRAM_IMAGE       0x08048000

typedef struct pcb_t { 
    // don't need cur_pid, cause cur_pid and phys_addr is one-to-one mapping
    file_descriptor_t fds[MAX_DESCS];
    uint32_t cur_pid;
    uint32_t parent_pid;
    uint32_t exe_esp;
    uint32_t exe_ebp;
    uint8_t args[BUF_SIZE];
} pcb_t;

pcb_t* get_pcb(uint32_t pid);
pcb_t* get_cur_pcb();

// system call function interface from Appendix B
extern int32_t execute (const uint8_t* command);
extern int32_t halt (uint8_t status);
extern int32_t read (int32_t fd, void* buf, int32_t nbytes);
extern int32_t write (int32_t fd, const void* buf, int32_t nbytes);
extern int32_t open (const uint8_t* filename);
extern int32_t close (int32_t fd);
extern int32_t getargs (uint8_t* buf, int32_t nbytes);
extern int32_t vidmap (uint8_t** screen_start);
extern int32_t set_handler (int32_t signum, void* handler_address);
extern int32_t sigreturn (void);

#endif // _SYSCALL_H
