#include "logic/cpu.h"

static void word_to_bits(uint16_t word, uint16_t bits[16]) {
    for (int i = 0; i < 16; i++) {
        bits[i] = (word >> i) & 1u;
    }
}

static uint16_t bits_to_word(const uint16_t bits[16]) {
    uint16_t word = 0;
    for (int i = 0; i < 16; i++) {
        word |= (uint16_t)(bits[i] & 1u) << i;
    }
    return word;
}

static uint16_t cpu_alu(uint16_t x, uint16_t y, int comp, int *zr, int *ng) {
    uint16_t x_bits[16];
    uint16_t y_bits[16];
    uint16_t out_bits[16];
    word_to_bits(x, x_bits);
    word_to_bits(y, y_bits);

    ALU(x_bits, y_bits, (comp >> 5) & 1, (comp >> 4) & 1,
        (comp >> 3) & 1, (comp >> 2) & 1, (comp >> 1) & 1,
        comp & 1, out_bits, zr, ng);

    return bits_to_word(out_bits);
}

void CPU_init(CPU_t *cpu) {
    Register_init(&cpu->a_reg);
    Register_init(&cpu->d_reg);
    PC_init(&cpu->pc);
    cpu->outM = 0;
    cpu->addressM = 0;
    cpu->writeM = 0;
}

void CPU_clock(CPU_t *cpu, uint16_t inM, uint16_t instruction, int reset) {
    reset = reset ? 1 : 0;

    // Read current register states (using peek for computation)
    uint16_t a_val = Register_peek(&cpu->a_reg);
    uint16_t d_val = Register_peek(&cpu->d_reg);

    // Determine instruction type
    int is_c = (instruction >> 15) & 1;

    uint16_t next_a = a_val;
    uint16_t next_d = d_val;
    int load_a = 0;
    int load_d = 0;
    uint16_t alu_out = 0;
    int alu_zr = 0;
    int alu_ng = 0;

    if (!is_c) {
        // A-instruction: @value
        next_a = instruction & 0x7FFF;  // lower 15 bits
        load_a = 1;
        // D unchanged
        cpu->outM = 0;
        cpu->writeM = 0;

    } else {
        // C-instruction: 111accccccdddjjj
        int a = (instruction >> 12) & 1;
        int comp = (instruction >> 6) & 0x3F;   // bits [11:6]
        int dest = (instruction >> 3) & 0x7;    // bits [5:3]
        // int jump = instruction & 0x7;        // bits [2:0]

        // ALU inputs: x = D, y = A or M
        uint16_t y = a ? inM : a_val;

        alu_out = cpu_alu(d_val, y, comp, &alu_zr, &alu_ng);

        // Destination bits
        load_a = (dest >> 2) & 1;   // d1
        load_d = (dest >> 1) & 1;   // d2
        int writeM_bit = dest & 1;   // d3

        if (load_a) next_a = alu_out;
        if (load_d) next_d = alu_out;

        // Outputs
        cpu->outM = alu_out;
        cpu->writeM = writeM_bit;
    }

    // addressM is always lower 15 bits of current A
    cpu->addressM = a_val & 0x7FFF;

    // Jump logic (only for C-instructions)
    int load_pc = 0;
    if (is_c) {
        int j1 = (instruction >> 2) & 1;  // jump if < 0
        int j2 = (instruction >> 1) & 1;  // jump if == 0
        int j3 = instruction & 1;          // jump if > 0

        int lt = alu_ng && j1;
        int eq = alu_zr && j2;
        int gt = !alu_ng && !alu_zr && j3;
        load_pc = lt || eq || gt;
    }

    // PC control
    int pc_inc = !load_pc && !reset;   // increment if not jumping and not reset
    int pc_load = load_pc && !reset;   // load A if jumping and not reset

    // Clock the registers
    Register_clock(&cpu->a_reg, next_a, load_a);
    Register_clock(&cpu->d_reg, next_d, load_d);
    PC_clock(&cpu->pc, a_val, pc_load, pc_inc, reset);
}

uint16_t CPU_outM(CPU_t *cpu) {
    return cpu->outM;
}

uint16_t CPU_addressM(CPU_t *cpu) {
    return cpu->addressM;
}

int CPU_writeM(CPU_t *cpu) {
    return cpu->writeM;
}

uint16_t CPU_get_a(CPU_t *cpu) {
    return Register_peek(&cpu->a_reg);
}

uint16_t CPU_get_d(CPU_t *cpu) {
    return Register_peek(&cpu->d_reg);
}

uint16_t CPU_get_pc(CPU_t *cpu) {
    return PC_read(&cpu->pc);
}
