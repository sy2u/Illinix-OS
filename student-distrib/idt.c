#include "idt.h"

//storing the reasoning strings
static char *exceptions[] = {
        "Exception 0x00 Divide Error is raised.",
        "Exception 0x01 Intel Reserved is raised.",
        "Exception 0x02 NMI Interrupt is raised.",
        "Exception 0x03 Breakpoint is raised.",
        "Exception 0x04 Overflow is raised.",
        "Exception 0x05 BOUND Range Exceeded is raised.",
        "Exception 0x06 Invalid Opcode is raised.",
        "Exception 0x07 Device Not Available is raised.",
        "Exception 0x08 Double Fault is raised.",
        "Exception 0x09 Coprocessor Segment Overrun is raised.",
        "Exception 0x0A Invalid TSS is raised.",
        "Exception 0x0B Segment Not Present is raised.",
        "Exception 0x0C Stack-Segment Fault is raised.",
        "Exception 0x0D General Protection is raised.",
        "Exception 0x0E Page Fault is raised.",
        "Exception 0x0F Intel Reserved is raised.",
        "Exception 0x10 x87 FPU Floating-Point Error is raised.",
        "Exception 0x11 Alignment Check is raised.",
        "Exception 0x12 Machine Check is raised.",
        "Exception 0x13 SIMD Floating-Point is raised."
};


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
        idt[i].size = 1;
        idt[i].reserved1 = 1;
        idt[i].reserved2 = 1;
        idt[i].reserved3 = 0;
        idt[i].seg_selector = KERNEL_CS;
    }
    // init interrupts
    for(i = 0; i < NUM_INT; i++){
        idt[INT_BASE + i].dpl = 0;
        idt[INT_BASE + i].present = 1;
        idt[INT_BASE + i].size = 1;
        idt[INT_BASE + i].reserved1 = 1;
        idt[INT_BASE + i].reserved2 = 1;
        idt[INT_BASE + i].reserved3 = 0;
        idt[INT_BASE + i].seg_selector = KERNEL_CS;
    }
    // init system call
    for(i = 0; i < NUM_SYS; i++){
        idt[SYS_BASE + i].dpl = 3;
        idt[SYS_BASE + i].present = 1;
        idt[SYS_BASE + i].size = 1;
        idt[SYS_BASE + i].reserved1 = 1;
        idt[SYS_BASE + i].reserved2 = 1;
        idt[SYS_BASE + i].reserved3 = 0;
        idt[SYS_BASE + i].seg_selector = KERNEL_CS;
    }
    
    // set exception handlers
    SET_IDT_ENTRY(idt[0], divide_error);
    SET_IDT_ENTRY(idt[1], intel_reserved);
    SET_IDT_ENTRY(idt[2], nmi_int);
    SET_IDT_ENTRY(idt[3], breakpoint);
    SET_IDT_ENTRY(idt[4], overflow);
    SET_IDT_ENTRY(idt[5], bound_range);
    SET_IDT_ENTRY(idt[6], inval_opcode);
    SET_IDT_ENTRY(idt[7], device_na);
    SET_IDT_ENTRY(idt[8], double_fault);
    SET_IDT_ENTRY(idt[9], coprocessor);
    SET_IDT_ENTRY(idt[10], inval_tss);
    SET_IDT_ENTRY(idt[11], segment_na);
    SET_IDT_ENTRY(idt[12], segment_fault);
    SET_IDT_ENTRY(idt[13], general_protect);
    SET_IDT_ENTRY(idt[14], page_fault);
    SET_IDT_ENTRY(idt[15], intel_reserved_2);
    SET_IDT_ENTRY(idt[16], FPU_FP);
    SET_IDT_ENTRY(idt[17], alignment);
    SET_IDT_ENTRY(idt[18], machine);
    SET_IDT_ENTRY(idt[19], SIMD_FP);
    SET_IDT_ENTRY(idt[0x80], system_call);
    SET_IDT_ENTRY(idt[0x28], rtc_lnk);
}

void system_call(){  printf("System call.\n"); while(1);}

/** exception_handler
 * @brief 
*/
void exception_handler(uint32_t index, uint32_t EFLAG, struct x86_registers regs){
    blue();    //clear the screen
    clear();
    printf("\n\n\n\n"); //adding spacing to make it appear at the top
    printf("u died skill issue\n");
    printf("reasoning: %s", exceptions[index]);
    printf("\nprinting out regs\n");
    printf("EAX: %u\n", regs.eax);
    printf("EBX: %u\n", regs.ebx);
    printf("ECX: %u\n", regs.ecx);
    printf("EDX: %u\n", regs.edx);
    printf("ESI: %u\n", regs.esi);
    printf("EDI: %u\n", regs.edi);
    printf("EBP: %u\n", regs.ebp);
    printf("ESP: %u\n", regs.esp);
    printf("\nprinting out EFLAGS\n");
    printf("EFLAGS: %u", EFLAG);
    while(1);
}
