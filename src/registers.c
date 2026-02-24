#include "registers.h"

Registers* registers_create(void) {
    Registers* registers = (Registers*)malloc(sizeof(Registers));
    if (registers == NULL) {
        fprintf(stderr, "Failed to allocate memory for Registers\n");
        return NULL;
    }

    registers->pc = PROGRAM_START;
    registers->I = 0;
    memset(registers->V, 0, REG_NUM);

    return registers;
}
