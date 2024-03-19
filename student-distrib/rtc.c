/* rtc.c - Functions to interact with the real timing clock */
#include "rtc.h"

// global variable
uint32_t rtc_counter;
int flag;

/* rtc_init
 * Description: Initialize RTC, enable IRQ8 and enable PIC port
 * Inputs: None
 * Outputs: None
 * Side Effects: Modify RTC registers, PIC mask Register
 * Return Value: None
 */
void rtc_init(){
    unsigned char prev;
    // enable irq 8
    flag = 0;
    outb(REG_B, REG_PORT);  // select reg B, disable NMI
    prev = inb(REG_DATA);   // save current reg B value
    outb(REG_B, REG_PORT);
    outb(prev | MASK_BIT_6, REG_DATA);  // enable 6th bit
    // set frequency
    outb(REG_A, REG_PORT);  // select reg A, disable NMI
    prev = inb(REG_DATA);
    outb(REG_A, REG_PORT);	
    // write only our rate to A, rate is the bottom 4 bits
    outb((prev & MAST_LOW_4) | 0x0F, REG_DATA); 
    // enable pic ports
    enable_irq(RTC_IRQ);
}

/* rtc_set_freq
 * Description: Set rtc to highest frequency, output custom frequency interrupt
 *              prepared for later virtualization, unused in checkpoint 1
 * Inputs: frequency
 * Outputs: RTC interrupt
 * Side Effects: 
 * Return Value: None
 */
void rtc_set_freq(uint32_t freq){
    // set RTC to maximum frequency 32768Hz
    unsigned char prev;
    outb(REG_A, REG_PORT);  // select reg A, disable NMI
    prev = inb(REG_DATA);
    outb(REG_A, REG_PORT);	
    // write only our rate to A, rate is the bottom 4 bits
    outb((prev & MAST_LOW_4) | RTC_RATE, REG_DATA); 
    // set custom frequency, prepared for virtualization
    rtc_counter = RTC_MAX_FREQ / freq;
}

/* rtc_hdl
 * Description: RTC handler, to be wrapped in linkage and inserted in IDT
 * Inputs: None
 * Outputs: Screen flash with random chars
 * Side Effects: Writing VRAM
 * Return Value: None
 */
void rtc_hdl(){
    // checkpoint 1 test
    if(flag){test_interrupts();}
    // make sure keep receiving interrupts
    outb(REG_C, REG_PORT);  // select reg C
    inb(REG_DATA);          // throw content
    // end of interrupt, enable interrupts
    send_eoi(RTC_IRQ);
    sti();
}
