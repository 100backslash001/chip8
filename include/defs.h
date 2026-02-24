#ifndef DEFS_H
#define DEFS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <SDL2/SDL.h>

// Memory constants
#define MEMORY_SIZE 4096
#define PROGRAM_START 0x200
#define REG_NUM 16

// Display constants
#define DISPLAY_WIDTH 64
#define DISPLAY_HIGHT 32
#define DISPLAY_SIZE DISPLAY_WIDTH * DISPLAY_HIGHT
#define SCALE 10
#define CPU_HZ 700

// Keyboard constants
#define KEY_SIZE 16

// Timer constants
#define TIMER_HZ 60

// Stack constants
#define STACK_SIZE 16

#endif
