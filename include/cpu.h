#ifndef CPU_H
#define CPU_H

#include "cpu.h"
#include "ram.h"
#include "input.h"
#include "stack.h"
#include "timers.h"
#include "display.h"
#include "registers.h"
#include "instruction.h"

typedef struct Cpu {
    RAM* ram;
    Input* input;
    Stack* stack;
    Timers* timers;
    Display* display;
    Registers* registers;
} Cpu;

Cpu* cpu_create(void);
void cpu_clear(Cpu* cpu);
void handle_input(Cpu* cpu);
void emulate_cycle(Cpu* cpu);

#endif
