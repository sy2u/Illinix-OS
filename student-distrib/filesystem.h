#include "types.h"

struct super_block{
    struct dentry   *s_root;
}

struct dentry_t{
    uint8_t file_name[4];
    uint
} dentry_t;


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