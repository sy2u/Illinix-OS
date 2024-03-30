# Development Log
**Finished:** Record main file modified and main methods used.  
**In progress:** Keep track of current progress (in green), and record unsolved questions (in red).
## Checkpoint 3
**Disc Note:** First shell in kernel.c (base shell) should be called directly, it doesn't need asm linkage. Base shell can't be halted, remember to check this.
iret pop out 32-bit data -> pushl is needed.
- [ ] **execute**  
[-Multiple file should be supported in pcb, but it's already in filesystem.c. Not sure how to merge them. Also, current file_descriptor_t is not the same as the one in the cp3 document.-]
    - paging.c: add function to set up user page & TLB flush
    - filesystem.c: add get_file_size() to copy user program to 128MB virtual memory space.  
    - syscall.c: Implemented file & ELF check, pid arrangement and paging set up. Functionality not confirmed. Stuck at pcb set up for filesystem related issue above.
- [ ] **halt** 
- [ ] **open** 
- [ ] **close** 
- [ ] **read** 
- [ ] **write** 
## Checkpoint 2
[+Full points in demo! Congrats!+]  
- [x] **RTC Driver**  
[-Potential issue reserved for checkpoint 5: rtc runs too slow, may be caused by qemu emulation speed. Possibly try dynamically assign RTC frequency.-]
- rtc.c: rtc_open(), rtc_close(), rtc_write(), rtc_read()
    - Virtualization Enabled
    - Only support single process
    - Only power of 2 frequency allowed in cp2, comment out one sanity check line in rtc_write() can enable arbitrary frequency RTC
- lib.c: Add set_text_up(), used to print char from the top left of the screen. Wouldn't move cursor.
- test.c: Press key 'r' to proceed RTC test.
    - test_rtc_driver(): Main test function for RTC test. Cover all 4 functions. Use helper function test_rtc_helper().
    - wait(): used to wait for control signal, pause the test program to make prompts readable.
- [x] **Keyboard Handler**  
Make sure term.len not exceeding 128  
Write to keyboard buffer when terminal_read is called. Should input length now not limited. Discarding all inputs after 127.  
- [X] **Terminal Driver**  
Terminal test pushed. Support keyboard buffer up to 128 bytes(including '\n') \
Replace magic number with macros in lib.c  
- [x] **File System**  
- filesystem.c: init_filesys_addr(), read_dentry_by_name(), read_dentry_by_index(), read_data()
- fread(), fwrite(), fopen(), fclose(), dread(), dwrite, dopen(), dclose()
    - enables read data from files and directories
    - allows up to 8 files open at once
    - modifications were made to kernel.c to pass address of file system.
    - fopen and dopen return correct file descriptor indexes.
## Checkpoint 1
[+All required functionality working+]  
[+Full points in demo! Congrats!+]  
- [x] **Init GDT**  
- boot.S: lgdt gdt_desc_ptr  
- x86_desc.c: creat struct gdt_desc_ptr (Limit|BasePtr)
- [x] **Init IDT**  
- idt.c: IDT initialization, exception handlers and system call handler  
    - Descriptor: use Interrupt gate for all entries for simplicity  
    - Exception Handler: didn't use cli(), cause INT gate would disable interrupt  
- asm_linkage.S: assembly linakges for all handlers
    - Macro used for simplicity, interrupt and system call share the same linkage
- lib.c: Enable Exception Blue Screen, set High 4 bit (0x1 for blue) in attribute byte for VGA Text Mode Vedio (refer to mp1 document)  
- [x] **Init PIC**  
- i8259.c: Follow [osdev_8259PIC](https://wiki.osdev.org/8259_PIC)
    - Add master port setting for irq_num>8
    - Add senity check, make sure 0<=irq_num<=15
    - Add slave PIC CAS port check, for first slave PIC port enabled and last slave PIC port disabled
    - Edit EOI format (0x60|irq_port_num)
- [x] **Init RTC**  
- rtc.c: Initialization and handler, test_interrupt used for checkpoint 1
- [x] **Init Keyboard**
- keyboard.c: Initialization and handler, handler currently can handle all characters for checkpoint 1
- [x] **Init Paging**  
- paging.c: Edit PDE and PTE for first 4kB and first 4MB
- setup_paging.S: Setting cr0, cr3, cr4 to enable paging, 4MB page and TLB flash.
## Potential Final Demo Questions
1.  In cp3: Why use 2 lines to flush TLB?
    - Simply touch CR3 would flush TLB
    - CR3 content matters, which is paging information. So to avoid random number, use one line to read CR3 and one line to write to CR3.
