/* i8259.c - Functions to interact with the 8259 interrupt controller
 * vim:ts=4 noexpandtab
 */

#include "i8259.h"
#include "lib.h"

/* Interrupt masks to determine which interrupts are enabled and disabled */
uint8_t master_mask; /* IRQs 0-7  */
uint8_t slave_mask;  /* IRQs 8-15 */


/* Initialize the 8259 PIC */
void i8259_init(void) {
    uint8_t a1, a2;

    // store original mask of both PIC
    a1 = inb(MASTER_8259_PORT);
    a2 = inb(SLAVE_8259_PORT);

    // mask out all the interrupts
    outb(ALL_MASK, SLAVE_8259_DATA);
    outb(ALL_MASK, MASTER_8259_DATA);

    // setting master PIC
    outb(ICW1, MASTER_8259_PORT);           // select
    outb(ICW2_MASTER, MASTER_8259_DATA);    // mapping
    outb(ICW3_MASTER, MASTER_8259_DATA);    // set Master/Slave
    outb(ICW4, MASTER_8259_DATA);           // set 8086 mode

    // setting slave PIC
    outb(ICW1, SLAVE_8259_PORT);
    outb(ICW2_SLAVE, SLAVE_8259_DATA);
    outb(ICW3_SLAVE, SLAVE_8259_DATA);
    outb(ICW4, SLAVE_8259_DATA);

    // restore original mask of both PIC
    outb(a1, MASTER_8259_PORT);
    outb(a2, MASTER_8259_PORT);

}

/* Enable (unmask) the specified IRQ */
void enable_irq(uint32_t irq_num) {
    if((irq_num < 0)|(irq_num >= MAX_PORT_NUM)){ return; }
    if (irq_num >= MASTER_PORT_NUM){
        // enable slave PIC connected to port 2
        outb(inb(MASTER_8259_PORT) & (~(1<<SLAVE_PIC_PORT)), MASTER_8259_DATA);
        outb(inb(SLAVE_8259_PORT) & (~(1<<(irq_num - MASTER_PORT_NUM))), SLAVE_8259_DATA);
    } else {
        outb(inb(MASTER_8259_PORT) & (~(1<<(irq_num))), MASTER_8259_DATA);
    }
}

/* Disable (mask) the specified IRQ */
void disable_irq(uint32_t irq_num) {
    if((irq_num < 0)|(irq_num >= MAX_PORT_NUM)){ return; }
    if (irq_num >= MASTER_PORT_NUM){
        // enable slave PIC connected to port 2
        outb(inb(MASTER_8259_PORT) | (1<<SLAVE_PIC_PORT), MASTER_8259_DATA);
        outb(inb(SLAVE_8259_PORT) | (1<<(irq_num - MASTER_PORT_NUM)), SLAVE_8259_DATA);
    } else {
        outb(inb(MASTER_8259_PORT) | (1<<(irq_num)), MASTER_8259_DATA);
    }
}

/* Send end-of-interrupt signal for the specified IRQ */
void send_eoi(uint32_t irq_num) {
    if((irq_num < 0)|(irq_num >= MAX_PORT_NUM)){ return; }
    if (irq_num >= MASTER_PORT_NUM){
        outb((EOI|SLAVE_PIC_PORT), MASTER_8259_PORT);
        outb((EOI|(irq_num-MASTER_PORT_NUM)), SLAVE_8259_PORT);
    } else {
        outb((EOI|irq_num), MASTER_8259_PORT);
    }
}
