#include "cpu.h"

#include <time.h>

Cpu* cpu_create(void) {
    Cpu* cpu = (Cpu*)malloc(sizeof(Cpu));
    if (cpu == NULL) {
        fprintf(stderr, "Failed to allocate memory for CPU\n");
        return NULL;
    }

    Display* display = display_create();
    if (display == NULL)
        return NULL;
    cpu->display = display;

    RAM* ram = ram_create();
    if (ram == NULL) {
        cpu_clear(cpu);
        return NULL;
    }
    cpu->ram = ram;

    Registers* registers = registers_create();
    if (registers == NULL) {
        cpu_clear(cpu);
        return NULL;
    }
    cpu->registers = registers;

    Input* input = input_create();
    if (input == NULL) {
        cpu_clear(cpu);
        return NULL;
    }
    cpu->input = input;

    Timers* timers = timers_create();
    if (timers == NULL) {
        cpu_clear(cpu);
        return NULL;
    }
    cpu->timers = timers;

    Stack* stack = stack_create();
    if (stack == NULL) {
        cpu_clear(cpu);
        return NULL;
    }
    cpu->stack = stack;

    srand(time(NULL));

    return cpu;
}

void cpu_clear(Cpu* cpu) {
    if (cpu == NULL)
        return;

    if (cpu->display != NULL) display_destroy(cpu->display);
    if (cpu->ram != NULL) free(cpu->ram);
    if (cpu->registers != NULL) free(cpu->registers);
    if (cpu->input != NULL) free(cpu->input);
    if (cpu->timers != NULL) free(cpu->timers);
    if (cpu->stack != NULL) free(cpu->stack);
    free(cpu);
}

void handle_input(Cpu* cpu) {
    SDL_PumpEvents();

    const uint8_t* keys = SDL_GetKeyboardState(NULL);

    cpu->input->keypad[0x1] = keys[SDL_SCANCODE_1];
    cpu->input->keypad[0x2] = keys[SDL_SCANCODE_2];
    cpu->input->keypad[0x3] = keys[SDL_SCANCODE_3];
    cpu->input->keypad[0xC] = keys[SDL_SCANCODE_4];

    cpu->input->keypad[0x4] = keys[SDL_SCANCODE_Q];
    cpu->input->keypad[0x5] = keys[SDL_SCANCODE_W];
    cpu->input->keypad[0x6] = keys[SDL_SCANCODE_E];
    cpu->input->keypad[0xD] = keys[SDL_SCANCODE_R];

    cpu->input->keypad[0x7] = keys[SDL_SCANCODE_A];
    cpu->input->keypad[0x8] = keys[SDL_SCANCODE_S];
    cpu->input->keypad[0x9] = keys[SDL_SCANCODE_D];
    cpu->input->keypad[0xE] = keys[SDL_SCANCODE_F];

    cpu->input->keypad[0xA] = keys[SDL_SCANCODE_Z];
    cpu->input->keypad[0x0] = keys[SDL_SCANCODE_X];
    cpu->input->keypad[0xB] = keys[SDL_SCANCODE_C];
    cpu->input->keypad[0xF] = keys[SDL_SCANCODE_V];
}

