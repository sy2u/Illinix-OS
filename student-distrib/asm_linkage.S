/* store error codes */
#define DIVIDE_ERROR_CODE       0
#define INTEL_RESERVE_CODE      1
#define NMI_INTERUPT_CODE       2
#define BREAKPOINT_CODE         3
#define OVERFLOW_CODE           4
#define BOUND_RANGE_CODE        5
#define INVALID_OPCODE_CODE     6
#define DEVICE_NA_CODE          7
#define DOUBLE_FAULT_CODE       8
#define COPROCESSOR_CODE        9
#define INVAILD_TSS_CODE        10
#define SEGMENT_NA_CODE         11
#define SEGMENT_FAULT_CODE      12
#define GENERAL_PROTECT_CODE    13
#define PAGE_FAULT_CODE         14
#define INTEL_RESERVE2_CODE     15
#define FPU_FP_ERROR_CODE       16
#define ALIGNMENT_ERROR_CODE    17
#define MACHINE_ERROR_CODE      18
#define SIMD_FP_ERROR_CODE      19

/* write a macro to handle all the exceptions*/
/*   copy the template from ece391syscall.S */

#define exception_link(function_name, vector) \
    .GLOBL function_name                    ;\
    function_name:                          ;\
        PUSHAL                              ;\
        PUSHFL                              ;\
        PUSHL $vector                       ;\
        CALL exception_handler              ;\
        ADDL $4, %esp                       ;\
        POPFL                               ;\
        POPAL                               ;\
        IRET                                


;/* exception call wrappers */
exception_link(divide_error, DIVIDE_ERROR_CODE);
exception_link(intel_reserved, INTEL_RESERVE_CODE);
exception_link(nmi_int, NMI_INTERUPT_CODE);
exception_link(breakpoint, BREAKPOINT_CODE);
exception_link(overflow, OVERFLOW_CODE);
exception_link(bound_range, BOUND_RANGE_CODE);
exception_link(inval_opcode, INVALID_OPCODE_CODE);
exception_link(device_na, DEVICE_NA_CODE);
exception_link(double_fault, DOUBLE_FAULT_CODE);
exception_link(coprocessor, COPROCESSOR_CODE);
exception_link(inval_tss, INVAILD_TSS_CODE);
exception_link(segment_na, SEGMENT_NA_CODE);
exception_link(segment_fault, SEGMENT_FAULT_CODE);
exception_link(general_protect, GENERAL_PROTECT_CODE);
exception_link(page_fault, PAGE_FAULT_CODE);
exception_link(intel_reserved_2, INTEL_RESERVE2_CODE);
exception_link(FPU_FP, FPU_FP_ERROR_CODE);
exception_link(alignment, ALIGNMENT_ERROR_CODE);
exception_link(machine, MACHINE_ERROR_CODE);
exception_link(SIMD_FP, SIMD_FP_ERROR_CODE);



/* Interrupt Handler and System Call Handler */
#define int_sys_link(function_name, handler) \
    .GLOBL function_name                    ;\
    function_name:                          ;\
        PUSHAL                              ;\
        PUSHFL                              ;\
        CALL handler                        ;\
        POPFL                               ;\
        POPAL                               ;\
        IRET                                

/* interrupt call wrappers */
int_sys_link(rtc_lnk, rtc_hdl);
int_sys_link(sys_lnk, syscall_hdl);
int_sys_link(kb_lnk, keyboard_handler);
