#include "keyboard.h"
#include "terminal.h"
#include "schedule.h"
// extern int flag;
extern terminal term;
extern int next;

// scan code table for look up
char scan_code_tab[NUM_SCAN][2] = { {0x0, 0x0}, {0x0, 0x0}, {'1', '!'}, {'2', '@'}, 
                                    {'3', '#'}, {'4', '$'}, {'5', '%'}, {'6', '^'},
                                    {'7', '&'}, {'8', '*'}, {'9', '('}, {'0', ')'},
                                    {'-', '_'}, {'=', '+'}, {BKS, BKS}, {TAB, TAB}, 
                                    {'q', 'Q'}, {'w', 'W'}, {'e', 'E'}, {'r', 'R'}, 
                                    {'t', 'T'}, {'y', 'Y'}, {'u', 'U'}, {'i', 'I'},
                                    {'o', 'O'}, {'p', 'P'}, {'[', '{'}, {']', '}'}, 
                                    {'\n', '\n'}, {0, 0},   {'a', 'A'}, {'s', 'S'}, 
                                    {'d', 'D'}, {'f', 'F'}, {'g', 'G'}, {'h', 'H'},
                                    {'j', 'J'}, {'k', 'K'}, {'l', 'L'}, {';', ':'}, 
                                    {'\'', '\"'}, {'`', '~'}, {0, 0},  {'\\', '|'}, 
                                    {'z', 'Z'}, {'x', 'X'}, {'c', 'C'}, {'v', 'V'}, 
                                    {'b', 'B'}, {'n', 'N'}, {'m', 'M'}, {',', '<'}, 
                                    {'.', '>'}, {'/', '?'}, {0x0, 0x0}, {0x0, 0x0}, 
                                    {0x0, 0x0}, {' ', ' '}};

int shift = 0, ctrl = 0, alt = 0, caps = 0, input_len = 0;
/* keyboard_init
 * Description: Initialize keyboard, enable IRQ1
 * Inputs: None
 * Outputs: None
 * Side Effects: Modify PIC mask
 * Return Value: None
 */     
void keyboard_init(void) {
    input_len = 0;
    enable_irq(KB_IRQ);
}

/* check_special
 * Description: check special input
 * Inputs: input - input from keyboard
 * Outputs: None
 * Side Effects: None
 * Return Value: None
 */
int check_special(uint32_t input) {
    switch (input) {
    case L_ALT:     alt = 1;    return 1;
    case L_ALT_R:   alt = 0;    return 1;
    case L_CTRL:    ctrl = 1;   return 1;
    case L_CTRL_R:  ctrl = 0;   return 1;
    case L_SHIFT:   shift = 1;  return 1;
    case L_SHIFT_R: shift = 0;  return 1;
    case R_SHIFT:   shift = 1;  return 1;
    case R_SHIFT_R: shift = 0;  return 1;
    case CAPS:      caps ^= 1;  return 1;
    default:break;
    }
    return 0;
}

/* keyboard_handler
 * Description: Handle keyboard interrupts and print out character. 
 *              Currently support all alphabet and numbers
 * Inputs: None
 * Outputs: None
 * Side Effects: None
 * Return Value: None
 */
void keyboard_handler(void) {
    uint32_t input = inb(PS2_DATA), tmp = 0, i;
    // switch terminal
    if(alt && input == F1){ terminal_switch(0); }
    if(alt && input == F2){ terminal_switch(1); }
    if(alt && input == F3){ terminal_switch(2); }
    // functional keys
    if (check_special(input)){
        send_eoi(KB_IRQ);
        sti();
        return;
    }
    if (input < 0 || input > NUM_SCAN || scan_code_tab[input][0] == 0) {
        send_eoi(KB_IRQ);
        sti();
        return;
    }
    if (ctrl && scan_code_tab[input][0] == 'l') {
        clear();
        input_len = 0;
        term.len = 0;
        memset(term.buf, 0, sizeof(term.buf));
        update_cursor(0, 0);
        send_eoi(KB_IRQ);
        sti();
        return;
    }
    if (ctrl || alt) {
        send_eoi(KB_IRQ);
        sti();
        return;
    }
    // common keys
    if( term.flag ){ // terminal read is waiting
        if (scan_code_tab[input][shift] == '\n'){ // end of terminal read
                putc(scan_code_tab[input][shift]);
                if( term.flag ){
                    term.buf[term.len++] = '\n';
                    term.flag = 0;
                }
        } else {
            if (scan_code_tab[input][0] == BKS) {
                if (term.len > 0) {
                    if (term.buf[--term.len] == TAB){ for (i = 0; i < 3; i++){ backspace(); } } // delete extra 3 spaces for TAB
                    backspace();
                }
            } else if( term.len<127 ){ // input 127 chars for the max length, 1 reserved for '\n'
                if (scan_code_tab[input][0] >= 'a' && scan_code_tab[input][0] <= 'z'){
                    tmp ^= shift;
                    tmp ^= caps;
                    putc(scan_code_tab[input][tmp]);
                    term.buf[term.len++] = scan_code_tab[input][tmp];
                } else {
                    if (scan_code_tab[input][0] == TAB){ for (i = 0; i < 4; i++){ putc(' '); } } 
                    else { putc(scan_code_tab[input][shift]); }
                    term.buf[term.len++] = scan_code_tab[input][shift];
                }
            }
        }
    } else { // no terminal reading, just keyboard input
        if (scan_code_tab[input][0] == BKS){
            if (input_len > 0) {
                backspace();
                input_len--;
            }
        } else {
            if (scan_code_tab[input][0] >= 'a' && scan_code_tab[input][0] <= 'z'){
                tmp ^= shift;
                tmp ^= caps;
                putc(scan_code_tab[input][tmp]);
            } else if (scan_code_tab[input][0] == TAB){
                for (i = 0; i < 4; i++){ putc(' '); } 
                input_len = input_len + 3;
            } else { 
                putc(scan_code_tab[input][shift]);
            }
            input_len++;
            if (scan_code_tab[input][0] == '\n'){ input_len = 0; }
        }
    }
    send_eoi(KB_IRQ);
    sti();
}
