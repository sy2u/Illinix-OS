#include "syscall.h"

uint8_t pid_list[MAX_PIDS] = {0,0,0,0,0,0}; // 0 for free, 1 for busy

// instantiate operations
// LEAVE THESE TABLE HERE, IT CAUSE STRANGE ERROR IN HEADERR FILE
file_operations_t stdin_op = {
    .open = terminal_open,
    .close = terminal_close,
    .read = terminal_read,
    .write = illegal_write
};

file_operations_t stdout_op = {
    .open = terminal_open,
    .close = terminal_close,
    .read = illegal_read,
    .write = terminal_write
};

// Define the file_operations struct for a regular file
file_operations_t reg_file_ops = {
    .open = fopen,
    .read = fread,
    .write = fwrite,
    .close = fclose,
};

file_operations_t dir_file_ops = {
    .open = dopen,
    .read = dread,
    .write = dwrite,
    .close = dclose
};

file_operations_t rtc_file_ops = {
    .open = rtc_open,
    .read = rtc_read,
    .write = rtc_write,
    .close = rtc_close
};

pcb_t* get_pcb(uint32_t pid) {
    return (pcb_t*) (EIGHT_MB - (pid+1) * EIGHT_KB);
}

uint32_t get_cur_pid() {
    register uint32_t saved_esp asm("esp"); 
    uint32_t cur_pid = (EIGHT_MB - saved_esp) / EIGHT_KB;
    return cur_pid;
}

pcb_t* get_cur_pcb() {
    uint32_t cur_pid = get_cur_pid();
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
    uint8_t fname[MAX_CMD + 1];
    uint8_t fbuf[4]; // 4 bytes reserved to read magic bytes for ELF and EIP
    int32_t i, ret, pid, entry;
    dentry_t dentry;
    pcb_t* pcb;

    // parse args

    // check file validity
    if( command == 0 ){ return -1; } // check NULL ptr
    for( i = 0; command[i] != ' ' && command[i] != '\0' && i < MAX_CMD; i++ ){ fname[i] = command[i]; } // get file name
    fname[i] = '\0'; // make sure file name is NULL terminated
    ret = read_dentry_by_name(fname, &dentry);
    if( ret == -1 ){ return -1; } // file doesn't exist
     // check ELF, first 4 bytes
    if( read_data(dentry.inode_num, 0, fbuf, 4) == -1 ){ return -1; }
    if( !(fbuf[0]== 0x7f && fbuf[1]=='E' && fbuf[2]=='L' && fbuf[3]=='F') ){ return -1; }
    // read EIP, byte 24-27
    if( read_data(dentry.inode_num, 24, fbuf, 4) == -1 ){ return -1; } 
    entry = (fbuf[3]<<24) | (fbuf[2]<<16) | (fbuf[1]<<8) | fbuf[0];
    
    // get new pid
    for( i = 0; i < MAX_PIDS; i++ ){
        if( pid_list[i] == 0 ){
            pid = i;
            pid_list[i] = 1;
            break;
        }
    }
    // reach maximum numbers of processes
    if (i == MAX_PIDS) { return -1; }
    
    // set up paging
    set_user_page(EIGHT_MB + pid * FOUR_MB);
    // load file into memory
    if( read_data(dentry.inode_num, 0, (uint8_t*)PROGRAM_IMAGE, get_file_size(dentry.inode_num)) == -1 ){ return -1; }

    // create pcb
    pcb = get_pcb(pid);
    pcb->cur_pid = pid;
    if( pid != 0 ){ pcb->parent_pid = (pid == 0) ? 0 : get_cur_pid(); } // get_cur_pid() may not work for first shell
    register uint32_t saved_ebp asm("ebp");
    register uint32_t saved_esp asm("esp");
    pcb->exe_ebp = saved_ebp;
    pcb->exe_esp = saved_esp;
    // open fds
    // stdin
    pcb->fds[0].f_ops = &stdin_op;
    pcb->fds[0].usage_flag = 1;
    // stdout
    pcb->fds[1].f_ops = &stdout_op;
    pcb->fds[1].usage_flag = 1;

    //set fds
    for (i = 2; i < 8; i ++){
        pcb->fds[i].usage_flag = -1;   //set the 6 files to unalloc
    }

    // prepare context switch
    // flush_tlb();
    // setting ss0 to kernel’s stack segment
    tss.ss0 = KERNEL_DS;
    // kernel stack for a process grows form lower side of the 8-kb block
    // -4 to make sure it doesn't go to another pcb
    tss.esp0 = (uint32_t)get_pcb(pid - 1) - 4;

    // syscall uses INT gate, enable interrupt
    sti();

    // setting up IRET context
    // IRET needs 5 elements on stack
    //  User_DS
    //  ESP(user stack)
    //  EFLAG
    //  CS
    //  EIP
    asm volatile("pushl %0 \n\
                  pushl %1 \n\
                  pushfl   \n\
                  pushl %2 \n\
                  pushl %3 \n\
                  iret     \n"
                : /* no output */
                : "r" (USER_DS), \
                  "r" (PROGRAM_VIRT_ADDR + FOUR_MB - 4), \
                  "r" (USER_CS), \
                  "r" (entry)
                : "memory");
    // return
    return 0;
}

/* halt
 * Description: terminates a process, returning the specified value to its parent process.
                This function interface is mainly copied from mp3 Appendix B.
 * Inputs: Status -- return value from child process to be passed to parent process
 * Outputs: Error message if error happens
 * Side Effects: None
 * Return Value: return value from child process, or 0 for first shell
 */
