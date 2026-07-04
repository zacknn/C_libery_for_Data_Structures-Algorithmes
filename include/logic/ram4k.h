#ifndef RAM4K_H
#define RAM4K_H

#include <stdint.h>
#include <stdbool.h>
#include "logic/ram512.h"

/**
 * RAM4K - Memory with 4096 registers, each 16-bit wide
 *
 * Built from 8 RAM512 chips
 * Address size: 12 bits (2^12 = 4096 registers)
 *   - Lower 9 bits: select register inside RAM512
 *   - Upper 3 bits: select which RAM512
 */

typedef struct {
    RAM512_t ram512s[8];
    uint16_t out;
} RAM4K_t;

// Initialize the RAM (all registers to 0)
void RAM4K_init(RAM4K_t *ram);

// Clock the RAM
// in: 16-bit input value
// load: if 1, write to selected register
// address: 12-bit address (0-4095)
void RAM4K_clock(RAM4K_t *ram, uint16_t in, int load, uint16_t address[12]);

// Read the current output (value at selected address)
uint16_t RAM4K_read(RAM4K_t *ram);

// Helper: Read a specific register directly (for testing)
// index: 0-4095
uint16_t RAM4K_read_register(RAM4K_t *ram, int index);

#endif // RAM4K_H
