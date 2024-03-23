#include "keyboard.h"
#include "terminal.h"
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
    if (check_special(input)){
        send_eoi(KB_IRQ);
        sti();
        return;
    }
    next = (scan_code_tab[input][0]=='r');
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
    if (scan_code_tab[input][0] >= 'a' && scan_code_tab[input][0] <= 'z') {
        tmp ^= shift;
        tmp ^= caps;
        putc(scan_code_tab[input][tmp]);
        if (term.flag && term.len < 127) term.buf[term.len++] = scan_code_tab[input][tmp];
        input_len++;
    }
    else {
        if (scan_code_tab[input][0] == TAB) {
            for (i = 0; i < 4; i++) {
                if (term.len == 127) break;
                input_len++;
                putc(' ');
                if (term.flag) term.buf[term.len++] = ' ';
            }
        } else if (scan_code_tab[input][shift] == '\n'){
            putc(scan_code_tab[input][shift]);
            if (term.flag) {
                term.buf[term.len++] = '\n';
                term.flag = 0;
            }
            input_len = 0;
        } else if (scan_code_tab[input][0] == BKS) {
            if (input_len > 0) {
                backspace();
                input_len--;
                if (term.flag && input_len < 127) term.len--;
            }
        } else {
            putc(scan_code_tab[input][shift]);
            if (term.flag && term.len < 127) term.buf[term.len++] = scan_code_tab[input][shift];
            input_len++;
        }
    }
    send_eoi(KB_IRQ);
    sti();
}
