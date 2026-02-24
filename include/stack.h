#ifndef STACK_H
#define STACK_H

#include "defs.h"

typedef struct Stack {
    uint8_t top;
    uint16_t items[STACK_SIZE];
} Stack;

Stack* stack_create(void);
uint16_t stack_pop(Stack* stack);
void stack_push(Stack* stack, uint16_t location);

#endif
