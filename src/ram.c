#include "ram.h"

RAM* ram_create(void) {
    RAM* ram = (RAM*)malloc(sizeof(RAM));
    if (ram == NULL) {
        fprintf(stderr, "Failed to allocate memory for RAM\n");
        return NULL;
    }

    ram->size = MEMORY_SIZE;
    memset(ram->memory, 0, sizeof(uint8_t) * ram->size);

    const uint8_t fonts[80] = {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };
    for (int i = 0; i < 80; i++)
        ram->memory[i] = fonts[i];

    return ram;
}

FILE* load_rom(RAM* ram, FILE* game) {
    fseek(game, 0, SEEK_END);
    long file_size = ftell(game);
    fseek(game, 0, SEEK_SET);

    if (file_size > ram->size - PROGRAM_START) {
        fprintf(stderr, "File size %ld bigger than memory %i\n", file_size, ram->size);
        return NULL;
    }

    fread(&ram->memory[PROGRAM_START], 1, file_size, game);
    return game;
}

uint16_t ram_read_word(const RAM* ram, const uint16_t location) {
    return ((ram->memory[location] << 8) | ram->memory[location + 1]);
}
