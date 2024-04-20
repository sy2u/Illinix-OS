#include "schedule.h"
#include "lib.h"

int sched_arr[SCHED_NUM] = {NO_TERM, NO_TERM, NO_TERM};
extern int8_t term_id = -1;
int cur_sched = 0;

int32_t terminal_switch(int tar_term){
    int32_t i, cur_term;
    pcb_t *cur_pcb, *tar_pcb;
    // sanity check
    if( tar_term > 2 || tar_term < 0 ){ return -1; }
    // switch VRAM
    // cur_term not correct now, causing program to pause.
    cur_term = (int32_t)get_cur_pid();
    memcpy((uint8_t*)VRAM_ADDR+(cur_term+1)*FOUR_KB ,(uint8_t*)VRAM_ADDR, 0x1000);
    memcpy((uint8_t*)VRAM_ADDR, (uint8_t*)VRAM_ADDR+(tar_term+1)*FOUR_KB, 0x1000);
    // open the shell if not opened yet
    if(pid_list[tar_term] == 0){ 
        term_id = tar_term;
        execute((uint8_t*)"shell");
    } else {
        cur_pcb = get_cur_pcb();
        // already open, switch context
        register uint32_t saved_ebp asm("ebp");
        register uint32_t saved_esp asm("esp");
        cur_pcb->exe_ebp = saved_ebp;
        cur_pcb->exe_esp = saved_esp;
        // find current process
        tar_pcb = (pcb_t*)0;
        for(i = 0; i < MAX_PIDS; i++){
            tar_pcb = get_pcb(i);
            if(tar_pcb->term_id == tar_term && tar_pcb->child_flag){
                break;
            }
        }
        set_user_page(EIGHT_MB + i*FOUR_MB);
        tss.ss0 = KERNEL_DS;
        tss.esp0 = EIGHT_MB - i * EIGHT_KB - 4;

        if( tar_pcb == (pcb_t*)0 ){ return -1; }

        sti();
        send_eoi(KB_IRQ);

        // jump to next terminal
        asm volatile("  movl %0, %%ebp \n\
                        movl %1, %%esp "
                        : /* no output */
                        : "r" (tar_pcb->exe_ebp), \
                          "r" (tar_pcb->exe_esp)
                        : "ebp", "esp");
    }
    return 0;
}

void scheduler() {
    pcb_t* cur_pcb = get_cur_pcb();
    register uint32_t saved_ebp asm("ebp");
    cur_pcb->sched_ebp = saved_ebp;
    cur_sched = (cur_sched + 1) % SCHED_NUM;
    // 
    if (sched_arr[cur_sched] == NO_TERM) {
        // TODO: set vidmap
        execute((uint8_t*)"shell");
    }
    // TODO: set vidmap

    tss.ss0 = KERNEL_DS;
    tss.esp0 = EIGHT_MB - sched_arr[cur_sched] * EIGHT_KB - 4;

    set_user_page(EIGHT_MB + sched_arr[cur_sched] * FOUR_MB);
    pcb_t* next_pcb = get_pcb(sched_arr[cur_sched]);
    // Jump to nex return 
    asm volatile("movl %0, %%ebp \n\
                  leave          \n\
                  ret            \n"
                : /* no output */
                : "r" (next_pcb->sched_ebp), \
                : "ebp");

    return 0;


}