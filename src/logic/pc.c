#include "logic/pc.h"

void PC_init(PC_t *pc) {
    Register_init(&pc->reg);
    pc->out = 0;
}

void PC_clock(PC_t *pc, uint16_t in, int load, int inc, int reset) {
    // Normalize control signals to 0 or 1
    load = load ? 1 : 0;
    inc = inc ? 1 : 0;
    reset = reset ? 1 : 0;

    // Compute from the register's internal state, not its delayed output.
    uint16_t current = Register_peek(&pc->reg);

    // Compute next state using priority chain:
    // reset > load > inc > keep
    uint16_t next;
    if (reset) {
        next = 0;
    } else if (load) {
        next = in;
    } else if (inc) {
        next = current + 1;  // uint16_t wraps naturally at 65535
    } else {
        next = current;
    }

    // The internal register always updates (load=1)
    Register_clock(&pc->reg, next, 1);

    // pc->out reflects the current visible value (DFF delay)
    pc->out = Register_read(&pc->reg);
}

uint16_t PC_read(PC_t *pc) {
    return pc->out;
}
