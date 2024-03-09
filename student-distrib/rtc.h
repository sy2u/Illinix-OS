#ifndef _RTC_H
#define _RTC_H

#include "lib.h"
#include "i8259.h"

/* RTC Handler in IDT */
extern void rtc_hdl();
/* Initialize RTC */
extern void rtc_init();
/* Set Frequency */
extern void rtc_set_freq(uint32_t freq);

/* Control Registers and Ports */
#define REG_A           0x8A
#define REG_B           0x8B
#define REG_C           0x0C
#define REG_PORT        0x70
#define REG_DATA        0x71
#define MASK_BIT_6      0x40
#define MAST_LOW_4      0xF0
#define RTC_IRQ         0x08
#define RTC_RATE        0x01    // set to maximum for virtualization
#define RTC_MAX_FREQ    32768

#endif /* _RTC_H */
