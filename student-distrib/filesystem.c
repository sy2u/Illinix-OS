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
dentry_t dentry;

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
    // printf("difference %d", end_addr-start_addr);

    boot_ptr = (bootBlock_t*)addr_start;

    // init inode data
    // to get the inodes dont even add them to a data structure
    // just increment the addr_start by the wanted amount 
    // int i = 0;  //for gdb usage to print boot_ptr, comment out when not needed
}

/* read_dentry_by_name
 * Description: given a file name, fills out the dentry pointer input with matching data
 * Inputs: fname: the file name to search for
 *          dentry: the pass by pointer of a dentry to fill out
 * Outputs: None
 * Side Effects: None
 * Return Value: Returns 0 when everything is good, returns -1 if failed
 * notes: doing this without stdio.h was incredibly annoying
 */     
int32_t read_dentry_by_name(const uint8_t* fname, dentry_t* dentry) {
    //check null entries
    if (fname == 0 || dentry == 0){
        return -1;      //invalid ptrs
    }
    //clean out fname to only include word
    char file_name[32];
    uint8_t* fname_ptr = fname;
    int counter = 0;
    int str_end = 0;
    int fname_len = 0;
    for(counter = 0; counter < 32; counter ++){
        if (*fname_ptr == '\0' && str_end == 0) { //if first time reaching a null
            str_end = 1;
            fname_len = counter;
        }
        if(str_end){    //if end of string fill in file  name with '\0'
            file_name[counter] = '\0';
        } else {
            file_name[counter] = *fname_ptr;
            fname_ptr++;
        }
        
    }
        
    //loop through dentry list to find one with correct name, unable to do direct comparison
    // roman is an uncommitted change smhhh
    int i = 0;
    int dentry_found_idx = -1;
    // char dentry_name[32];
    for(i = 0; i < MAX_DENTRIES; i ++){
        //clean out dentry name and compare
        char dentry_name[32];
        uint8_t* dname_ptr = boot_ptr->dentries[i].file_name;
        int dstr_end = 0;
        int dname_len = 0;
        for(counter = 0; counter < 32; counter ++){
            if (*dname_ptr == '\0' && dstr_end == 0) {      //if first time reaching a null
                dstr_end = 1;
                dname_len = counter;
            }
            if(dstr_end){    //if end of string fill in file  name with '\0'
                dentry_name[counter] = '\0';
            } else {
                dentry_name[counter] = *dname_ptr;
                dname_ptr++;
            }
            
        }

        //once done making strings check string similarity        
        if (fname_len == dname_len){  //check lengths match
            int truth = 0;
            for (counter = 0; counter < fname_len; counter++){    //check if chars match
                if(file_name[counter] != dentry_name[counter]){
                    truth = 1;              //if truth is 1 chars do not match
                    break;
                }
            }
            if(truth == 0){
                dentry_found_idx = i;
                // printf("found at: %d\n input name: %s output name: %s\n", dentry_found_idx, fname, boot_ptr->dentries[dentry_found_idx].file_name);
                // i += MAX_DENTRIES;
                break;
            }
            
        }
        if(dentry_found_idx != -1) break;
    }

    //set output dentry values
    //debug prints
    // printf("DEBUG: file name was: %s\n", boot_ptr->dentries[dentry_found_idx].file_name);
	// printf("DEBUG: file type was: %d\n", boot_ptr->dentries[dentry_found_idx].file_type);
	// printf("DEBUG: inode was: %d\n", boot_ptr->dentries[dentry_found_idx].inode_num);
    if (dentry_found_idx == -1) return -1;  //if not found return -1
    *dentry = boot_ptr->dentries[dentry_found_idx];
    return 0;
}

/* read_dentry_by_index
 * Description: given an index for dentry in boot block,
 *              fills out the dentry pointer input with matching data
 * Inputs: index: boot block index
 *          dentry: the pass by pointer of a dentry to fill out
 * Outputs: None
 * Side Effects: None
 * Return Value: Returns 0 when everything is good, returns -1 if failed
 * notes: doing this without stdio.h was incredibly annoying
 */ 
int32_t read_dentry_by_index(uint32_t index, dentry_t* dentry) {
    //check null entry
    if (dentry == 0){
        return -1;
    }

    if (index < MAX_DENTRIES) {
        *dentry = boot_ptr->dentries[index];    //confirmed index by boot block
        return 0;
    }
    return -1; // Index out of bounds
}

