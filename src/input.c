#include "input.h"

Input* input_create(void) {
    Input* input = (Input*)malloc(sizeof(Input));
    if (input == NULL) {
        fprintf(stderr, "Failed to allocate memory for Input\n");
        return NULL;
    }

    memset(input->keypad, 0, sizeof(uint8_t) * KEY_SIZE);

    return input;
}