void emulate_cycle(Cpu* cpu) {
    uint16_t opcode = ram_read_word(cpu->ram, cpu->registers->pc);

    Instruction instr;
    instruction_decode(&instr, opcode);

    switch (instr.first_nibble) {
        case 0x0:
            switch (instr.nn) {
                case 0xE0:
                    display_clear(cpu->display);
                    cpu->registers->pc += 2;
                    break;
                case 0xEE:
                    cpu->registers->pc = stack_pop(cpu->stack);
                    break;
                default:
                    fprintf(stderr, "Unknown opcode %X\n", opcode);
                    cpu_clear(cpu);
                    exit(1);
            }
            break;
        case 0x1:
            cpu->registers->pc = instr.nnn;
            break;
        case 0x2:
            stack_push(cpu->stack, cpu->registers->pc + 2);
            cpu->registers->pc = instr.nnn;
            break;
        case 0x3:
            cpu->registers->pc += cpu->registers->V[instr.x] == instr.nn ? 4 : 2;
            break;
        case 0x4:
            cpu->registers->pc += cpu->registers->V[instr.x] != instr.nn ? 4 : 2;
            break;
        case 0x5:
            cpu->registers->pc += cpu->registers->V[instr.x] == cpu->registers->V[instr.y] ? 4 : 2;
            break;
        case 0x6:
            cpu->registers->V[instr.x] = instr.nn;
            cpu->registers->pc += 2;
            break;
        case 0x7:
            cpu->registers->V[instr.x] += instr.nn;
            cpu->registers->pc += 2;
            break;
        case 0x8:
            switch (instr.n) {
                case 0x0:
                    cpu->registers->V[instr.x] = cpu->registers->V[instr.y];
                    cpu->registers->pc += 2;
                    break;
                case 0x1:
                    cpu->registers->V[instr.x] |= cpu->registers->V[instr.y];
                    cpu->registers->pc += 2;
                    break;
                case 0x2:
                    cpu->registers->V[instr.x] &= cpu->registers->V[instr.y];
                    cpu->registers->pc += 2;
                    break;
                case 0x3:
                    cpu->registers->V[instr.x] ^= cpu->registers->V[instr.y];
                    cpu->registers->pc += 2;
                    break;
                case 0x4:
                    uint16_t sum = cpu->registers->V[instr.x] + cpu->registers->V[instr.y];
                    cpu->registers->V[0xF] = sum > 255 ? 1 : 0;
                    cpu->registers->V[instr.x] = (sum & 0xFF);
                    cpu->registers->pc += 2;
                    break;
                case 0x5:
                    cpu->registers->V[0xF] = cpu->registers->V[instr.x] > cpu->registers->V[instr.y] ? 1 : 0;
                    cpu->registers->V[instr.x] -= cpu->registers->V[instr.y];
                    cpu->registers->pc += 2;
                    break;
                case 0x6:
                    cpu->registers->V[0xF] = cpu->registers->V[instr.x] & 0x1;
                    cpu->registers->V[instr.x] >>= 1;
                    cpu->registers->pc += 2;
                    break;
                case 0x7:
                    cpu->registers->V[0xF] = cpu->registers->V[instr.y] > cpu->registers->V[instr.x] ? 1 : 0;
                    cpu->registers->V[instr.x] = cpu->registers->V[instr.y] - cpu->registers->V[instr.x];
                    cpu->registers->pc += 2;
                    break;
                case 0xE:
                    cpu->registers->V[0xF] = (cpu->registers->V[instr.x] >> 0x7) & 0x1;
                    cpu->registers->V[instr.x] <<= 1;
                    cpu->registers->pc += 2;
                    break;
                default:
                    fprintf(stderr, "Unknown opcode %X\n", opcode);
                    cpu_clear(cpu);
                    exit(1);
            }
            break;
        case 0x9:
            cpu->registers->pc += cpu->registers->V[instr.x] != cpu->registers->V[instr.y] ? 4 : 2;
            break;
        case 0xA:
            cpu->registers->I = instr.nnn;
            cpu->registers->pc += 2;
            break;
        case 0xB:
            cpu->registers->pc = cpu->registers->V[0] + instr.nnn;
            break;
        case 0xC:
            cpu->registers->V[instr.x] = (rand() % 256) & instr.nn;
            cpu->registers->pc += 2;
            break;
        case 0xD:
            cpu->registers->V[0xF] = 0;

            for (int row = 0; row < instr.n; row++) {
                uint16_t location = (cpu->registers->I + row);
                if (location > cpu->ram->size)
                    return;

                uint8_t sprite_byte = cpu->ram->memory[location];

                for (int col = 0; col < 8; col++) {
                    uint8_t x_pixel = (cpu->registers->V[instr.x] + col) % DISPLAY_WIDTH;
                    uint8_t y_pixel = (cpu->registers->V[instr.y] + row) % DISPLAY_HIGHT;
                    uint32_t pixel_idx = (y_pixel * DISPLAY_WIDTH + x_pixel);

                    if (sprite_byte & (0x80 >> col)) {
                        if (cpu->display->pixeles[pixel_idx]) {
                            cpu->registers->V[0xF] = 1;
                        }

                        cpu->display->pixeles[pixel_idx] ^= 0x1;
                    }
                }
            }

            cpu->display->draw_flag = 1;
            cpu->registers->pc += 2;
            break;
        case 0xE:
            switch (instr.nn) {
                case 0x9E:
                    cpu->registers->pc += cpu->input->keypad[cpu->registers->V[instr.x]] ? 4 : 2;
                    break;
                case 0xA1:
                    cpu->registers->pc += !cpu->input->keypad[cpu->registers->V[instr.x]] ? 4 : 2;
                    break;
                default:
                    fprintf(stderr, "Unknown opcode %X\n", opcode);
                    cpu_clear(cpu);
                    exit(1);
            }
            break;
        case 0xF:
            switch (instr.nn) {
                case 0x07:
                    cpu->registers->V[instr.x] = cpu->timers->delay_timer;
                    cpu->registers->pc += 2;
                    break;
                case 0x0A:
                    for (int i = 0; i < KEY_SIZE; i++)  {
                        if (cpu->input->keypad[i]) {
                            cpu->registers->V[instr.x] = i;
                            cpu->registers->pc += 2;
                        }
                    }
                    break;
                case 0x15:
                    cpu->timers->delay_timer = cpu->registers->V[instr.x];
                    cpu->registers->pc += 2;
                    break;
                case 0x18:
                    cpu->timers->sound_timer = cpu->registers->V[instr.x];
                    cpu->registers->pc += 2;
                    break;
                case 0x1E:
                    cpu->registers->I += cpu->registers->V[instr.x];
                    cpu->registers->pc += 2;
                    break;
                case 0x29:
                    uint8_t character = cpu->registers->V[instr.x] & 0x0F;
                    cpu->registers->I = character * 5;
                    cpu->registers->pc += 2;
                    break;
                case 0x33:
                    cpu->ram->memory[cpu->registers->I] = (cpu->registers->V[instr.x] % 1000) / 100;
                    cpu->ram->memory[cpu->registers->I + 1] = (cpu->registers->V[instr.x] % 100) / 10;
                    cpu->ram->memory[cpu->registers->I + 2] = (cpu->registers->V[instr.x] % 10);
                    cpu->registers->pc += 2;
                    break;
                case 0x55:
                    for (int i = 0; i <= instr.x; i++) {
                        cpu->ram->memory[cpu->registers->I + i] = cpu->registers->V[i];
                    }
                    cpu->registers->pc += 2;
                    break;
                case 0x65:
                    for (int i = 0; i <= instr.x; i++) {
                        cpu->registers->V[i] = cpu->ram->memory[cpu->registers->I + i];
                    }
                    cpu->registers->pc += 2;
                    break;
                default:
                    fprintf(stderr, "Unknown opcode %X\n", opcode);
                    cpu_clear(cpu);
                    exit(1);
            }
            break;
        default:
            fprintf(stderr, "Unknown opcode %X\n", opcode);
            cpu_clear(cpu);
            exit(1);
    }
}
