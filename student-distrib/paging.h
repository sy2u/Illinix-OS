#ifndef PAGING_H
#define PAGING_H

#include "types.h" // for using standard integer types

// Definitions for page table entries (PTE) and page directory entries (PDE)
#define ENTRY_NUM       1024
#define KB_4            4096

// Assume physical and virtual addresses match for simplicity
#define VRAM_ADDR       0xB8000
#define KERNEL_START    0x400000

/* An paging directory/table descriptor entry */
/* Structure refer to x86_desc.h, Descriptor refer to lecture slide */
typedef union page_desc_t {
    uint32_t val;
    struct {
        uint32_t present    : 1; // lowest bit
        uint32_t read_write : 1;
        uint32_t user_kernel: 1;
        uint32_t reserved   : 2; // PWT & PCD, set to 0
        uint32_t accessed   : 1;
        uint32_t dirty      : 1;
        uint32_t page_size  : 1; // PAT for PTE
        uint32_t global     : 1;
        uint32_t available  : 3;
        uint32_t addr       : 20; // highest bits
    } __attribute__ ((packed));
} page_desc_t;

void paging_init();

#endif // PAGING_H
