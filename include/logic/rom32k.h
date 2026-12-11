#ifndef ROM32K_H
#define ROM32K_H

#include <stddef.h>
#include <stdint.h>

#define ROM32K_SIZE 32768

typedef struct {
    uint16_t words[ROM32K_SIZE]; // Packed 16-bit instructions (bit 0 = LSB, bit 15 = MSB)
    int length;                  // Number of loaded instructions
} ROM32K_t;

void ROM32K_init(ROM32K_t *rom);
void ROM32K_write_word(ROM32K_t *rom, int addr, uint16_t word);
int  ROM32K_load_hack_file(ROM32K_t *rom, const char *path);
void ROM32K_read(const ROM32K_t *rom, const uint16_t address[15], uint16_t out[16]);

#endif