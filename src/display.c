#include "display.h"

Display* display_create(void) {
    Display* display = (Display*)malloc(sizeof(Display));
    if (display == NULL) {
        fprintf(stderr, "Failed to allocate memory for Display\n");
        return NULL;
    }

    display->window = SDL_CreateWindow("CHIP8",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            DISPLAY_WIDTH * SCALE, DISPLAY_HIGHT * SCALE,
            SDL_WINDOW_SHOWN);

    if (display->window == NULL) {
        fprintf(stderr, "Failed to create window %s\n", SDL_GetError());
        free(display);
        return NULL;
    }

    display->renderer = SDL_CreateRenderer(display->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (display->renderer == NULL) {
        fprintf(stderr, "Failed to create renderer %s\n", SDL_GetError());
        free(display);
        return NULL;
    }

    display->draw_flag = 1;

    memset(display->pixeles, 0, sizeof(uint8_t) * DISPLAY_SIZE);

    return display;
}
void display_destroy(Display* display) {
    if (display->renderer != NULL) SDL_DestroyRenderer(display->renderer);
    if (display->window != NULL) SDL_DestroyWindow(display->window);

    free(display);
}

void display_clear(Display* display) {
    memset(display->pixeles, 0, sizeof(uint8_t) * DISPLAY_SIZE);
    display->draw_flag = 1;
}

void draw(Display* display) {
    if (display->draw_flag) {
        SDL_SetRenderDrawColor(display->renderer, 0, 0, 0, 255);
        SDL_RenderClear(display->renderer);

        SDL_SetRenderDrawColor(display->renderer, 0, 255, 0, 255);
        for (int y = 0; y < DISPLAY_HIGHT; y++) {
            for (int x = 0; x < DISPLAY_WIDTH; x++) {
                if (display->pixeles[y * DISPLAY_WIDTH + x]) {
                    SDL_Rect rect = {
                        (x * SCALE),
                        (y * SCALE),
                        SCALE, SCALE
                    };

                    SDL_RenderFillRect(display->renderer, &rect);
                }
            }
        }

        SDL_RenderPresent(display->renderer);
        display->draw_flag = 0;
    }
}
