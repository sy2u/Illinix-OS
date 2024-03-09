#ifndef _IDT_H
#define _IDT_H

#include "x86_desc.h"
#include "types.h"
#include "lib.h"
#include "rtc.h"

#define NUM_EXC     0x14
#define NUM_INT     0x20
#define NUM_SYS     0x01
#define INT_BASE    0x20
#define SYS_BASE    0x80

/* idt initialization */
void init_idt();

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

#endif /* _IDT_H */