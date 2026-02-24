#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL2/SDL.h>
#include <stdint.h>
#include "defs.h"

typedef struct Display {
    uint8_t draw_flag;
    uint8_t pixeles[DISPLAY_SIZE];
    SDL_Window* window;
    SDL_Renderer* renderer;
} Display;

Display* display_create(void);
void display_destroy(Display* display);
void display_clear(Display* display);
void draw(Display* display);

#endif
