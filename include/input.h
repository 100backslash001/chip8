#ifndef INPUT_H
#define INPUT_H

#include "defs.h"

typedef struct Input {
    uint8_t keypad[KEY_SIZE];
} Input;

Input* input_create(void);

#endif
