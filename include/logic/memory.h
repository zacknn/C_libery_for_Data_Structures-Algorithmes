#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>
#include "logic/ram16k.h"

/**
 * Memory: RAM16K + Screen + Keyboard
 *
 * Address map (15-bit):
 *   0-16383:     RAM16K (general purpose memory)
 *   16384-24575: Screen memory (8192 words = 256 rows x 512 pixels)
 *   24576:       Keyboard (1 word, read-only from CPU)
 */

#define SCREEN_BASE     16384
#define SCREEN_SIZE     8192
#define KEYBOARD_ADDR   24576
#define MEMORY_SIZE     24577

typedef struct {
    RAM16K_t ram;
    uint16_t screen[SCREEN_SIZE];
    uint16_t keyboard;
    uint16_t out;
} Memory_t;

void Memory_init(Memory_t *mem);

// Clock the memory
// in: 16-bit value to write
// load: if 1, write to address
// address: 15-bit address
void Memory_clock(Memory_t *mem, uint16_t in, int load, uint16_t address[15]);

// Read current output
uint16_t Memory_read(Memory_t *mem);

// Direct access for testing / external use
uint16_t *Memory_get_screen(Memory_t *mem);
void Memory_set_keyboard(Memory_t *mem, uint16_t key);
uint16_t Memory_read_direct(Memory_t *mem, int addr);

#endif // MEMORY_H
