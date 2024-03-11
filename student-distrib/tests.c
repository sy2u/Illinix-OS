#include "tests.h"
#include "x86_desc.h"
#include "lib.h"
#include "rtc.h"
#include "paging.h"

#define PASS 1
#define FAIL 0

/* format these macros as you see fit */
#define TEST_HEADER 	\
	printf("[TEST %s] Running %s at %s:%d\n", __FUNCTION__, __FUNCTION__, __FILE__, __LINE__)
#define TEST_OUTPUT(name, result)	\
	printf("[TEST %s] Result = %s\n", name, (result) ? "PASS" : "FAIL");

static inline void assertion_failure(){
	/* Use exception #15 for assertions, otherwise
	   reserved by Intel */
	asm volatile("int $15");
}

/* Checkpoint 1 tests */

/* IDT Test - Example
 * 
 * Asserts that first 10 IDT entries are not NULL
 * Inputs: None
 * Outputs: PASS/FAIL
 * Side Effects: None
 * Coverage: Load IDT, IDT definition
 * Files: x86_desc.h/S
 */
int idt_test(){
	TEST_HEADER;

	int i;
	int result = PASS;
	for (i = 0; i < 10; ++i){
		if ((idt[i].offset_15_00 == NULL) && 
			(idt[i].offset_31_16 == NULL)){
			assertion_failure();
			result = FAIL;
		}
	}

	return result;
}

// add more tests here
void test_div_err() {
	int a = 0, b = 1;
	b= b/a;
}
void test_syscall(){ asm volatile("int $0x80"); }

void test_accessible_memory() {
    // Example: Reading from an address within the first 4MB that is present
    uint32_t* video_memory = (uint32_t*)0xB8000; // Common video memory address
    *video_memory = 0xFFFFFFFF; // Attempt to write to video memory

    // Example: Reading from an address within the 4MB to 8MB range
    uint32_t* mapped_memory = (uint32_t*)0x401000; // Just beyond 4MB
    *mapped_memory = 0x12345678; // Attempt to write

    printf("Accessible memory test passed (this message shows only if no fault occurred).\n");
}

void test_inaccessible_memory() {
    uint32_t* invalid_memory = (uint32_t*)0x80000000; // Address outside mapped regions

    // The following line is expected to cause a fault if paging works correctly.
    // In an OS kernel, you'd catch the fault and report success from the handler.
    uint32_t value = *invalid_memory;

    printf("Inaccessible memory test failed (this message should not be reachable).\n");
}


/* Checkpoint 2 tests */
/* Checkpoint 3 tests */
/* Checkpoint 4 tests */
/* Checkpoint 5 tests */


/* Test suite entry point */
void launch_tests(){
	// TEST_OUTPUT("idt_test", idt_test());
	// launch your tests here
	// test_div_err();
	// test_interrupts();
	// test_syscall();
	paging_init();
	test_inaccessible_memory();
}
