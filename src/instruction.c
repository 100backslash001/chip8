#include "instruction.h"

#include "defs.h"

void instruction_decode(Instruction* instr, const uint16_t opcode) {
    if (instr == NULL) {
        fprintf(stderr, "Failed to allocate memory for Instruction\n");
        return;
    }

    instr->first_nibble = (opcode & 0xf000) >> 12;
    instr->x = (opcode & 0x0f00) >> 8;
    instr->y = (opcode & 0x00f0) >> 4;
    instr->n = opcode & 0x000f;
    instr->nn = opcode & 0x00ff;
    instr->nnn = opcode & 0x0fff;
}
