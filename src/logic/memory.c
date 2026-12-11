#include "logic/memory.h"

void Memory_init(Memory_t *mem) {
    RAM16K_init(&mem->ram);
    for (int i = 0; i < SCREEN_SIZE; i++) {
        mem->screen[i] = 0;
    }
    mem->keyboard = 0;
    mem->out = 0;
}

void Memory_clock(Memory_t *mem, uint16_t in, int load, uint16_t address[15]) {
    load = load ? 1 : 0;

    // Convert 15-bit address to integer
    int addr = 0;
    for (int i = 0; i < 15; i++) {
        addr |= (address[i] << i);
    }

    if (addr < SCREEN_BASE) {
        // RAM16K region (0-16383)
        uint16_t ram_addr[14];
        for (int i = 0; i < 14; i++) {
            ram_addr[i] = address[i];
        }
        RAM16K_clock(&mem->ram, in, load, ram_addr);
        mem->out = RAM16K_read(&mem->ram);

    } else if (addr < KEYBOARD_ADDR) {
        // Screen region (16384-24575)
        int screen_index = addr - SCREEN_BASE;
        if (load) {
            mem->screen[screen_index] = in;
        }
        mem->out = mem->screen[screen_index];

    } else {
        // Keyboard (24576)
        // Read-only from CPU perspective
        mem->out = mem->keyboard;
    }
}

uint16_t Memory_read(Memory_t *mem) {
    return mem->out;
}

uint16_t *Memory_get_screen(Memory_t *mem) {
    return mem->screen;
}

void Memory_set_keyboard(Memory_t *mem, uint16_t key) {
    mem->keyboard = key;
}

uint16_t Memory_read_direct(Memory_t *mem, int addr) {
    if (addr < 0 || addr >= MEMORY_SIZE) {
        return 0;
    }
    if (addr < SCREEN_BASE) {
        return RAM16K_read_register(&mem->ram, addr);
    } else if (addr < KEYBOARD_ADDR) {
        return mem->screen[addr - SCREEN_BASE];
    } else {
        return mem->keyboard;
    }
}
