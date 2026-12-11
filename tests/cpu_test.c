#include "logic/cpu.h"
#include <stdio.h>
#include <stdint.h>

int tests_passed = 0;
int tests_failed = 0;

#define TEST(name, condition) do {     if (condition) {         tests_passed++;         printf("  [PASS] %s", name);     } else {         tests_failed++;         printf("  [FAIL] %s (line %d)", name, __LINE__);     } } while(0)

// ========== Instruction Encoding Helpers ==========

// A-instruction: @value
uint16_t A_INST(uint16_t value) {
    return value & 0x7FFF;
}

// C-instruction: 111accccccdddjjj
uint16_t C_INST(int a, int comp, int dest, int jump) {
    return 0xE000 | ((a & 1) << 12) | ((comp & 0x3F) << 6) | ((dest & 0x7) << 3) | (jump & 0x7);
}

// ALU comp codes
#define COMP_0      42   // 101010
#define COMP_1      63   // 111111
#define COMP_MINUS1 58   // 111010
#define COMP_D      12   // 001100
#define COMP_A      48   // 110000
#define COMP_NOTD   13   // 001101
#define COMP_NOTA   49   // 110001
#define COMP_MINUSD 15   // 001111
#define COMP_MINUSA 51   // 110011
#define COMP_DPLUS1 31   // 011111
#define COMP_APLUS1 55   // 110111
#define COMP_DMINUS1 14  // 001110
#define COMP_AMINUS1 50  // 110010
#define COMP_DPLUSA  2   // 000010
#define COMP_DMINUSA 19  // 010011
#define COMP_AMINUSD 7   // 000111
#define COMP_DANDA   0   // 000000
#define COMP_DORA    21  // 010101

// Destination codes
#define DEST_NULL 0
#define DEST_M    1
#define DEST_D    2
#define DEST_MD   3
#define DEST_A    4
#define DEST_AM   5
#define DEST_AD   6
#define DEST_AMD  7

// Jump codes
#define JUMP_NULL 0
#define JUMP_JGT  1
#define JUMP_JEQ  2
#define JUMP_JGE  3
#define JUMP_JLT  4
#define JUMP_JNE  5
#define JUMP_JLE  6
#define JUMP_JMP  7

// ========== TESTS ==========

