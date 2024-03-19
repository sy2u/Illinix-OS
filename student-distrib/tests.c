#include "tests.h"
#include "x86_desc.h"
#include "lib.h"
#include "rtc.h"
#include "paging.h"

#define INT_MAX 2147483647
#define INT_MIN	-2147483648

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

//test div by 0
void test_div_err() {	//works
	int a = 0, b = 1;
	b= b/a;

	printf("Divide by 0 test passed (this message shows only if no fault detected). \n");
}

void test_bound_range_err(){
	asm volatile("int $0x04"); // just test going to exception

	printf("bound range test passed (this message shows only if no fault detected). \n");
}

void test_page_fault_err(){	//works
	int testing[10];
	int i;
	int test;
	while(1){		// this loop forces this table to go past what is present in physical memory
		test = testing[i];
		i++;
	}

	printf("page fault test passed (this message shows only if no fault detected). \n");
}

void general_protection_err(){	//testing page fault
	asm volatile("int $0x0D"); // just test going to exception

	printf("general protection test passed (this message shows only if no fault detected). \n");
}


void test_inval_opcode_err() {	//works 
	asm volatile("mov %cr7, %eax");		//recommended way to test invalid opcode https://wiki.osdev.org/Double_Fault#Exceptions 
	printf("test invalid opcode passed (this message shows only if no fault detected). \n");
}

void test_stack_seg_err() { //doesnt work
	asm volatile("int $0x0C"); // just test going to exception

	printf("test stack segment passed (this message shows only if no fault detected). \n");
}


void test_syscall(){ asm volatile("int $0x80"); }

void test_accessible_memory() {
    uint32_t* video_memory = (uint32_t*)0xB8000; // Common video memory address
    *video_memory = 0xFFFFFFFF; // Attempt to write to video memory

    uint32_t* mapped_memory = (uint32_t*)0x401000; // Just beyond 4MB
    *mapped_memory = 0x12345678; // Attempt to write

    printf("Accessible memory test passed (this message shows only if no fault occurred).\n");
}

void test_inaccessible_memory() {
    uint32_t* invalid_memory = (uint32_t*)0x80000000; // Address outside mapped regions

	// page fault expected
    uint32_t value = *invalid_memory;
	printf("%d", value);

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
	// test_bound_range_err();
	// test_page_fault_err();
	// general_protection_err();
	test_inval_opcode_err();
	// test_stack_seg_err();
	// test_interrupts();
	// test_syscall();
	// paging_init();
	// test_inaccessible_memory();
}
