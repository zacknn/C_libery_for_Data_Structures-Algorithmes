#include "logic/computer.h"
#include <stdio.h>
#include <stdint.h>

int tests_passed = 0;
int tests_failed = 0;

#define TEST(name, condition) do {     if (condition) {         tests_passed++;         printf("  [PASS] %s\n", name);     } else {         tests_failed++;         printf("  [FAIL] %s (line %d)\n", name, __LINE__);     } } while(0)

// ==================== TEST 1: Init ====================
void test_init() {
    printf("=== Test 1: Initialization ===\n");
    Computer_t comp;
    Computer_init(&comp);

    TEST("PC = 0", Computer_get_pc(&comp) == 0);
    TEST("A = 0", Computer_get_a(&comp) == 0);
    TEST("D = 0", Computer_get_d(&comp) == 0);
    TEST("writeM = 0", Computer_get_writeM(&comp) == 0);
}

// ==================== TEST 2: Load Program ====================
void test_load() {
    printf("=== Test 2: Load Program ===\n");
    Computer_t comp;
    Computer_init(&comp);

    int result = Computer_load(&comp, "tests/test_prog.hack");
    TEST("Load succeeded", result == 0);
    TEST("ROM has 6 instructions", ROM32K_size(&comp.rom) == 6);
}

// ==================== TEST 3: Run Program ====================
void test_run_program() {
    printf("=== Test 3: Run Program (5+3=8 at RAM[0]) ===\n");
    Computer_t comp;
    Computer_init(&comp);

    int result = Computer_load(&comp, "tests/test_prog.hack");
    if (result != 0) {
        printf("  [SKIP] Could not load tests/test_prog.hack\n");
        return;
    }

    // Program:
    // 0: @5       -> A=5
    // 1: D=A      -> D=5
    // 2: @3       -> A=3
    // 3: D=D+A    -> D=8
    // 4: @0       -> A=0
    // 5: M=D      -> RAM[0]=8

    printf("  Running 20 cycles...\n");
    for (int cycle = 0; cycle < 20; cycle++) {
        uint16_t pc = Computer_get_pc(&comp);
        uint16_t a = Computer_get_a(&comp);
        uint16_t d = Computer_get_d(&comp);
        uint16_t instr = Computer_get_instruction(&comp);

        Computer_tick(&comp);

        // Print every few cycles
        if (cycle < 12) {
            printf("    Cycle %2d: PC=%d instr=0x%04X A=0x%04X D=0x%04X\n", cycle, pc, instr, a, d);
        }
    }

    // Check result: RAM[0] should be 8
    uint16_t ram0 = Computer_read_memory(&comp, 0);
    TEST("RAM[0] = 8", ram0 == 8);

    uint16_t a = Computer_get_a(&comp);
    uint16_t d = Computer_get_d(&comp);
    TEST("A = 0", a == 0);
    TEST("D = 8", d == 8);
}

// ==================== TEST 4: Reset ====================
void test_reset() {
    printf("=== Test 4: Reset ===\n");
    Computer_t comp;
    Computer_init(&comp);
    Computer_load(&comp, "tests/test_prog.hack");

    // Run a few cycles
    Computer_run(&comp, 5);
    uint16_t pc_before = Computer_get_pc(&comp);
    TEST("PC advanced", pc_before > 0);

    // Reset
    comp.reset = 1;
    Computer_tick(&comp);
    Computer_tick(&comp);
    comp.reset = 0;

    uint16_t pc_after = Computer_get_pc(&comp);
    TEST("PC reset to 0", pc_after == 0);
}

// ==================== TEST 5: Screen Write ====================
void test_screen_write() {
    printf("=== Test 5: Screen Write via Program ===\n");
    Computer_t comp;
    Computer_init(&comp);

    // Manual: write to screen address 16384
    uint16_t addr[15];
    for (int i = 0; i < 15; i++) addr[i] = 0;
    addr[14] = 1;  // 16384 = 0b100000000000000

    // Write 0xFFFF to screen
    Memory_clock(&comp.memory, 0xFFFF, 1, addr);

    uint16_t screen_val = Computer_read_memory(&comp, 16384);
    TEST("Screen[0] = 0xFFFF", screen_val == 0xFFFF);
}

// ==================== TEST 6: Keyboard Read ====================
void test_keyboard() {
    printf("=== Test 6: Keyboard Input ===\n");
    Computer_t comp;
    Computer_init(&comp);

    Computer_set_keyboard(&comp, 65);  // 'A'

    uint16_t addr[15];
    for (int i = 0; i < 15; i++) addr[i] = 0;
    addr[14] = 1;
    addr[13] = 1;  // 24576

    Memory_clock(&comp.memory, 0, 0, addr);
    uint16_t key = Memory_read(&comp.memory);
    TEST("Keyboard = 65", key == 65);
}

int main() {
    printf("============================================\n");
    printf("         COMPUTER TEST SUITE                \n");
    printf("============================================\n");

    test_init();
    test_load();
    test_run_program();
    test_reset();
    test_screen_write();
    test_keyboard();

    printf("============================================\n");
    printf("  RESULTS: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("============================================\n");

    return tests_failed > 0 ? 1 : 0;
}
