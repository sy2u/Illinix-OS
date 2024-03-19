#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "i8259.h"
#include "x86_desc.h"
#include "types.h"
#include "lib.h"
#include "asm_linkage.h"
#include "rtc.h"

#define BKS         (0x08)
#define TAB         (0x09)
#define LEFT_CTRL   (0x1D)
#define LEFT_SHIFT  (0x2A)
#define RIGHT_SHIFT (0x36)
#define CAPS        (0x3A)
#define KB_IRQ      (0x01)
#define PS2_DATA    (0x60)
#define NUM_SCAN    58

extern void keyboard_init(void);

extern void keyboard_handler(void);

#endif
