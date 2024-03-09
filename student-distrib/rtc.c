#include "rtc.h"

// global variable
uint32_t rtc_counter;

void rtc_init(){
    unsigned char prev;
    // enable irq 8
    outb(REG_B, REG_PORT);  // select reg B, disable NMI
    prev = inb(REG_DATA);   // save current reg B value
    outb(REG_B, REG_PORT);
    outb(prev | MASK_BIT_6, REG_DATA);  // enable 6th bit
    enable_irq(SLAVE_PIC_PORT);
    enable_irq(RTC_IRQ);
}

// prepared for initialization
void rtc_set_freq(uint32_t freq){
    // set RTC to maximum frequency 32768Hz
    unsigned char prev;
    outb(REG_A, REG_PORT);  // select reg A, disable NMI
    prev = inb(REG_DATA);
    outb(REG_A, REG_PORT);	
    // write only our rate to A, rate is the bottom 4 bits
    outb((prev & MASK_BIT_6) | RTC_RATE, REG_DATA); 
    // set custom frequency
    rtc_counter = RTC_MAX_FREQ / freq;
}

void rtc_hdl(){
    // checkpoint 1 test
    test_interrupts();
    // make sure keep receiving interrupts
    outb(REG_C, REG_PORT);  // select reg C
    inb(REG_DATA);          // throw content
    // end of interrupt, enable interrupts
    sti();
    send_eoi(RTC_IRQ);
}
