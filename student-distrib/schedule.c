#include "schedule.h"

int32_t cur_sched = -1; // TA
uint8_t cur_term = 0; // TS

int32_t sched_arr[SCHED_NUM] = {NO_TERM, NO_TERM, NO_TERM};
uint16_t cursor_pos[NUM_TERM];
terminal term_buf[NUM_TERM];

int32_t get_cur_sched(){ return cur_sched; }

void tbuf_init(){
    int i;
    memset(cursor_pos, 0, NUM_TERM*sizeof(uint16_t));
    for(i = 0; i < NUM_TERM; i++){
        memset(term_buf[i].buf, 0, BUF_SIZE*sizeof(char));
        term_buf[i].len = 0;
        term_buf[i].flag = 1;
    }
}

int32_t terminal_switch(int tar_term){
    // sanity check
    if( tar_term > 2 || tar_term < 0 ){ return -1; }

    // save terminal info
    cursor_pos[cur_term] = get_cursor_position();
    get_term_buf(&(term_buf[cur_term]));

    // switch VRAM
    memcpy((uint8_t*)(VBUF_ADDR+cur_term*FOUR_KB) ,(uint8_t*)VRAM_ADDR, 0x1000);
    memcpy((uint8_t*)VRAM_ADDR, (uint8_t*)(VBUF_ADDR+tar_term*FOUR_KB), 0x1000);
    // set parameters
    update_cursor_pos(cursor_pos[tar_term]);
    set_term_buf(&(term_buf[tar_term]));

    // check TS & TA, reset vidmap
    if(cur_term == cur_sched){ set_vidmap(VRAM_ADDR); }
    
    // PIT would make sure all base shell already opened
    cur_term = tar_term;
    send_eoi(KB_IRQ);
    sti();
    
    return 0;
}

int32_t scheduler() {
    pcb_t* cur_pcb = get_cur_pcb();
    register uint32_t saved_ebp asm("ebp");
    register uint32_t saved_esp asm("esp");
    cur_pcb->ebp = saved_ebp;
    cur_pcb->esp = saved_esp;
    cur_sched = (cur_sched + 1) % SCHED_NUM; // already updated here

    // launch base shells
    if (sched_arr[cur_sched] == NO_TERM) {
        sched_arr[cur_sched] = cur_sched;
        if(cur_term == cur_sched){ set_vidmap(VRAM_ADDR); } else { set_vidmap(VBUF_ADDR + cur_sched*FOUR_KB); }
        send_eoi(PIT_IRQ);
        sti();
        execute((uint8_t*)"shell");
    }

    // set vidmap
    if(cur_term == cur_sched){ // TS==TA
        set_vidmap(VRAM_ADDR);
    } else { // TS != TA
        set_vidmap(VBUF_ADDR + cur_sched*FOUR_KB);
    }

    // do context switch
    tss.ss0 = KERNEL_DS;
    tss.esp0 = EIGHT_MB - sched_arr[cur_sched] * EIGHT_KB - 4;

    set_user_page(EIGHT_MB + sched_arr[cur_sched] * FOUR_MB);
    pcb_t* next_pcb = get_pcb(sched_arr[cur_sched]);

    send_eoi(PIT_IRQ);
    sti();
    // Jump to nex return 
    asm volatile("movl %0, %%ebp \n\
                  movl %0, %%esp \n\
                  leave          \n\
                  ret            \n"
                : /* no output */
                : "r" (next_pcb->ebp),\
                  "r" (next_pcb->esp)
                : "ebp", "esp");

    return 0;

}
