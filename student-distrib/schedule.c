#include "schedule.h"

int32_t cur_sched = 0; // TA
uint8_t cur_term = 0; // TS

int32_t sched_arr[SCHED_NUM] = {NO_TERM, NO_TERM, NO_TERM};
uint16_t screen_x[NUM_TERM], screen_y[NUM_TERM];

void get_screen_pos_buf(uint16_t* x, uint16_t* y){ 
  *x = screen_x[cur_term]; 
  *y = screen_y[cur_term];
}
void set_screen_pos_buf(uint16_t x, uint16_t y){
  screen_x[cur_term] = x;
  screen_y[cur_term] = y;
}
int32_t get_cur_sched(){ return cur_sched; }
int32_t get_cur_term(){ return cur_term; }

void sched_buf_init(){
    int i;
    for(i = 0; i < NUM_TERM; i++){
        screen_x[i] = 0;
        screen_y[i] = 0;
    }
}

int32_t terminal_switch(int tar_term){
    uint32_t cur_vidmap;

    // sanity check
    if( tar_term > 2 || tar_term < 0 ){ return -1; }

    // switch VRAM
    cur_vidmap = get_vidmap();
    set_vidmap(VRAM_ADDR);
    memcpy((uint8_t*)(VBUF_ADDR+cur_term*FOUR_KB) ,(uint8_t*)VRAM_ADDR, FOUR_KB);
    memcpy((uint8_t*)VRAM_ADDR, (uint8_t*)(VBUF_ADDR+tar_term*FOUR_KB), FOUR_KB);
    // check TS & TA, reset vidmap
    if(tar_term != cur_sched){ set_vidmap(cur_vidmap); }

    // set parameters
    update_cursor(screen_x[tar_term], screen_y[tar_term]);
    cur_term = tar_term;

    send_eoi(KB_IRQ);
    sti();
    return 0;
}

int32_t scheduler() {
    pcb_t *cur_pcb, *next_pcb;
    int32_t pre_sched = cur_sched;

    cur_sched = (cur_sched + 1) % SCHED_NUM;
    cur_pcb = get_cur_pcb();
    next_pcb = get_pcb(sched_arr[cur_sched]);

    register uint32_t saved_ebp asm("ebp");
    register uint32_t saved_esp asm("esp");
    cur_pcb->ebp = saved_ebp;
    cur_pcb->esp = saved_esp;
    
    // set vidmap
    if(cur_term == cur_sched){ set_vidmap(VRAM_ADDR); } else { set_vidmap(VBUF_ADDR + cur_sched*FOUR_KB); }
    // set terminal parameter
    get_screen_pos_lib(&(screen_x[pre_sched]),&(screen_y[pre_sched]));
    set_screen_pos_lib(screen_x[cur_sched], screen_y[cur_sched]);
    if(cur_sched == cur_term){ update_cursor(screen_x[cur_sched], screen_y[cur_sched]); }

    // launch base shells
    if (sched_arr[cur_sched] == NO_TERM) {
        sched_arr[cur_sched] = cur_sched;
        send_eoi(PIT_IRQ);
        sti();
        execute((uint8_t*)"shell");
    }

    // do context switch
    tss.ss0 = KERNEL_DS;
    tss.esp0 = EIGHT_MB - sched_arr[cur_sched] * EIGHT_KB - 4;

    set_user_page(EIGHT_MB + sched_arr[cur_sched] * FOUR_MB);

    send_eoi(PIT_IRQ);
    sti();
    // Jump to nex return 
    asm volatile("movl %0, %%ebp \n\
                  movl %1, %%esp \n\
                  leave          \n\
                  ret            \n"
                : /* no output */
                : "r" (next_pcb->ebp),\
                  "r" (next_pcb->esp)
                : "ebp", "esp");

    return 0;

}
