// #include <stdio.h>      //this line is causing a compilation error

#include "filesystem.h" 

//create a filescope variables
// get address start
uint32_t addr_start;
uint32_t addr_end;

//bootblock pointer
// bootBlock *boot_ptr;
bootBlock_t* boot_ptr;

inode_t inodes[]; // Inodes storage
file_descriptor_t file_table[8]; // Open file table for a process

// Define the file_operations struct for a regular file
file_operations_t reg_file_ops = {
    .open = fopen,
    .read = fread,
    .write = fwrite,
    .close = fclose,
};

/* init_filesys_addr
 * Description: inits the file system by saving addresses
 * Inputs: start_addr: the address of the start of the file system link
 *          end_addr: the address of the end of the file system link
 * Outputs: None
 * Side Effects: None
 * Return Value: None
 */     
void init_filesys_addr(uint32_t start_addr, uint32_t end_addr){
    addr_start = start_addr;
    addr_end = end_addr;        //currently the difference is 124 blocks
    // printf("address: 0x%#x\n", (unsigned int)addr_start);
    printf("difference %d", end_addr-start_addr);

    boot_ptr = (bootBlock_t*)addr_start;

    // init inode data
    // to get the inodes dont even add them to a data structure
    // just increment the addr_start by the wanted amount 
    // int i = 0;  //for gdb usage to print boot_ptr, comment out when not needed
}

// Finds a directory entry by filename. Returns 0 on success, -1 on failure.
int32_t read_dentry_by_name(const uint8_t* fname, dentry_t* dentry) {
    int i;
    for (i = 0; i < MAX_INODES; i++) {
        if (memcmp(boot_ptr->dentries[i].file_name, fname, 32) == 0) {
            *dentry = boot_ptr->dentries[i];
            return 0;
        }
    }
    return -1; // File not found
}

// Finds a directory entry by index. Returns 0 on success, -1 on failure.
int32_t read_dentry_by_index(uint32_t index, dentry_t* dentry) {
    if (index < MAX_INODES) {
        *dentry = boot_ptr->dentries[index];
        return 0;
    }
    return -1; // Index out of bounds
}

// Reads data from a file's inode into a buffer. Returns number of bytes read, or -1 on failure.
int32_t read_data(uint32_t inode, uint32_t offset, uint8_t* buf, uint32_t length) {
    if (inode >= MAX_INODES) {
        return -1; // Invalid inode number
    }
    inode_t file_inode = inodes[inode];

    uint32_t block_num = offset / 4096; // 4kB blocks
    if (block_num >= MAX_FILE_BLOCKS) {
        return -1; // Offset out of file bounds
    }

    uint8_t block_data[4096];
    get_block(file_inode.data_blocks[block_num], block_data);
    uint32_t read_length = length;
    if (offset + length > file_inode.file_size) {
        read_length = file_inode.file_size - offset; // Adjust to read only up to EOF
    }

    memcpy(buf, block_data + (offset % 4096), read_length);
    return read_length;
}

int32_t fread(int32_t fd, void* buf, int32_t nbytes) {
    // if (fd < 0 || fd >= MAX_OPEN_FILES) {
    //     return -1; // Invalid file descriptor
    // }
    // file_descriptor_t file = file_table[fd];
    // int32_t bytes_read = read_data(file.inode, file.file_position, buf, nbytes);
    // if (bytes_read > 0) {
    //     file_table[fd].file_position += bytes_read; // Update file position
    // }
    // return bytes_read;
    return 0;
}

int32_t fwrite(int32_t fd, const void* buf, int32_t nbytes) {
    return -1;
}

int32_t fopen(const uint8_t* filename) {
    // int i;
    // for (i = 2; i < MAX_OPEN_FILES; i++) {
    //     if (file_table[i].flags == 0) { // Assuming flag 0 means unused
    //         dentry_t dentry;
    //         if (read_dentry_by_name(filename, &dentry) == 0) {
    //             file_table[i].inode = dentry.inode_num;
    //             file_table[i].file_position = 0;
    //             file_table[i].flags = 1; // Mark as in-use
    //             file_table[i].f_ops = &regular_file_ops; // Assuming this is defined elsewhere
    //             return 0;
    //         }
    //         return -1; // File not found
    //     }
    // }
    // return -1; // No available file descriptor
    return 0;
}

int32_t fclose(int32_t fd) {
    // if (fd < 0 || fd >= MAX_OPEN_FILES) return -1; // Invalid file descriptor
    // file_descriptor_t* fd_struct = &file_table[fd];
    
    // if (!(fd_struct->flags & FD_IN_USE)) return -1; // File descriptor not in use
    
    // // Undo whatever was done in fopen, mark the file descriptor as free, etc.
    // fd_struct->flags &= ~FD_IN_USE; // Clear the in-use flag
    
    // return 0;
    return 0;
}

// directory read write open close
int32_t dread (dentry_t dentry, void* buf, int32_t nbytes){
    return 0;
}
int32_t dwrite (dentry_t dentry, const void* buf, int32_t nbytes){
    return -1;
}
int32_t dopen (dentry_t* dentry){
    return 0;
}
int32_t dclose (int32_t fd){
    return 0;
}

