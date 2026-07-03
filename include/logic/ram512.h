#ifndef RAM512_H
#define RAM512_H

#include <stdint.h>
#include <stdbool.h>
#include "logic/ram64.h"

/**
 * RAM512 - Memory with 512 registers, each 16-bit wide
 *
 * Built from 8 RAM64 chips
 * Address size: 9 bits (2^9 = 512 registers)
 *   - Lower 6 bits: select register inside RAM64
 *   - Upper 3 bits: select which RAM64
 */

typedef struct {
    RAM64_t ram64s[8];
    uint16_t out;
} RAM512_t;

// Initialize the RAM (all registers to 0)
void RAM512_init(RAM512_t *ram);

// Clock the RAM
// in: 16-bit input value
// load: if 1, write to selected register
// address: 9-bit address (0-511)
void RAM512_clock(RAM512_t *ram, uint16_t in, int load, uint16_t address[9]);

// Read the current output (value at selected address)
uint16_t RAM512_read(RAM512_t *ram);

// Helper: Read a specific register directly (for testing)
// index: 0-511
uint16_t RAM512_read_register(RAM512_t *ram, int index);

#endif // RAM512_H
