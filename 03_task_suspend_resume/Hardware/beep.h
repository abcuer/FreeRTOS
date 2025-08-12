#ifndef _beep_h
#define _beep_h

#include "headfile.h"
void beep(uint8_t on);

void create_beep_task(void);
void beep_task(void const * argument);

#endif