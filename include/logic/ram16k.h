#ifndef RAM16K_H
#define RAM16K_H

#include <stdint.h>
#include <stdbool.h>
#include "logic/ram4k.h"

/**
 * RAM16K - Memory with 16384 registers, each 16-bit wide
 *
 * Built from 4 RAM4K chips
 * Address size: 14 bits (2^14 = 16384 registers)
 *   - Lower 12 bits: select register inside RAM4K
 *   - Upper 2 bits: select which RAM4K
 */

typedef struct {
    RAM4K_t ram4ks[4];
    uint16_t out;
} RAM16K_t;

// Initialize the RAM (all registers to 0)
void RAM16K_init(RAM16K_t *ram);

// Clock the RAM
// in: 16-bit input value
// load: if 1, write to selected register
// address: 14-bit address (0-16383)
void RAM16K_clock(RAM16K_t *ram, uint16_t in, int load, uint16_t address[14]);

// Read the current output (value at selected address)
uint16_t RAM16K_read(RAM16K_t *ram);

// Helper: Read a specific register directly (for testing)
// index: 0-16383
uint16_t RAM16K_read_register(RAM16K_t *ram, int index);

#endif // RAM16K_H
