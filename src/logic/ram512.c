#include "logic/ram512.h"
#include "logic/logic_gates.h"
#include <stdint.h>
#include <stdbool.h>

void RAM512_init(RAM512_t *ram) {
    for (int i = 0; i < 8; i++) {
        RAM64_init(&ram->ram64s[i]);
    }
    ram->out = 0;
}

void RAM512_clock(RAM512_t *ram, uint16_t in, int load, uint16_t address[9]) {
    load = load ? 1 : 0;

    // Lower 6 bits: address inside each RAM64
    uint16_t addr_low[6] = {
        address[0], address[1], address[2],
        address[3], address[4], address[5]
    };

    // Upper 3 bits: select which RAM64
    uint16_t addr_high[3] = {address[6], address[7], address[8]};

    // DMux8Way: send load signal to ONLY the selected RAM64
    int load_signals[8];
    DMux8Way(load, addr_high,
             &load_signals[0], &load_signals[1],
             &load_signals[2], &load_signals[3],
             &load_signals[4], &load_signals[5],
             &load_signals[6], &load_signals[7]);

    // Clock all 8 RAM64s (only selected one gets load=1)
    for (int i = 0; i < 8; i++) {
        RAM64_clock(&ram->ram64s[i], in, load_signals[i], addr_low);
    }

    // Select output from the addressed RAM64
    int ram64_index = addr_high[0] | (addr_high[1] << 1) | (addr_high[2] << 2);

    switch (ram64_index) {
        case 0: ram->out = RAM64_read(&ram->ram64s[0]); break;
        case 1: ram->out = RAM64_read(&ram->ram64s[1]); break;
        case 2: ram->out = RAM64_read(&ram->ram64s[2]); break;
        case 3: ram->out = RAM64_read(&ram->ram64s[3]); break;
        case 4: ram->out = RAM64_read(&ram->ram64s[4]); break;
        case 5: ram->out = RAM64_read(&ram->ram64s[5]); break;
        case 6: ram->out = RAM64_read(&ram->ram64s[6]); break;
        case 7: ram->out = RAM64_read(&ram->ram64s[7]); break;
        default: ram->out = 0; break;
    }
}

uint16_t RAM512_read(RAM512_t *ram) {
    return ram->out;
}

uint16_t RAM512_read_register(RAM512_t *ram, int index) {
    if (index < 0 || index >= 512) {
        return 0;
    }
    int ram64_index = index / 64;
    int inner_index = index % 64;
    return RAM64_read_register(&ram->ram64s[ram64_index], inner_index);
}