void test_a_instruction() {
    printf("=== Test 1: A-Instruction ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @42
    CPU_clock(&cpu, 0, A_INST(42), 0);
    TEST("A-instruction @42: A = 42", CPU_get_a(&cpu) == 42);
    TEST("A-instruction @42: PC = 1", CPU_get_pc(&cpu) == 1);
    TEST("A-instruction @42: writeM = 0", CPU_writeM(&cpu) == 0);

    // @0xFFFF
    CPU_clock(&cpu, 0, A_INST(0xFFFF), 0);
    TEST("A-instruction @0xFFFF: A = 0x7FFF", CPU_get_a(&cpu) == 0x7FFF);
    TEST("A-instruction @0xFFFF: PC = 2", CPU_get_pc(&cpu) == 2);
}

void test_c_instruction_d_a() {
    printf("=== Test 2: C-Instruction D=A ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @5
    CPU_clock(&cpu, 0, A_INST(5), 0);
    // D=A
    CPU_clock(&cpu, 0, C_INST(0, COMP_A, DEST_D, JUMP_NULL), 0);
    TEST("D=A: D = 5", CPU_get_d(&cpu) == 5);
    TEST("D=A: A = 5", CPU_get_a(&cpu) == 5);
    TEST("D=A: PC = 2", CPU_get_pc(&cpu) == 2);
}

void test_c_instruction_computation() {
    printf("=== Test 3: C-Instruction Computations ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @10
    CPU_clock(&cpu, 0, A_INST(10), 0);
    // D=A (D=10)
    CPU_clock(&cpu, 0, C_INST(0, COMP_A, DEST_D, JUMP_NULL), 0);
    TEST("D=10", CPU_get_d(&cpu) == 10);

    // @3
    CPU_clock(&cpu, 0, A_INST(3), 0);
    // D=D+A (D=10+3=13)
    CPU_clock(&cpu, 0, C_INST(0, COMP_DPLUSA, DEST_D, JUMP_NULL), 0);
    TEST("D=D+A: D = 13", CPU_get_d(&cpu) == 13);

    // D=D-A (D=13-3=10)
    CPU_clock(&cpu, 0, C_INST(0, COMP_DMINUSA, DEST_D, JUMP_NULL), 0);
    TEST("D=D-A: D = 10", CPU_get_d(&cpu) == 10);

    // D=D&A (D=10&3=2)
    CPU_clock(&cpu, 0, C_INST(0, COMP_DANDA, DEST_D, JUMP_NULL), 0);
    TEST("D=D&A: D = 2", CPU_get_d(&cpu) == 2);

    // D=D|A (D=2|3=3)
    CPU_clock(&cpu, 0, C_INST(0, COMP_DORA, DEST_D, JUMP_NULL), 0);
    TEST("D=D|A: D = 3", CPU_get_d(&cpu) == 3);

    // D=-D (D=-3 = 0xFFFD)
    CPU_clock(&cpu, 0, C_INST(0, COMP_MINUSD, DEST_D, JUMP_NULL), 0);
    TEST("D=-D: D = 0xFFFD", CPU_get_d(&cpu) == 0xFFFD);
}

void test_c_instruction_with_m() {
    printf("=== Test 4: C-Instruction with M ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @100
    CPU_clock(&cpu, 0, A_INST(100), 0);
    // D=M (inM = 0x1234)
    CPU_clock(&cpu, 0x1234, C_INST(1, COMP_A, DEST_D, JUMP_NULL), 0);
    TEST("D=M: D = 0x1234", CPU_get_d(&cpu) == 0x1234);
    TEST("D=M: addressM = 100", CPU_addressM(&cpu) == 100);

    // M=D (write D to memory)
    CPU_clock(&cpu, 0, C_INST(0, COMP_D, DEST_M, JUMP_NULL), 0);
    TEST("M=D: outM = 0x1234", CPU_outM(&cpu) == 0x1234);
    TEST("M=D: writeM = 1", CPU_writeM(&cpu) == 1);
    TEST("M=D: addressM = 100", CPU_addressM(&cpu) == 100);
}

void test_c_instruction_dest_a() {
    printf("=== Test 5: C-Instruction Dest=A ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @5
    CPU_clock(&cpu, 0, A_INST(5), 0);
    // D=A (D=5)
    CPU_clock(&cpu, 0, C_INST(0, COMP_A, DEST_D, JUMP_NULL), 0);
    // @3
    CPU_clock(&cpu, 0, A_INST(3), 0);
    // A=D (A=5, overwriting 3)
    CPU_clock(&cpu, 0, C_INST(0, COMP_D, DEST_A, JUMP_NULL), 0);
    TEST("A=D: A = 5", CPU_get_a(&cpu) == 5);
}

void test_jump_jmp() {
    printf("=== Test 6: Jump JMP ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @100
    CPU_clock(&cpu, 0, A_INST(100), 0);
    // D=A (D=100)
    CPU_clock(&cpu, 0, C_INST(0, COMP_A, DEST_D, JUMP_NULL), 0);
    // D;JMP
    CPU_clock(&cpu, 0, C_INST(0, COMP_D, DEST_NULL, JUMP_JMP), 0);
    // PC should load 100, but DFF delay means visible PC is still 3
    TEST("D;JMP: PC before settle = 3", CPU_get_pc(&cpu) == 3);

    // One more cycle to see the jump
    CPU_clock(&cpu, 0, A_INST(0), 0);
    TEST("D;JMP: PC after jump = 100", CPU_get_pc(&cpu) == 100);
}

void test_jump_jeq() {
    printf("=== Test 7: Jump JEQ ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @50
    CPU_clock(&cpu, 0, A_INST(50), 0);
    // D=0
    CPU_clock(&cpu, 0, C_INST(0, COMP_0, DEST_D, JUMP_NULL), 0);
    // D;JEQ (D=0, so jump)
    CPU_clock(&cpu, 0, C_INST(0, COMP_D, DEST_NULL, JUMP_JEQ), 0);
    // Settle
    CPU_clock(&cpu, 0, A_INST(0), 0);
    TEST("D;JEQ (D=0): PC = 50", CPU_get_pc(&cpu) == 50);
}

void test_jump_jgt() {
    printf("=== Test 8: Jump JGT ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @200
    CPU_clock(&cpu, 0, A_INST(200), 0);
    // D=1
    CPU_clock(&cpu, 0, C_INST(0, COMP_1, DEST_D, JUMP_NULL), 0);
    // D;JGT (D=1 > 0, so jump)
    CPU_clock(&cpu, 0, C_INST(0, COMP_D, DEST_NULL, JUMP_JGT), 0);
    // Settle
    CPU_clock(&cpu, 0, A_INST(0), 0);
    TEST("D;JGT (D=1): PC = 200", CPU_get_pc(&cpu) == 200);
}

void test_jump_jlt() {
    printf("=== Test 9: Jump JLT ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @300
    CPU_clock(&cpu, 0, A_INST(300), 0);
    // D=-1
    CPU_clock(&cpu, 0, C_INST(0, COMP_MINUS1, DEST_D, JUMP_NULL), 0);
    // D;JLT (D=-1 < 0, so jump)
    CPU_clock(&cpu, 0, C_INST(0, COMP_D, DEST_NULL, JUMP_JLT), 0);
    // Settle
    CPU_clock(&cpu, 0, A_INST(0), 0);
    TEST("D;JLT (D=-1): PC = 300", CPU_get_pc(&cpu) == 300);
}

void test_jump_no_jump() {
    printf("=== Test 10: No Jump ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @400
    CPU_clock(&cpu, 0, A_INST(400), 0);
    // D=1
    CPU_clock(&cpu, 0, C_INST(0, COMP_1, DEST_D, JUMP_NULL), 0);
    // D;JEQ (D=1 != 0, no jump)
    CPU_clock(&cpu, 0, C_INST(0, COMP_D, DEST_NULL, JUMP_JEQ), 0);
    TEST("D;JEQ (D=1): PC = 3 (no jump)", CPU_get_pc(&cpu) == 3);

    // D;JLT (D=1 > 0, no jump)
    CPU_clock(&cpu, 0, C_INST(0, COMP_D, DEST_NULL, JUMP_JLT), 0);
    TEST("D;JLT (D=1): PC = 4 (no jump)", CPU_get_pc(&cpu) == 4);
}

void test_reset() {
    printf("=== Test 11: Reset ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // @500
    CPU_clock(&cpu, 0, A_INST(500), 0);
    // D=A
    CPU_clock(&cpu, 0, C_INST(0, COMP_A, DEST_D, JUMP_NULL), 0);
    TEST("Before reset: A = 500", CPU_get_a(&cpu) == 500);
    TEST("Before reset: D = 500", CPU_get_d(&cpu) == 500);
    TEST("Before reset: PC = 2", CPU_get_pc(&cpu) == 2);

    // Reset
    CPU_clock(&cpu, 0, A_INST(0), 1);
    // DFF delay: PC still shows old value
    TEST("After reset (delay): PC = 2", CPU_get_pc(&cpu) == 2);

    // Settle
    CPU_clock(&cpu, 0, A_INST(0), 0);
    TEST("After reset settle: PC = 0", CPU_get_pc(&cpu) == 0);
    TEST("After reset: A = 0", CPU_get_a(&cpu) == 0);
}

void test_full_program() {
    printf("=== Test 12: Full Mini Program ===");
    CPU_t cpu;
    CPU_init(&cpu);

    // Program:
    // 0: @5       (A=5)
    // 1: D=A      (D=5)
    // 2: @3       (A=3)
    // 3: D=D+A    (D=8)
    // 4: @0       (A=0)
    // 5: M=D      (M[0]=8)

    CPU_clock(&cpu, 0, A_INST(5), 0);
    TEST("Step 0 @5: A=5", CPU_get_a(&cpu) == 5);

    CPU_clock(&cpu, 0, C_INST(0, COMP_A, DEST_D, JUMP_NULL), 0);
    TEST("Step 1 D=A: D=5", CPU_get_d(&cpu) == 5);

    CPU_clock(&cpu, 0, A_INST(3), 0);
    TEST("Step 2 @3: A=3", CPU_get_a(&cpu) == 3);

    CPU_clock(&cpu, 0, C_INST(0, COMP_DPLUSA, DEST_D, JUMP_NULL), 0);
    TEST("Step 3 D=D+A: D=8", CPU_get_d(&cpu) == 8);

    CPU_clock(&cpu, 0, A_INST(0), 0);
    TEST("Step 4 @0: A=0", CPU_get_a(&cpu) == 0);

    CPU_clock(&cpu, 0, C_INST(0, COMP_D, DEST_M, JUMP_NULL), 0);
    TEST("Step 5 M=D: outM=8", CPU_outM(&cpu) == 8);
    TEST("Step 5 M=D: writeM=1", CPU_writeM(&cpu) == 1);
    TEST("Step 5 M=D: addressM=0", CPU_addressM(&cpu) == 0);
}

int main() {
    printf("============================================");
    printf("           CPU TEST SUITE                   ");
    printf("============================================");

    test_a_instruction();
    test_c_instruction_d_a();
    test_c_instruction_computation();
    test_c_instruction_with_m();
    test_c_instruction_dest_a();
    test_jump_jmp();
    test_jump_jeq();
    test_jump_jgt();
    test_jump_jlt();
    test_jump_no_jump();
    test_reset();
    test_full_program();

    printf("============================================");
    printf("  RESULTS: %d passed, %d failed", tests_passed, tests_failed);
    printf("============================================");

    return tests_failed > 0 ? 1 : 0;
}
