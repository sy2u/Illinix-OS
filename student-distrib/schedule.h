#ifndef _SCHEDULE_H
#define _SCHEDULE_H

#include "syscall.h"
#include "types.h"
#include "lib.h"
#include "pit.h"

#define NUM_TERM    3
#define SCHED_NUM   3
#define NO_TERM     -2

void sched_buf_init();
int  sched_arr[SCHED_NUM]; 

int32_t get_cur_sched();
int32_t get_cur_term();
void get_screen_pos_buf(uint16_t* x, uint16_t* y);
void set_screen_pos_buf(uint16_t x, uint16_t y);
int32_t terminal_switch(int tar_term);
int32_t scheduler();


#endif // _SCHEDULE_H
