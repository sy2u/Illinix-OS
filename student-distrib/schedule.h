#ifndef _SCHEDULE_H
#define _SCHEDULE_H

#include "syscall.h"
#include "types.h"

#define SCHED_NUM   3
#define NO_TERM     -2
extern int sched_arr[SCHED_NUM]; 
int32_t terminal_switch(int tar_term);

void scheduler();
#endif // _SCHEDULE_H
