# Development Log
**Finished:** Record main file modified and main methods used.  
**In progress:** Keep track of current progress (in green), and record unsolved questions (in red).
## Checkpoint 1
- [x] **Init GDT**  
- boot.S: lgdt gdt_desc_ptr  
- x86_desc.c: creat struct gdt_desc_ptr (Limit|BasePtr)
- [ ] **Init IDT**  
[+Assembly Linkage written, all handlers written, only divide by 0 tested though+]  
- Descriptor: use Interrupt gate for all entries for simplicity  
- Exception Handler: didn't use cli(), cause INT gate would  disable interrupt  
- Blue Screen: lib.c: set High 4 bit (0x1 for blue) in attribute byte for VGA Text Mode Vedio (refer to mp1 document).
- [ ] **Init PIC**  
[+Not sure if this can work, rtc not working+]  
- i8259.c: Follow [osdev_8259PIC](https://wiki.osdev.org/8259_PIC)
    - Add master port setting for irq_num > 8
    - Add senity check (make sure 0<=irq_num<=15)
    - Edit EOI format (0x60|irq_port_num)
- [ ] **Init RTC**

