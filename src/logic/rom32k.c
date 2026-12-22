#include "logic/rom32k.h"
#include <stdio.h>
#include <string.h>

void ROM32K_init(ROM32K_t *rom) {
    for (int i = 0; i < ROM_SIZE; i++) {
        rom->instructions[i] = 0;
    }
    rom->size = 0;
}

int ROM32K_load(ROM32K_t *rom, const char *filepath) {
    FILE *file = fopen(filepath, "r");
    if (!file) {
        return -1;
    }

    char line[20];
    int index = 0;

    while (fgets(line, sizeof(line), file) && index < ROM_SIZE) {
        // Skip empty lines and comments
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '/' || line[0] == '\0') {
            continue;
        }

        // Parse 16-bit binary string
        uint16_t value = 0;
        for (int i = 0; i < 16 && line[i] != '\n' && line[i] != '\r' && line[i] != '\0'; i++) {
            value = (value << 1) | (line[i] == '1' ? 1 : 0);
        }

        rom->instructions[index] = value;
        index++;
    }

    fclose(file);
    rom->size = index;
    return 0;
}

uint16_t ROM32K_read(ROM32K_t *rom, uint16_t address) {
    return rom->instructions[address];
}

int ROM32K_size(ROM32K_t *rom) {
    return rom->size;
}
