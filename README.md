# Development Log
**Finished:** Record main file modified and main methods used.  
**In progress:** Keep track of current progress (in green), and record unsolved questions (in red).
## Checkpoint 1
- [x] **Init GDT**  
boot.S: lgdt gdt_desc_ptr  
x86_desc.c: creat struct gdt_desc_ptr (Limit|BasePtr)
- [x] **Init IDT**  
[Assembly Linkage written, all handlers written, only divide by 0 tested though]  
Descriptor: use Interrupt gate for all entries for simplicity  
Exception Handler: didn't use cli(), cause INT gate would  disable 
- [ ] **Init PIC**  
[+Should work, waiting for finishing IDT to test+]  
i8259.c: Follow [osdev_8259PIC](https://wiki.osdev.org/8259_PIC)
[-Enable Master Port 2 in init or in RTC init?-]
- [ ] **INIT RTC**
