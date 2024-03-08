<<<<<<< HEAD
#include "x86_desc.h"

void init_idt();

void exc_0x00();
void exc_0x01();
void exc_0x02();
void exc_0x03();
void exc_0x04();
void exc_0x05();
void exc_0x06();
void exc_0x07();
void exc_0x08();
void exc_0x09();
void exc_0x0A();
void exc_0x0B();
void exc_0x0C();
void exc_0x0D();
void exc_0x0E();
void exc_0x0F();
void exc_0x10();
void exc_0x11();
void exc_0x12();
void exc_0x13();

void system_call();
=======
/* define various idt functions*/

#include "types.h"
#include "x86_desc.h"

/* Segment selector values */
#define KERNEL_CS   0x0010
#define KERNEL_DS   0x0018
#define USER_CS     0x0023
#define USER_DS     0x002B
#define KERNEL_TSS  0x0030
#define KERNEL_LDT  0x0038

/* Size of the task state segment (TSS) */
#define TSS_SIZE    104

/* Number of vectors in the interrupt descriptor table (IDT) */
#define NUM_VEC     256


/*typedef union idt_desc_t {
    uint32_t val[2];
    struct {
        uint16_t offset_15_00;  //blank
        uint16_t seg_selector;
        uint8_t  reserved4;     //blank
        uint32_t reserved3 : 1; //gate 4th bit
        uint32_t reserved2 : 1; //gate 3rd bit
        uint32_t reserved1 : 1; //gate 2nd bit
        uint32_t size      : 1; //gate 1st bit
        uint32_t reserved0 : 1; // set to 0
        uint32_t dpl       : 2; //dpl 2 bits
        uint32_t present   : 1; // present 1 bit
        uint16_t offset_31_16; //blank
    } __attribute__ ((packed));
} idt_desc_t;*/

/* this function writes the idt gate descriptors*/
void init_idt_desc(uint16_t seg_selector, unsigned char gate_type, uint32_t dpl, uint32_t present, idt_desc_t* idt_desc_struct);

/* init idt*/
void init_idt();

>>>>>>> 02f207d6393f38e3a1cd9d5f958f07b1ff79d416
