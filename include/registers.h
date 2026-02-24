#ifndef REGISTERS_H
#define REGISTERS_H

#include "defs.h"

typedef struct Registers {
    uint16_t pc;
    uint16_t I;
    uint8_t V[REG_NUM];
} Registers;

Registers* registers_create(void);

#endif
