#ifndef _SPEAKER_H
#define _SPEAKER_H

#include "types.h"
#include "rtc.h"

void play_sound(uint32_t freq);
void nosound();
void beep(uint32_t freq);
void keyboard_piano(uint16_t input);

#endif //_SPEAKER_H
