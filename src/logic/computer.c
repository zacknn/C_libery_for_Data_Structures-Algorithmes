#include "logic/computer.h"

void Computer_init(Computer_t *comp) {
    CPU_init(&comp->cpu);
    Memory_init(&comp->memory);
    ROM32K_init(&comp->rom);
    comp->reset = 0;
}

int Computer_load(Computer_t *comp, const char *filepath) {
    return ROM32K_load(&comp->rom, filepath);
}

void Computer_tick(Computer_t *comp) {
    // Step 1: CPU reads instruction from ROM at current PC
    uint16_t pc = CPU_get_pc(&comp->cpu);
    uint16_t instruction = ROM32K_read(&comp->rom, pc);

    // Step 2: CPU reads memory at addressM
    uint16_t addressM = CPU_addressM(&comp->cpu);
    uint16_t address[15];
    for (int i = 0; i < 15; i++) {
        address[i] = (addressM >> i) & 1;
    }
    Memory_clock(&comp->memory, 0, 0, address);
    uint16_t inM = Memory_read(&comp->memory);

    // Step 3: Clock the CPU
    CPU_clock(&comp->cpu, inM, instruction, comp->reset);

    // Step 4: Clock memory with CPU outputs
    uint16_t outM = CPU_outM(&comp->cpu);
    int writeM = CPU_writeM(&comp->cpu);
    addressM = CPU_addressM(&comp->cpu);
    for (int i = 0; i < 15; i++) {
        address[i] = (addressM >> i) & 1;
    }
    Memory_clock(&comp->memory, outM, writeM, address);
}

void Computer_run(Computer_t *comp, int cycles) {
    for (int i = 0; i < cycles; i++) {
        Computer_tick(comp);
    }
}

uint16_t Computer_get_pc(Computer_t *comp) {
    return CPU_get_pc(&comp->cpu);
}

uint16_t Computer_get_a(Computer_t *comp) {
    return CPU_get_a(&comp->cpu);
}

uint16_t Computer_get_d(Computer_t *comp) {
    return CPU_get_d(&comp->cpu);
}

uint16_t Computer_get_outM(Computer_t *comp) {
    return CPU_outM(&comp->cpu);
}

uint16_t Computer_get_addressM(Computer_t *comp) {
    return CPU_addressM(&comp->cpu);
}

int Computer_get_writeM(Computer_t *comp) {
    return CPU_writeM(&comp->cpu);
}

uint16_t Computer_get_instruction(Computer_t *comp) {
    uint16_t pc = CPU_get_pc(&comp->cpu);
    return ROM32K_read(&comp->rom, pc);
}

uint16_t *Computer_get_screen(Computer_t *comp) {
    return Memory_get_screen(&comp->memory);
}

void Computer_set_keyboard(Computer_t *comp, uint16_t key) {
    Memory_set_keyboard(&comp->memory, key);
}

uint16_t Computer_read_memory(Computer_t *comp, int addr) {
    return Memory_read_direct(&comp->memory, addr);
}
