#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <stdint.h>

typedef struct Instruction {
    uint8_t x;
    uint8_t y;
    uint8_t n;
    uint8_t nn;
    uint8_t first_nibble;
    uint16_t nnn;
} Instruction;

void instruction_decode(Instruction* instr, uint16_t opcode);

#endif
