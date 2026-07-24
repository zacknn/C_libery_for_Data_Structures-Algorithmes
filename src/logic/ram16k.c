#include "logic/ram16k.h"
#include "logic/logic_gates.h"
#include <stdint.h>
#include <stdbool.h>

void RAM16K_init(RAM16K_t *ram) {
    for (int i = 0; i < 4; i++) {
        RAM4K_init(&ram->ram4ks[i]);
    }
    ram->out = 0;
}

void RAM16K_clock(RAM16K_t *ram, uint16_t in, int load, uint16_t address[14]) {
    load = load ? 1 : 0;

    // Lower 12 bits: address inside each RAM4K
    uint16_t addr_low[12] = {
        address[0],  address[1],  address[2],  address[3],
        address[4],  address[5],  address[6],  address[7],
        address[8],  address[9],  address[10], address[11]
    };

    // Upper 2 bits: select which RAM4K
    uint16_t addr_high[2] = {address[12], address[13]};

    // DMux4Way: send load signal to ONLY the selected RAM4K
    int load_signals[4];
    DMux4Way(load, addr_high,
             &load_signals[0], &load_signals[1],
             &load_signals[2], &load_signals[3]);

    // Clock all 4 RAM4Ks (only selected one gets load=1)
    for (int i = 0; i < 4; i++) {
        RAM4K_clock(&ram->ram4ks[i], in, load_signals[i], addr_low);
    }

    // Select output from the addressed RAM4K
    int ram4k_index = addr_high[0] | (addr_high[1] << 1);

    switch (ram4k_index) {
        case 0: ram->out = RAM4K_read(&ram->ram4ks[0]); break;
        case 1: ram->out = RAM4K_read(&ram->ram4ks[1]); break;
        case 2: ram->out = RAM4K_read(&ram->ram4ks[2]); break;
        case 3: ram->out = RAM4K_read(&ram->ram4ks[3]); break;
        default: ram->out = 0; break;
    }
}

uint16_t RAM16K_read(RAM16K_t *ram) {
    return ram->out;
}

uint16_t RAM16K_read_register(RAM16K_t *ram, int index) {
    if (index < 0 || index >= 16384) {
        return 0;
    }
    int ram4k_index = index / 4096;
    int inner_index = index % 4096;
    return RAM4K_read_register(&ram->ram4ks[ram4k_index], inner_index);
}
