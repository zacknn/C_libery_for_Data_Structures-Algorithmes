#ifndef COMPUTER_H
#define COMPUTER_H

#include <stdint.h>
#include "logic/cpu.h"
#include "logic/memory.h"
#include "logic/rom32k.h"

/**
 * Computer - Top-level Hack Computer
 *
 * Wires together: CPU + Memory + ROM32K
 *
 * The computer runs by calling Computer_tick() repeatedly.
 * Each tick = one clock cycle.
 */

typedef struct {
    CPU_t cpu;
    Memory_t memory;
    ROM32K_t rom;
    int reset;
} Computer_t;

// Initialize the computer (all chips to 0)
void Computer_init(Computer_t *comp);

// Load a .hack program into ROM
// Returns 0 on success, -1 on failure
int Computer_load(Computer_t *comp, const char *filepath);

// Run one clock cycle
void Computer_tick(Computer_t *comp);

// Run N clock cycles
void Computer_run(Computer_t *comp, int cycles);

// Getters for debugging / display
uint16_t Computer_get_pc(Computer_t *comp);
uint16_t Computer_get_a(Computer_t *comp);
uint16_t Computer_get_d(Computer_t *comp);
uint16_t Computer_get_outM(Computer_t *comp);
uint16_t Computer_get_addressM(Computer_t *comp);
int Computer_get_writeM(Computer_t *comp);
uint16_t Computer_get_instruction(Computer_t *comp);
uint16_t *Computer_get_screen(Computer_t *comp);
void Computer_set_keyboard(Computer_t *comp, uint16_t key);
uint16_t Computer_read_memory(Computer_t *comp, int addr);

#endif // COMPUTER_H
