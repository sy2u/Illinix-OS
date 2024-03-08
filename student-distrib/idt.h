#include "x86_desc.h"
#include "types.h"
#include "lib.h"

#define NUM_EXC     0x14
#define NUM_INT     0x20
#define NUM_SYS     0x01
#define INT_BASE    0x20
#define SYS_BASE    0x80

/* idt initialization */
void init_idt();
// /* hepler function for idt gate descriptors*/
// void init_idt_desc(uint16_t seg_selector, unsigned char gate_type, uint32_t dpl, uint32_t present, idt_desc_t* idt_desc_struct);

/* define various idt functions*/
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
