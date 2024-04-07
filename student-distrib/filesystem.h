#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include "types.h"
#include "lib.h"


#define MAX_DESCS      8
#define MAX_FILE_BLOCKS     1023
#define LEN_BLOCK           4096
#define MAX_DENTRIES        63
#define FILE_NAME_LENGTH    32

// Represents a specific file
typedef struct {
    uint32_t file_size; // File size in bytes
    uint32_t data_blocks[MAX_FILE_BLOCKS]; // Array of data block numbers (4kB per block, adjust size as necessary)
} inode_t;

typedef struct {
    uint8_t data[LEN_BLOCK];
} data_t;

// Represents a directory entry, a single component of a path
typedef struct {
    uint8_t file_name[32]; // File name (up to 32 characters, zero-padded)
    uint32_t file_type; // File type (0: RTC, 1: Directory, 2: Regular file)    
    uint32_t inode_num; // Inode number (meaningful for regular files)
    uint8_t reserved[24]; //reserved bits
} dentry_t;

// File operations jump table
typedef struct file_operations {
    int32_t (*open)(const uint8_t*);
    int32_t (*read)(int32_t, void*, int32_t);
    int32_t (*write)(int32_t, const void*, int32_t);
    int32_t (*close)(int32_t);
} file_operations_t;

// Represents an open file as associated with a process
typedef struct {
    file_operations_t* f_ops; // Pointer to the file operations jump table
    uint32_t inode; // Inode number for this file (0 for directories and RTC)
    uint32_t file_position; // Current read position in the file
    int8_t usage_flag; // -1 unalloc, 0 not in use, 1 in use
    int8_t file_type_flag; // 0 file, 1 dir, 2 rtc
    int8_t reserved_flags[2];  //reserved, change as needed
} file_descriptor_t;

file_descriptor_t file_desc_table[MAX_DESCS]; // Open file table for a process

typedef struct {
    uint32_t num_entries;
    uint32_t num_inodes;
    uint32_t num_data_block;
    uint8_t reserved[52];
    dentry_t dentries[MAX_DENTRIES];
} bootBlock_t;

void init_filesys_addr(uint32_t start_addr,uint32_t addr_end);

int32_t read_dentry_by_name (const uint8_t* fname, dentry_t* dentry);
int32_t read_dentry_by_index (uint32_t index, dentry_t* dentry);
int32_t read_data (uint32_t inode, uint32_t offset, uint8_t* buf, uint32_t length);

// reads nbytes bytes of data from file into buf, uses read_data
int32_t fread (int32_t fd, void* buf, int32_t nbytes);
// do nothing, return -1
int32_t fwrite (int32_t fd, const void* buf, int32_t nbytes);
// initialize temporary structures, uses read_dentry_by_name, return 0
int32_t fopen (const uint8_t* filename);
// undo fopen, return 0
int32_t fclose (int32_t fd);

// read files filename by filename, including ".", uses read_dentry_by_index
int32_t dread (int32_t fd, void* buf, int32_t nbytes);
// do nothing, return -1
int32_t dwrite (int32_t fd, const void* buf, int32_t nbytes);
// opens a directory file, return 0
int32_t dopen (const uint8_t* filename);
// probably does nothing, return 0
int32_t dclose (int32_t fd);

// helper function for system call
int32_t get_file_size(int32_t inode);

#endif // FILESYSTEM_H
