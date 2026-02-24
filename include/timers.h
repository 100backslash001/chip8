#ifndef TIMERS_H
#define TIMERS_H

#include "defs.h"

typedef struct Timers {
    uint8_t delay_timer;
    uint8_t sound_timer;
} Timers;

Timers* timers_create(void);
void update_timers(Timers* timers);

#endif
