#include "logic/pc.h"
#include <stdio.h>
#include <stdint.h>

int tests_passed = 0;
int tests_failed = 0;

#define TEST(name, condition) do { \
    if (condition) { \
        tests_passed++; \
        printf("  [PASS] %s\n", name); \
    } else { \
        tests_failed++; \
        printf("  [FAIL] %s (line %d)\n", name, __LINE__); \
    } \
} while (0)

// ==================== TEST 1: Init ====================
void test_init() {
    printf("\n=== Test 1: Initialization ===\n");
    PC_t pc;
    PC_init(&pc);
    TEST("PC init = 0", PC_read(&pc) == 0);
}

// ==================== TEST 2: Keep ====================
void test_keep() {
    printf("\n=== Test 2: Keep (no inc, no load, no reset) ===\n");
    PC_t pc;
    PC_init(&pc);

    // Clock with all controls = 0
    PC_clock(&pc, 0xFFFF, 0, 0, 0);
    TEST("Keep: still 0", PC_read(&pc) == 0);

    // Load a value first
    PC_clock(&pc, 0x1234, 1, 0, 0);
    PC_clock(&pc, 0x0000, 0, 0, 0);  // keep to let it appear
    TEST("After load+keep: 0x1234", PC_read(&pc) == 0x1234);

    // Now keep
    PC_clock(&pc, 0x0000, 0, 0, 0);
    TEST("Keep again: still 0x1234", PC_read(&pc) == 0x1234);
}

