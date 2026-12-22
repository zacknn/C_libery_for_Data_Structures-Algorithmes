#ifndef PC_H
#define PC_H

#include <stdint.h>
#include <stdbool.h>
#include "logic/register.h"

/**
 * Program Counter (PC)
 * A 16-bit counter with reset, load, and increment capabilities.
 *
 * Priority (highest to lowest):
 *   1. reset: out(t+1) = 0
 *   2. load:  out(t+1) = in(t)
 *   3. inc:   out(t+1) = out(t) + 1
 *   4. keep:  out(t+1) = out(t)
 *
 * The PC updates on every clock cycle (internal register load=1).
 * Reads after a clock return the updated PC state.
 */

typedef struct {
    Register_t reg;
    uint16_t out;
} PC_t;

// Initialize PC to 0
void PC_init(PC_t *pc);

// Clock the PC
// in: 16-bit value to load (only used if load=1)
// load: if 1, load in
// inc: if 1, increment current value
// reset: if 1, reset to 0 (highest priority)
void PC_clock(PC_t *pc, uint16_t in, int load, int inc, int reset);

// Read current PC value
uint16_t PC_read(PC_t *pc);

#endif // PC_H
