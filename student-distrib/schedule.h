#ifndef _SCHEDULE_H
#define _SCHEDULE_H

#include "syscall.h"
#include "types.h"
#include "lib.h"
#include "terminal.h"
#include "pit.h"

#define NUM_TERM    3
#define SCHED_NUM   3
#define NO_TERM     -2

void tbuf_init();
int sched_arr[SCHED_NUM]; 
int32_t get_cur_sched();
// uint8_t if_match();

int32_t terminal_switch(int tar_term);
int32_t scheduler();


#endif // _SCHEDULE_H
