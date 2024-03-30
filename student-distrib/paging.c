#include "paging.h"
#include "setup_paging.h"

/* paging_init
 * Description: Initialize paging and make b8000-b9000, 400000-800000 present
 * Inputs: None
 * Outputs: None
 * Side Effects: Modify paging related registers, cr0, cr3, cr4
 * Return Value: None
 */
void paging_init() {
    int i;

    // Initialize all page directory entries and all first PTE entries
    // Not present, read and write, kernel priority, not accessed, 4kb page
    for (i = 0; i < ENTRY_NUM; i++) { 
        page_directory[i].val = 0;
        page_table_vram[i].val = 0;
        page_table_vram[i].read_write = 1;
        page_directory[i].read_write = 1;  
    }

    // Special case for video memory
    // Calculate the page table entry for video memory by dividing the video memory address by 4096 (size of a page)
    int vram_pte_idx = VRAM_ADDR / FOUR_KB;
    page_table_vram[vram_pte_idx].addr = (VRAM_ADDR >> 12); // write base addr, 12 bits for offset
    page_table_vram[vram_pte_idx].present = 1;

    // Set the first page table to present, writable, 4KB
    page_directory[0].addr = ((uint32_t)page_table_vram >> 12);
    page_directory[0].present = 1;

    // Directly map 4MB to 8MB for kernel, present, 4MB
    page_directory[1].addr = (KERNEL_START >> 12);  // write base addr, 12 bits for offset
    page_directory[1].present = 1;
    page_directory[1].page_size = 1;

    // Load the page directory address into CR3 and enable paging via assembly functions
    enable_paging((uint32_t)page_directory);
}

/* set_user_page
 * Description: Set up new page for new called user program from execute. 4MB each.
 * Outputs: None
 * Side Effects: Modify paging related registers, cr0, cr3, cr4
 * Return Value: None
 */
void set_user_page(uint32_t phys_addr){
    uint32_t pde_idx = PROGRAM_VIRT_ADDR / FOUR_MB;
    page_directory[pde_idx].addr = (phys_addr >> 12);  // write base addr, 12 bits for offset
    page_directory[pde_idx].present = 1;
    page_directory[pde_idx].page_size = 1; // 4MB page
    flush_tlb();
}