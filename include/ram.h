#ifndef RAM_H
#define RAM_H

#include "defs.h"

typedef struct RAM {
    uint8_t memory[MEMORY_SIZE];
    uint32_t size;
} RAM;

RAM* ram_create(void);
FILE* load_rom(RAM* ram, FILE* game);
uint16_t ram_read_word(const RAM* ram, uint16_t location);

#endif