// ==================== TEST 3: Increment ====================
void test_increment() {
    printf("\n=== Test 3: Increment ===\n");
    PC_t pc;
    PC_init(&pc);

    // inc from 0: stores 1, but visible value is still 0 (delay)
    PC_clock(&pc, 0, 0, 1, 0);
    TEST("After inc from 0 (delay): still 0", PC_read(&pc) == 0);

    // keep to see the incremented value
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("After keep: 1", PC_read(&pc) == 1);

    // inc again
    PC_clock(&pc, 0, 0, 1, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("After second inc: 2", PC_read(&pc) == 2);

    // inc again
    PC_clock(&pc, 0, 0, 1, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("After third inc: 3", PC_read(&pc) == 3);
}

// ==================== TEST 4: Load ====================
void test_load() {
    printf("\n=== Test 4: Load ===\n");
    PC_t pc;
    PC_init(&pc);

    // Load 0xABCD
    PC_clock(&pc, 0xABCD, 1, 0, 0);
    TEST("After load (delay): still 0", PC_read(&pc) == 0);

    PC_clock(&pc, 0, 0, 0, 0);
    TEST("After keep: 0xABCD", PC_read(&pc) == 0xABCD);

    // Load another value
    PC_clock(&pc, 0x5678, 1, 0, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("After second load: 0x5678", PC_read(&pc) == 0x5678);
}

// ==================== TEST 5: Reset ====================
void test_reset() {
    printf("\n=== Test 5: Reset ===\n");
    PC_t pc;
    PC_init(&pc);

    // First load a value
    PC_clock(&pc, 0xDEAD, 1, 0, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("Loaded value: 0xDEAD", PC_read(&pc) == 0xDEAD);

    // Reset
    PC_clock(&pc, 0, 0, 0, 1);
    TEST("After reset (delay): still 0xDEAD", PC_read(&pc) == 0xDEAD);

    PC_clock(&pc, 0, 0, 0, 0);
    TEST("After keep: 0", PC_read(&pc) == 0);
}

// ==================== TEST 6: Priority - reset overrides load ====================
void test_priority_reset_over_load() {
    printf("\n=== Test 6: Priority - reset overrides load ===\n");
    PC_t pc;
    PC_init(&pc);

    // Both reset=1 and load=1: reset wins
    PC_clock(&pc, 0xFFFF, 1, 0, 1);
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("reset+load -> reset wins: 0", PC_read(&pc) == 0);
}

// ==================== TEST 7: Priority - reset overrides inc ====================
void test_priority_reset_over_inc() {
    printf("\n=== Test 7: Priority - reset overrides inc ===\n");
    PC_t pc;
    PC_init(&pc);

    // Load 5 first
    PC_clock(&pc, 5, 1, 0, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("Loaded 5", PC_read(&pc) == 5);

    // Both reset=1 and inc=1: reset wins
    PC_clock(&pc, 0, 0, 1, 1);
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("reset+inc -> reset wins: 0", PC_read(&pc) == 0);
}

// ==================== TEST 8: Priority - load overrides inc ====================
void test_priority_load_over_inc() {
    printf("\n=== Test 8: Priority - load overrides inc ===\n");
    PC_t pc;
    PC_init(&pc);

    // load + inc: load wins
    PC_clock(&pc, 0xBEEF, 1, 1, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("load+inc -> load wins: 0xBEEF", PC_read(&pc) == 0xBEEF);
}

// ==================== TEST 9: Overflow ====================
void test_overflow() {
    printf("\n=== Test 9: 16-bit Overflow ===\n");
    PC_t pc;
    PC_init(&pc);

    // Load 0xFFFF
    PC_clock(&pc, 0xFFFF, 1, 0, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("Loaded 0xFFFF", PC_read(&pc) == 0xFFFF);

    // Increment: 0xFFFF + 1 = 0x0000 (16-bit wrap)
    PC_clock(&pc, 0, 0, 1, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    TEST("0xFFFF + 1 = 0x0000", PC_read(&pc) == 0x0000);
}

// ==================== TEST 10: Sequential Program Counter ====================
void test_sequential_pc() {
    printf("\n=== Test 10: Sequential Program Counter Simulation ===\n");
    PC_t pc;
    PC_init(&pc);

    printf("  Simulating CPU fetch-execute cycles:\n");
    printf("  Step | Control      | Value  | PC     | Notes\n");
    printf("  -----|--------------|--------|--------|-------\n");

    // Step 0: Initial
    printf("  0    | init         | -      | 0x%04X | Starting state\n", PC_read(&pc));

    // Step 1: Normal increment (fetch next instruction)
    PC_clock(&pc, 0, 0, 1, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    printf("  1    | inc          | -      | 0x%04X | PC = PC + 1\n", PC_read(&pc));

    // Step 2: Normal increment
    PC_clock(&pc, 0, 0, 1, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    printf("  2    | inc          | -      | 0x%04X | PC = PC + 1\n", PC_read(&pc));

    // Step 3: Jump to address 0x0100
    PC_clock(&pc, 0x0100, 1, 0, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    printf("  3    | load 0x0100  | 0x0100 | 0x%04X | Jump to 0x0100\n", PC_read(&pc));

    // Step 4: Increment from jump target
    PC_clock(&pc, 0, 0, 1, 0);
    PC_clock(&pc, 0, 0, 0, 0);
    printf("  4    | inc          | -      | 0x%04X | PC = PC + 1\n", PC_read(&pc));

    // Step 5: Reset
    PC_clock(&pc, 0, 0, 0, 1);
    PC_clock(&pc, 0, 0, 0, 0);
    printf("  5    | reset        | -      | 0x%04X | Reset to 0\n", PC_read(&pc));

    TEST("Final PC = 0 after reset", PC_read(&pc) == 0);
}

int main() {
    printf("============================================\n");
    printf("           PC (Program Counter) TESTS       \n");
    printf("============================================\n");

    test_init();
    test_keep();
    test_increment();
    test_load();
    test_reset();
    test_priority_reset_over_load();
    test_priority_reset_over_inc();
    test_priority_load_over_inc();
    test_overflow();
    test_sequential_pc();

    printf("\n============================================\n");
    printf("  RESULTS: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("============================================\n");

    return tests_failed > 0 ? 1 : 0;
}