// Reads data from a file's inode into a buffer. Returns number of bytes read, or -1 on failure.
int32_t read_data(uint32_t inode, uint32_t offset, uint8_t* buf, uint32_t length) {
    //null check
    if(inode > boot_ptr->num_inodes) return -1;
    if(buf == 0) return -1;

    uint32_t inode_addr = addr_start + inode*LEN_BLOCK + LEN_BLOCK; //start address + inode offset + bootblock offset
    inode_t* inode_ptr = (inode_t*) inode_addr; //create inode 
    if(offset > inode_ptr->file_size) return -1;


    //calculate how many bytes to check
    //every 4096 bytes, move to the next block
    //end when length exhausted

    //init starting values
    int index_block = offset / LEN_BLOCK;
    int index_byte = offset - index_block*LEN_BLOCK;
    int i = 0;
    int true_length = length; 
    if (true_length > inode_ptr->file_size - offset) {
        true_length = inode_ptr->file_size - offset+1; //include the termination at the end
        // printf("original: %d new: %d, max length: %d", length, offset+true_length, inode_ptr->file_size);
    }

    for (i = 0; i < true_length; i++){
        if(index_byte < LEN_BLOCK){     //if index_byte is less than 4096, just read
            uint32_t datablock_idx = inode_ptr->data_blocks[index_block];
            //datablock addr indexed by: start + inode * # bytes + boot block bytes + datablock_idx * # of bytes
            //currently should be the start of the block
            uint32_t datablock_addr = addr_start + boot_ptr->num_inodes * LEN_BLOCK + LEN_BLOCK + datablock_idx * LEN_BLOCK ;
            //get data_t struct
            data_t* block_data = (data_t*) datablock_addr;

            *buf = block_data->data[index_byte];
            buf++;  // move buffer after write
            index_byte++;
        } else {
            index_byte = 0;
            index_block++;
            uint32_t datablock_idx = inode_ptr->data_blocks[index_block];
            //datablock addr indexed by: start + inode * # bytes + boot block bytes + datablock_idx * # of bytes
            //currently should be the start of the block
            uint32_t datablock_addr = addr_start + boot_ptr->num_inodes * LEN_BLOCK + LEN_BLOCK + datablock_idx * LEN_BLOCK ;
            //get data_t struct
            data_t* block_data = (data_t*) datablock_addr;

            *buf = block_data->data[index_byte];
            buf++;  // move buffer after write
            index_byte++;
        }
    }
    return 0;
}

int32_t fread(int32_t fd, void* buf, int32_t nbytes) {
    int32_t i;

    if (fd < 0 || nbytes < 0) return -1; // Invalid file descriptor

    uint32_t offset = 0;
    
    int32_t result = read_data(fd, offset, (uint8_t*)buf, (uint32_t)nbytes);
    printf("%d", &result);
    if (result == -1) {
        // Reading data failed.
        return -1;
    }

    // Remove NUL bytes from buf. (not working)
    uint8_t* buffer = (uint8_t*)buf; // Cast to uint8_t* for byte-wise processing.
    int32_t j = 0; // Index for writing next non-NUL byte.
    for (i = 0; i < result; ++i) {
        if (buffer[i] != '\0') {
            buffer[j++] = buffer[i]; // Copy non-NUL byte and increment j.
        }
        else {printf("1");}
    }
    // print characters one by one (not working)
    for(i = 0; i < result; ++i){
        printf("%c", buffer[i]);
    }

    return j; // Return the number of bytes read.
}

int32_t fwrite(int32_t fd, const void* buf, int32_t nbytes) {
    return -1;
}

int32_t fopen(const uint8_t* filename) {
    clear();
    // Attempt to find the directory entry by name.
	if (read_dentry_by_name(filename, &dentry) == -1) {
        return -1;
	}
    return dentry.inode_num;
}

int32_t fclose(int32_t fd) {
    return 0;
}

// directory read write open close
int32_t dread (int32_t fd, void* buf, int32_t nbytes){
    int i;
    int j;

    printf("\n\n");
    for(i = 0; i < boot_ptr->num_entries; i++)
    {
        dentry = boot_ptr->dentries[i];
        if (read_dentry_by_index(i, &dentry) == -1)
        {
            return -1;
        }

        else
        {
            printf("Filename: ");
            for (j = 0; j < FILE_NAME_LENGTH; j++)
            {
                printf("%c", dentry.file_name[j]);
            }
            printf(", File Type: %d, inode num: %d\n", dentry.file_type, dentry.inode_num);        }
    }
    return 0;
}

int32_t dwrite (int32_t fd, const void* buf, int32_t nbytes){
    return -1;
}

int32_t dopen (const uint8_t* filename){
    clear();
    // Attempt to find the directory entry by name.
	if (read_dentry_by_name(filename, &dentry) == -1) {
        return -1;
	}
    return dentry.inode_num;
}

int32_t dclose (int32_t fd){
    return 0;
}