int32_t halt(uint8_t status){
    pcb_t* cur_pcb = get_cur_pcb();
    uint32_t cur_pid = cur_pcb->cur_pid;
    int i;

    // Validate the current PID is within the expected range and the parent PID is active
    if (cur_pid <= 0 || cur_pid >= MAX_PIDS || !pid_list[cur_pcb->parent_pid] || cur_pcb->parent_pid == NULL) {
        return -1;
    }
    
    // cannot halt base terminal
    if (cur_pcb->cur_pid == 0){
        printf("cannot halt base shell\n");
        execute((uint8_t *)"shell");
        return 0;
    }

    // clear opened file descriptors
    for (i = 0; i < MAX_DESCS; i++)
        if (cur_pcb->fds[i].usage_flag >= 0) {
            cur_pcb->fds[i].f_ops->close(i);
            cur_pcb->fds[i].usage_flag = -1;    //set to -1 as unused
        }
    pid_list[cur_pid] = 0;

    // restore parent data
    asm volatile("movl %0, %%ebp \n\
                  movl %1, %%esp \n"
                : /* no output */
                : "r" (cur_pcb->exe_ebp), \
                  "r" (cur_pcb->exe_esp)
                : "ebp", "esp");

    // restore parent paging
    pcb_t* parent_pcb = get_pcb(cur_pcb->parent_pid);
    set_user_page(EIGHT_MB + parent_pcb->cur_pid * FOUR_MB);
    
    // write parent process info into tss
    // kernel stack for a process grows form lower side of the 8-kb block
    // -4 to make sure it doesn't go to another pcb
    tss.ss0 = KERNEL_DS;
    tss.esp0 = EIGHT_MB - parent_pcb->cur_pid * EIGHT_KB - 4;
    
    // syscall uses INT gate, enable interrupt
    sti();

    // Jump to execute return 
    asm volatile("movl %0, %%eax \n\
                  movl %1, %%ebp \n\
                  movl %2, %%esp \n\
                  ret            \n"
                : /* no output */
                : "r" ((uint32_t)status), \
                  "r" (cur_pcb->exe_ebp), \
                  "r" (cur_pcb->exe_esp)
                : "eax", "ebp", "esp");

    return 0;
}


int32_t read (int32_t fd, void* buf, int32_t nbytes){
    //validate inputs
    if (fd < 0 || fd > 7) return -1;
    if (buf == 0) return -1;
    if (nbytes < 0) return -1;

    //use file descriptor table to call read
    pcb_t* curr_pcb = get_cur_pcb();
    init_filedesc_t(curr_pcb->fds);
    return curr_pcb->fds[fd].f_ops->read(fd, buf, nbytes);
}

int32_t write (int32_t fd, const void* buf, int32_t nbytes){
    //validate inputs
    if (fd < 0 || fd > 7) return -1;
    if (buf == 0) return -1;
    if (nbytes < 0) return -1;

    //use file descriptor table to call write
    pcb_t* curr_pcb = get_cur_pcb();
    init_filedesc_t(curr_pcb->fds);
    return curr_pcb->fds[fd].f_ops->write(fd, buf, nbytes);
}

int32_t open (const uint8_t* filename){
    //check invalid ptr filename
    if(filename == 0) return -1;
    //get pcb
    pcb_t* curr_pcb = get_cur_pcb();
    //attempt to allocate file descriptor
    int32_t i = 0;
    int32_t file_desc_idx = -1;
    for (i = 2; i < MAX_DESCS; i++){
        //check if flag is set to unalloc
        if(curr_pcb->fds[i].usage_flag == -1){
            //allocate this file descriptor
            file_desc_idx = i;
            curr_pcb->fds[i].usage_flag = 0; //set this fd flag to not in use
            curr_pcb->fds[i].file_position = 0;   //reset position
            break;  // break out of for loop
        }
    }
    // check if not allocated
    if(file_desc_idx == -1) return -1;

    // Attempt to find the directory entry by name.
    dentry_t dentry;
	if (read_dentry_by_name(filename, &dentry) == -1) {
        return -1;
	}

    //make sure we read a file
    if (dentry.inode_num == 0){
        //if not a file unalloc file desc
        curr_pcb->fds[file_desc_idx].usage_flag = -1;
        return -1; //not a file return
    }
    //change file descriptor inode and file type
    curr_pcb->fds[file_desc_idx].inode = dentry.inode_num;

    //based off of file type fill in the f_ops
    curr_pcb->fds[file_desc_idx].file_type_flag = dentry.file_type;
    switch (dentry.file_type){
        case 0: //file
            curr_pcb->fds[file_desc_idx].f_ops = &reg_file_ops;
            break;
        case 1: //dir
            curr_pcb->fds[file_desc_idx].f_ops = &dir_file_ops;
            break;
        case 2: //rtc
            curr_pcb->fds[file_desc_idx].f_ops = &rtc_file_ops;
            break;
    }

    return file_desc_idx;   //return file descriptor index on success *ta said so for checkpoint 3
}

int32_t close (int32_t fd){
    //make sure fd is correct value
    if (fd < 2 || fd > 7) return -1;
    //get pcb
    pcb_t* curr_pcb = get_cur_pcb();
    //check if already closed
    if (curr_pcb->fds[fd].usage_flag == -1) return -1;
    //set usage to -1 for unlink
    curr_pcb->fds[fd].usage_flag = -1;    
    return 0;
}


//below functions are for checkpoint 4
int32_t getargs (uint8_t* buf, int32_t nbytes){
    // place holder
    return 0;
}

int32_t vidmap (uint8_t** screen_start){
    // place holder
    return 0;
}

int32_t set_handler (int32_t signum, void* handler_address){
    // place holder
    return 0;
}

int32_t sigreturn (void){
    // place holder
    return 0;
}
