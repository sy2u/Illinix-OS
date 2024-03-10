# Development Log
**Finished:** Record main file modified and main methods used.  
**In progress:** Keep track of current progress (in green), and record unsolved questions (in red).
## Checkpoint 1
- [x] **Init GDT**  
- boot.S: lgdt gdt_desc_ptr  
- x86_desc.c: creat struct gdt_desc_ptr (Limit|BasePtr)
- [ ] **Init IDT**  
[+only divide by 0 tested, more tests need to be added+]  
- idt.c: IDT initialization, exception handlers and system call handler  
    - Descriptor: use Interrupt gate for all entries for simplicity  
    - Exception Handler: didn't use cli(), cause INT gate would disable interrupt  
- asm_linkage.S: assembly linakges for all handlers
    - Macro used for simplicity, interrupt and system call share the same linkage
- lib.c: Enable Exception Blue Screen, set High 4 bit (0x1 for blue) in attribute byte for VGA Text Mode Vedio (refer to mp1 document)  
- [ ] **Init PIC**  
[-0x0D exception show up again. Have no idea why.-]
- i8259.c: Follow [osdev_8259PIC](https://wiki.osdev.org/8259_PIC)
    - Add master port setting for irq_num>8
    - Add senity check, make sure 0<=irq_num<=15
    - Add slave PIC CAS port check, for first slave PIC port enabled and last slave PIC port disabled
    - Edit EOI format (0x60|irq_port_num)
- [x] **Init RTC**  
- rtc.c: Initialization and handler, test_interrupt used for checkpoint 1
- [ ] **Init Keyboard**
- [x] **Init Paging**  
[+Paging is working, confirmed by info mem in qemu console+]
- paging.c: Edit PDE and PTE for first 4kB and first 4MB
- setup_paging.S: Setting cr0, cr3, cr4 to enable paging, 4MB page and TLB flash.
