#ifndef TESTS_H
#define TESTS_H

// test launcher
void launch_tests();
void test_accessible_memory();
void test_inaccessible_memory();

#define NUM_ROWS    25
#define NUM_COLS    80
#define VIDEO       0xB8000

#endif /* TESTS_H */
