#include "keyboard.h"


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
            
void keyboard_init(void) {
    enable_irq(KB_IRQ);
}

void keyboard_handler(void) {
    uint32_t input = inb(PS2_DATA);
    if (input < 0 || input > NUM_SCAN || scan_code_tab[input][0] == 0) {
        send_eoi(KB_IRQ);
        sti();
        return;
    }
    printf("%c", scan_code_tab[input][0]);
    send_eoi(KB_IRQ);
    sti();
}
