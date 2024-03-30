#include "syscall.h"

pcb_t* get_pcb(uint32_t pid) {
    return (pcb_t*) (EIGHT_MB - (pid+1) * EIGHT_KB);
}

pcb_t* get_cur_pcb() {
    uint32_t esp;
    asm("movl %%esp, %0" : "=r"(esp));
    uint32_t cur_pid = (EIGHT_MB - esp) / EIGHT_KB;
    return get_pcb(cur_pid);
}
