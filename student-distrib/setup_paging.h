#ifndef SETUP_PAGING_H
#define SETUP_PAGING_H

// Define any necessary constants that both C and assembly files need.
// For example, the base address of the page directory.
#define PAGE_DIRECTORY_BASE_ADDR 0x1000

#ifdef __cplusplus
extern "C" {
#endif

// Declare functions implemented in assembly so that C files can call them.
extern void enable_paging(uint32_t);
extern void flush_tlb();

#ifdef __cplusplus
}
#endif

#endif // SETUP_PAGING_H
