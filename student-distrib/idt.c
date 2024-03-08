#include "idt.h"

// init descriptor
void init_idt(){
    int i;
    for(i = 0; i < NUM_VEC; i++){
        idt[i].val[0] = 0;
        idt[i].val[1] = 0;
    }
    // init exceptions
    for(i = 0; i < NUM_EXC; i++){
        idt[i].dpl = 0;
        idt[i].present = 1;
        idt[i].gate_type = 0xF;
        idt[i].seg_selector = KERNEL_CS;
    }
    // init interrupts
    for(i = 0; i < NUM_INT; i++){
        idt[INT_BASE + i].dpl = 0;
        idt[INT_BASE + i].present = 1;
        idt[INT_BASE + i].gate_type = 0xE;
        idt[INT_BASE + i].seg_selector = KERNEL_CS;
    }
    // init system call
    for(i = 0; i < NUM_SYS; i++){
        idt[SYS_BASE + i].dpl = 3;
        idt[SYS_BASE + i].present = 1;
        idt[SYS_BASE + i].gate_type = 0xE;
        idt[SYS_BASE + i].seg_selector = KERNEL_CS;
    }
    
    // set exception handlers
    SET_IDT_ENTRY(idt[0], exc_0x00);
    SET_IDT_ENTRY(idt[1], exc_0x01);
    SET_IDT_ENTRY(idt[2], exc_0x02);
    SET_IDT_ENTRY(idt[3], exc_0x03);
    SET_IDT_ENTRY(idt[4], exc_0x04);
    SET_IDT_ENTRY(idt[5], exc_0x05);
    SET_IDT_ENTRY(idt[6], exc_0x06);
    SET_IDT_ENTRY(idt[7], exc_0x07);
    SET_IDT_ENTRY(idt[8], exc_0x08);
    SET_IDT_ENTRY(idt[9], exc_0x09);
    SET_IDT_ENTRY(idt[10], exc_0x0A);
    SET_IDT_ENTRY(idt[11], exc_0x0B);
    SET_IDT_ENTRY(idt[12], exc_0x0C);
    SET_IDT_ENTRY(idt[13], exc_0x0D);
    SET_IDT_ENTRY(idt[14], exc_0x0E);
    SET_IDT_ENTRY(idt[15], exc_0x0F);
    SET_IDT_ENTRY(idt[16], exc_0x10);
    SET_IDT_ENTRY(idt[17], exc_0x11);
    SET_IDT_ENTRY(idt[18], exc_0x12);
    SET_IDT_ENTRY(idt[19], exc_0x13);
    SET_IDT_ENTRY(idt[0x80], system_call);
}


// handler
void exc_0x00(){ cli(); printf("Exception 0x00 Divide Error is raised.\n");                  while(1);   sti();}
void exc_0x01(){ cli(); printf("Exception 0x01 Intel Reserved is raised.\n");                while(1);   sti();}
void exc_0x02(){ cli(); printf("Exception 0x02 NMI Interrupt is raised.\n");                 while(1);   sti();}
void exc_0x03(){ cli(); printf("Exception 0x03 Breakpoint is raised.\n");                    while(1);   sti();}
void exc_0x04(){ cli(); printf("Exception 0x04 Overflow is raised.\n");                      while(1);   sti();}
void exc_0x05(){ cli(); printf("Exception 0x05 BOUND Range Exceeded is raised.\n");          while(1);   sti();}
void exc_0x06(){ cli(); printf("Exception 0x06 Invalid Opcode is raised.\n");                while(1);   sti();}
void exc_0x07(){ cli(); printf("Exception 0x07 Device Not Available is raised.\n");          while(1);   sti();}
void exc_0x08(){ cli(); printf("Exception 0x08 Double Fault is raised.\n");                  while(1);   sti();}
void exc_0x09(){ cli(); printf("Exception 0x09 Coprocessor Segment Overrun is raised.\n");   while(1);   sti();}
void exc_0x0A(){ cli(); printf("Exception 0x0A Invalid TSS is raised.\n");                   while(1);   sti();}
void exc_0x0B(){ cli(); printf("Exception 0x0B Segment Not Present is raised.\n");           while(1);   sti();}
void exc_0x0C(){ cli(); printf("Exception 0x0C Stack-Segment Fault is raised.\n");           while(1);   sti();}
void exc_0x0D(){ cli(); printf("Exception 0x0D General Protection is raised.\n");            while(1);   sti();}
void exc_0x0E(){ cli(); printf("Exception 0x0E Page Fault is raised.\n");                    while(1);   sti();}
void exc_0x0F(){ cli(); printf("Exception 0x0F Intel Reserved is raised.\n");                while(1);   sti();}
void exc_0x10(){ cli(); printf("Exception 0x10 x87 FPU Floating-Point Error is raised.\n");  while(1);   sti();}
void exc_0x11(){ cli(); printf("Exception 0x11 Alignment Check is raised.\n");               while(1);   sti();}
void exc_0x12(){ cli(); printf("Exception 0x12 Machine Check is raised.\n");                 while(1);   sti();}
void exc_0x13(){ cli(); printf("Exception 0x13 SIMD Floating-Point is raised.\n");           while(1);   sti();}
void system_call(){ cli(); printf("System call.\n");                                         while(1);   sti();}
