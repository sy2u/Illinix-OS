#include "idt.h"
#include "types.h"



/**
 * @brief init_idt_desc -- helper function to fill in datatype "idt_desc_t"
 * 
 * @param seg_selector  uint16 -- fills in seg selector section of idt desc
 * @param gate_type     uchar4 -- fills in the gate type of idt desc
 * @param dpl           uint32 -- fills in the 2 bits of dpl
 * @param present       uint32 -- fills in the 1 bit of present
 * 
 * @param idt_desc_struct idt_desc_t struct to be changed by function
 * @return none, idt_desc_struct is the one changed
 */
void init_idt_desc(uint16_t seg_selector, unsigned char gate_type, uint32_t dpl, uint32_t present, idt_desc_t* idt_desc_struct ){
    idt_desc_struct->
}
