#include "filesystem.h" 

// Define the file_operations struct for a regular file
file_operations_t reg_file_ops = {
    .open = fopen,
    .read = fread,
    .write = fwrite,
    .close = fclose,
};

int32_t read_dentry_by_name (const uint8_t* fname, dentry_t* dentry){
    return 0;
}
int32_t read_dentry_by_index (uint32_t index, dentry_t* dentry){
    return 0;
}
int32_t read_data (uint32_t inode, uint32_t offset, uint8_t* buf, uint32_t length){
    return 0;
}

// file read write open close
int32_t fread (int32_t fd, void* buf, int32_t nbytes){
    return 0;
}
int32_t fwrite (int32_t fd, const void* buf, int32_t nbytes){
    return -1;
}
int32_t fopen (const uint8_t* filename){
    return 0;
}
int32_t fclose (int32_t fd){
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