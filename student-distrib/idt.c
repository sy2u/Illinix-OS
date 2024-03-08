#include "idt.h"

// init descriptor
void init_idt(){
    
}

// helper function


// handler
void exc_0x00(){ print("Exception Divide Error is raised.\n");  while(1); }
void exc_0x02(){ print("Exception NMI Interrupt is raised.\n");  while(1); }
void exc_0x03(){ print("Exception Breakpoint is raised.\n");  while(1); }
void exc_0x04(){ print("Exception Overflow is raised.\n");  while(1); }
void exc_0x05(){ print("Exception BOUND Range Exceeded is raised.\n");  while(1); }
void exc_0x06(){ print("Exception Invalid Opcode is raised.\n");  while(1); }
void exc_0x07(){ print("Exception Device Not Available is raised.\n");  while(1); }
void exc_0x08(){ print("Exception Double Fault is raised.\n");  while(1); }
void exc_0x09(){ print("Exception Coprocessor Segment Overrun is raised.\n");  while(1); }
void exc_0x0A(){ print("Exception Invalid TSS is raised.\n");  while(1); }
void exc_0x0B(){ print("Exception Segment Not Present is raised.\n");  while(1); }
void exc_0x0C(){ print("Exception Stack-Segment Fault is raised.\n");  while(1); }
void exc_0x0D(){ print("Exception General Protection is raised.\n");  while(1); }
void exc_0x0E(){ print("Exception Page Fault is raised.\n");  while(1); }
void exc_0x10(){ print("Exception x87 FPU Floating-Point Error is raised.\n");  while(1); }
void exc_0x11(){ print("Exception Alignment Check is raised.\n");  while(1); }
void exc_0x12(){ print("Exception Machine Check is raised.\n");  while(1); }
void exc_0x13(){ print("Exception SIMD Floating-Point is raised.\n");  while(1); }
void system_call(){ print("System call.\n"); }