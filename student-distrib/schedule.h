#ifndef _SCHEDULE_H
#define _SCHEDULE_H

#include "syscall.h"
#include "types.h"
#include "lib.h"
#include "terminal.h"

#define NUM_TERM    3
#define SCHED_NUM   3
#define NO_TERM     -2

int sched_arr[SCHED_NUM]; 
uint8_t get_pit_flag();
void clear_pit_flag();
void tbuf_init();

int32_t terminal_switch(int tar_term);
int32_t scheduler();


#endif // _SCHEDULE_H
