#include "syscall.h"

pcb_t* get_pcb(uint32_t pid) {
    return (pcb_t*) (EIGHT_MB - (pid+1) * EIGHT_KB);
}

pcb_t* get_cur_pcb() {
    uint32_t esp;
    asm("movl %%esp, %0" : "=r"(esp));
    uint32_t cur_pid = (EIGHT_MB - esp) / EIGHT_KB;
    return get_pcb(cur_pid);
}


/* execute
 * Description: Attempting to load and execute a new program, handing off the processor to the new progra until it terminates.
                This function interface is mainly copied from mp3 Appendix B.
 * Inputs: Command -- a space-separated sequence of words
        First word -- e file name of the program to be executed
        Other cmds -- stripped of leading spaces, should be provided to the new program on request via the getargs system call
 * Outputs: Depending on the functionality of called program
 * Side Effects: may allocate new page, new pcb in the memory
 * Return Value: -1 if the command cannot be executed, 0 for success
 */
int32_t execute(const uint8_t* command){
    uint8_t* fname;
    uint8_t fbuf[4]; // 4 bytes reserved to read magic bytes for ELF and EIP
    int32_t i, pid, entry, phys_addr;
    dentry_t dentry;
    // parse args
    // check file validity
    for( i = 0; command[i] != ' ' && i < MAX_CMD; i++ ){ fname[i] = command[i]; } // get file name
    fname[i+1] = '\0'; // make sure file name is NULL terminated
    if( !read_dentry_by_name(fname, &dentry) ){ return -1; } // file doesn't exist
     // check ELF, first 4 bytes
    read_data(dentry.inode_num, 0, fbuf, 4);
    if( !(fbuf[0]=='7f' && fbuf[1]=='E' && fbuf[1]=='L' && fbuf[1]=='F') ){ return -1; }
    // read EIP, byte 24-27
    read_data(dentry.inode_num, 24, fbuf, 4); 
    entry = (fbuf[3]<<24) | (fbuf[2]<<16) | (fbuf[1]<<8) | fbuf[0];
    // get pid
    for( i = 0; i < MAX_PIDS; i++ ){
        if( pid_list[i] == 0 ){
            pid = i;
            pid_list[i] = 1;
            break;
        }
    }
    // set up paging
    set_user_page(EIGHT_MB + pid * FOUR_MB);
    // load file into memory
    read_data(dentry.inode_num, 0, PROGRAM_VIRT_ADDR, get_file_size(dentry.inode_num));
    // create pcb
        // open fds
        // stdin
        // stdout
    // prepare context switch
    // push IRET parameter
    // IRET
    // return
}