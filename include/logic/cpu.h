#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include "logic/register.h"
#include "logic/pc.h"
#include "logic/alu.h"

/**
 * Hack CPU
 *
 * Inputs:
 *   inM[16]: value from memory (M register)
 *   instruction[16]: current instruction from ROM
 *   reset: reset signal
 *
 * Outputs:
 *   outM[16]: value to write to memory
 *   addressM[15]: memory address (lower 15 bits of A register)
 *   writeM: memory write signal
 *
 * Instruction formats:
 *   A-instruction: 0vvvvvvvvvvvvvvv (load 15-bit value into A)
 *   C-instruction: 111accccccdddjjj
 *     a: select A (0) or M (1) as ALU y-input
 *     cccccc: ALU computation control bits
 *     ddd: destination (d1=A, d2=D, d3=M)
 *     jjj: jump control (j1=lt, j2=eq, j3=gt)
 */

typedef struct {
    Register_t a_reg;   // A register
    Register_t d_reg;   // D register
    PC_t pc;            // Program counter
    uint16_t outM;      // Memory output value
    uint16_t addressM;  // Memory address
    int writeM;         // Memory write signal
} CPU_t;

void CPU_init(CPU_t *cpu);

// Clock the CPU
// inM: value from memory at addressM
// instruction: 16-bit instruction from ROM
// reset: if 1, reset PC to 0
void CPU_clock(CPU_t *cpu, uint16_t inM, uint16_t instruction, int reset);

// Read outputs (combinational, no delay)
uint16_t CPU_outM(CPU_t *cpu);
uint16_t CPU_addressM(CPU_t *cpu);
int CPU_writeM(CPU_t *cpu);

// Read internal state (for testing)
uint16_t CPU_get_a(CPU_t *cpu);
uint16_t CPU_get_d(CPU_t *cpu);
uint16_t CPU_get_pc(CPU_t *cpu);

#endif // CPU_H
