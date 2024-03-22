#include "types.h"

#define MAX_OPEN_FILES      8
#define MAX_FILE_BLOCKS     1023
#define MAX_INODES          63

// Represents file system
struct superblock {
    char filesystem_type[64]; // Type of filesystem (e.g., ext4, NTFS)
    unsigned long total_inodes; // Total number of inodes
    unsigned long total_blocks; // Total number of blocks
    unsigned long free_blocks; // Number of free blocks
    unsigned long free_inodes; // Number of free inodes
};

// Represents a specific file
typedef struct {
    uint32_t file_size; // File size in bytes
    uint32_t data_blocks[1024]; // Array of data block numbers (4kB per block, adjust size as necessary)
} inode_t;

// Represents a directory entry, a single component of a path
typedef struct {
    char file_name[32]; // File name (up to 32 characters, zero-padded)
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
    uint32_t flags; // Flags for marking file descriptor as in-use, etc.
} file_descriptor_t;

typedef struct {
    uint32_t num_entries;
    uint32_t num_inodes;
    uint32_t num_data_block;
    uint8_t reserved[52];
    dentry_t dentries[63];
} bootBlock_t;

void save_filesys_addr(uint32_t start_addr);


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
int32_t dread (dentry_t dentry, void* buf, int32_t nbytes);
// do nothing, return -1
int32_t dwrite (dentry_t dentry, const void* buf, int32_t nbytes);
// opens a directory file, return 0
int32_t dopen (dentry_t* dentry);
// probably does nothing, return 0
int32_t dclose (int32_t fd);