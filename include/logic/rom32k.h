#ifndef ROM32K_H
#define ROM32K_H

#include <stdint.h>

/**
 * ROM32K - Read-Only Memory with 32768 16-bit instructions
 *
 * Loads instructions from a .hack file (text format: one 16-bit binary per line)
 */

#define ROM_SIZE 32768

typedef struct {
    uint16_t instructions[ROM_SIZE];
    int size;  // number of loaded instructions
} ROM32K_t;

void ROM32K_init(ROM32K_t *rom);

// Load a .hack file into ROM
// Returns 0 on success, -1 on failure
int ROM32K_load(ROM32K_t *rom, const char *filepath);

// Read instruction at address
uint16_t ROM32K_read(ROM32K_t *rom, uint16_t address);

// Get number of loaded instructions
int ROM32K_size(ROM32K_t *rom);

#endif // ROM32K_H
