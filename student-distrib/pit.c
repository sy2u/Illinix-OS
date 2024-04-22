#include "pit.h"
#include "syscall.h"
#include "schedule.h"
#include "lib.h"

void pit_init() {
    outb(PIT_MODE, PIT_CMD);
    outb(FREQ_DIV & 0xFF, CHANEL_0);
    outb((FREQ_DIV >> 8) & 0xFF, CHANEL_0);
    enable_irq(PIT_IRQ);
}

void pit_handler() {
    scheduler();
    if( get_cur_sched() == get_cur_term() ){ update_term_cursor(); }
}
