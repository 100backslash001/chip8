#include "timers.h"

Timers* timers_create(void) {
    Timers* timers = (Timers*)malloc(sizeof(Timers));
    if (timers == NULL) {
        fprintf(stderr, "Failed to allocate memory for Timers\n");
        return NULL;
    }

    timers->delay_timer = 0;
    timers->sound_timer = 0;

    return timers;
}

void update_timers(Timers* timers) {
    if (timers->delay_timer > 0) timers->delay_timer--;
    if (timers->sound_timer > 0) timers->sound_timer--;
}
