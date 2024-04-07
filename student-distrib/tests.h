#ifndef TESTS_H
#define TESTS_H

#include "x86_desc.h"
#include "lib.h"
#include "rtc.h"
#include "paging.h"
#include "filesystem.h"
#include "terminal.h"
#include "syscall.h"

// test launcher
void launch_tests();
void test_accessible_memory();
void test_inaccessible_memory();

#endif /* TESTS_H */
