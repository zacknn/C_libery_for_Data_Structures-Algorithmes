#include "logic/rom32k.h"
#include <stdio.h>
#include <string.h>

static int addr15_to_int(const uint16_t address[15]) {
    int val = 0;
    for (int i = 0; i < 15; i++) {
        if (address[i] & 1) {
            val |= (1 << i);
        }
    }
    return val;
}

static void word_to_bits16(uint16_t word, uint16_t out[16]) {
    for (int i = 0; i < 16; i++) {
        out[i] = (word >> i) & 1;
    }
}

void ROM32K_init(ROM32K_t *rom) {
    memset(rom->words, 0, sizeof(rom->words));
    rom->length = 0;
}

void ROM32K_write_word(ROM32K_t *rom, int addr, uint16_t word) {
    if (addr < 0 || addr >= ROM32K_SIZE) return;
    rom->words[addr] = word;
    if (addr + 1 > rom->length) {
        rom->length = addr + 1;
    }
}

int ROM32K_load_hack_file(ROM32K_t *rom, const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) return -1;

    ROM32K_init(rom);
    char line[128];
    int idx = 0;

    while (fgets(line, sizeof(line), fp) && idx < ROM32K_SIZE) {
        uint16_t word = 0;
        int bit_count = 0;

        for (size_t i = 0; line[i] != '\0'; i++) {
            if (line[i] == '0' || line[i] == '1') {
                if (bit_count < 16) {
                    // First char on line is MSB (bit 15), 16th char is LSB (bit 0)
                    int bit_pos = 15 - bit_count;
                    if (line[i] == '1') {
                        word |= (uint16_t)(1U << bit_pos);
                    }
                    bit_count++;
                }
            }
        }

        if (bit_count == 16) {
            rom->words[idx++] = word;
        }
    }

    rom->length = idx;
    fclose(fp);
    return idx;
}

void ROM32K_read(const ROM32K_t *rom, const uint16_t address[15], uint16_t out[16]) {
    int idx = addr15_to_int(address);
    uint16_t word = (idx >= 0 && idx < ROM32K_SIZE) ? rom->words[idx] : 0;
    word_to_bits16(word, out);
}