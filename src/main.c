#include "cpu.h"
#include "defs.h"

void print_usage(const char*);

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER);

    Cpu* cpu = cpu_create();
    if (cpu == NULL)
        return 1;

    const char* rom_path = argv[1];
    FILE* file;

    file = fopen(rom_path, "rb");
    if (file == NULL) {
        fprintf(stderr, "Failed to open file: %s\n", rom_path);
        cpu_clear(cpu);
        return 1;
    }

    file = load_rom(cpu->ram, file);
    if (file == NULL) {
        cpu_clear(cpu);
        return 1;
    };

    fclose(file);

    uint32_t last_time = SDL_GetTicks();
    float cpu_accumulator = 0.0f;
    float timer_accumulator = 0.0f;

    SDL_Event event;
    int running = 1;
    while (running) {
        uint32_t now = SDL_GetTicks();
        float delta = (now - last_time) / 1000.0f;
        last_time = now;

        if (delta > 0.1f)
            delta = 0.1f;

        cpu_accumulator += delta;
        timer_accumulator += delta;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        float cpu_step = 1.0f / CPU_HZ;
        while (cpu_accumulator >= cpu_step) {
            handle_input(cpu);
            emulate_cycle(cpu);
            cpu_accumulator -= cpu_step;
        }

        float timer_step = 1.0f / TIMER_HZ;
        while (timer_accumulator >= timer_step) {
            update_timers(cpu->timers);
            draw(cpu->display);
            timer_accumulator -= timer_step;
        }
    }

    cpu_clear(cpu);
    return 0;
}

void print_usage(const char* programm_name) {
    printf("Usage: %s <rom_file>\n", programm_name);
}
