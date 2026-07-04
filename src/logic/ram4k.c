#include "logic/ram4k.h"
#include "logic/logic_gates.h"
#include <stdint.h>
#include <stdbool.h>

void RAM4K_init(RAM4K_t *ram) {
    for (int i = 0; i < 8; i++) {
        RAM512_init(&ram->ram512s[i]);
    }
    ram->out = 0;
}

void RAM4K_clock(RAM4K_t *ram, uint16_t in, int load, uint16_t address[12]) {
    load = load ? 1 : 0;

    // Lower 9 bits: address inside each RAM512
    uint16_t addr_low[9] = {
        address[0], address[1], address[2],
        address[3], address[4], address[5],
        address[6], address[7], address[8]
    };

    // Upper 3 bits: select which RAM512
    uint16_t addr_high[3] = {address[9], address[10], address[11]};

    // DMux8Way: send load signal to ONLY the selected RAM512
    int load_signals[8];
    DMux8Way(load, addr_high,
             &load_signals[0], &load_signals[1],
             &load_signals[2], &load_signals[3],
             &load_signals[4], &load_signals[5],
             &load_signals[6], &load_signals[7]);

    // Clock all 8 RAM512s (only selected one gets load=1)
    for (int i = 0; i < 8; i++) {
        RAM512_clock(&ram->ram512s[i], in, load_signals[i], addr_low);
    }

    // Select output from the addressed RAM512
    int ram512_index = addr_high[0] | (addr_high[1] << 1) | (addr_high[2] << 2);

    switch (ram512_index) {
        case 0: ram->out = RAM512_read(&ram->ram512s[0]); break;
        case 1: ram->out = RAM512_read(&ram->ram512s[1]); break;
        case 2: ram->out = RAM512_read(&ram->ram512s[2]); break;
        case 3: ram->out = RAM512_read(&ram->ram512s[3]); break;
        case 4: ram->out = RAM512_read(&ram->ram512s[4]); break;
        case 5: ram->out = RAM512_read(&ram->ram512s[5]); break;
        case 6: ram->out = RAM512_read(&ram->ram512s[6]); break;
        case 7: ram->out = RAM512_read(&ram->ram512s[7]); break;
        default: ram->out = 0; break;
    }
}

uint16_t RAM4K_read(RAM4K_t *ram) {
    return ram->out;
}

uint16_t RAM4K_read_register(RAM4K_t *ram, int index) {
    if (index < 0 || index >= 4096) {
        return 0;
    }
    int ram512_index = index / 512;
    int inner_index = index % 512;
    return RAM512_read_register(&ram->ram512s[ram512_index], inner_index);
}
