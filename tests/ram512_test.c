#include "logic/ram512.h"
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
} while(0)

// Helper: set 9-bit address from integer 0-511
void set_address(uint16_t addr[9], int value) {
    for (int i = 0; i < 9; i++) {
        addr[i] = (value >> i) & 1;
    }
}

// ==================== TEST 1: Init ====================
void test_init() {
    printf("=== Test 1: Initialization ===");
    RAM512_t ram;
    RAM512_init(&ram);

    TEST("RAM512 init out=0", RAM512_read(&ram) == 0);

    int all_zero = 1;
    for (int i = 0; i < 512; i++) {
        if (RAM512_read_register(&ram, i) != 0) {
            all_zero = 0;
            break;
        }
    }
    TEST("All 512 registers initialized to 0", all_zero);
}

// ==================== TEST 2: Single Write + Delay ====================
void test_single_write() {
    printf("=== Test 2: Single Write with DFF Delay ===");
    RAM512_t ram;
    RAM512_init(&ram);
    uint16_t address[9];

    set_address(address, 0);
    RAM512_clock(&ram, 0xABCD, 1, address);

    TEST("After write: reg[0] = 0 (delay)", RAM512_read_register(&ram, 0) == 0);
    TEST("After write: output = 0 (delay)", RAM512_read(&ram) == 0);

    RAM512_clock(&ram, 0x0000, 0, address);
    TEST("After keep: reg[0] = 0xABCD", RAM512_read_register(&ram, 0) == 0xABCD);
    TEST("After keep: output = 0xABCD", RAM512_read(&ram) == 0xABCD);
}

// ==================== TEST 3: Multiple Scattered Writes ====================
void test_multiple_writes() {
    printf("=== Test 3: Multiple Scattered Writes ===");
    RAM512_t ram;
    RAM512_init(&ram);
    uint16_t address[9];

    int test_addrs[] = {0, 63, 64, 127, 128, 255, 256, 511};
    uint16_t test_vals[] = {0x1111, 0x2222, 0x3333, 0x4444,
                            0x5555, 0x6666, 0x7777, 0x8888};
    int n = 8;

    for (int i = 0; i < n; i++) {
        set_address(address, test_addrs[i]);
        RAM512_clock(&ram, test_vals[i], 1, address);
    }

    set_address(address, 0);
    RAM512_clock(&ram, 0x0000, 0, address);

    int all_correct = 1;
    for (int i = 0; i < n; i++) {
        uint16_t val = RAM512_read_register(&ram, test_addrs[i]);
        if (val != test_vals[i]) {
            printf("  [FAIL] Address %d: expected 0x%04X, got 0x%04X",
                   test_addrs[i], test_vals[i], val);
            all_correct = 0;
        }
    }
    TEST("All written values correct", all_correct);

    int untouched_ok = 1;
    for (int i = 0; i < 512; i++) {
        int is_written = 0;
        for (int j = 0; j < n; j++) {
            if (test_addrs[j] == i) is_written = 1;
        }
        if (!is_written && RAM512_read_register(&ram, i) != 0) {
            untouched_ok = 0;
            printf("  [FAIL] Untouched address %d is 0x%04X (should be 0)",
                   i, RAM512_read_register(&ram, i));
            break;
        }
    }
    TEST("Untouched addresses remain 0", untouched_ok);
}

// ==================== TEST 4: load=0 Preserves ====================
void test_load_zero() {
    printf("=== Test 4: load=0 Preserves Value ===");
    RAM512_t ram;
    RAM512_init(&ram);
    uint16_t address[9];

    set_address(address, 300);
    RAM512_clock(&ram, 0x1234, 1, address);
    RAM512_clock(&ram, 0x0000, 0, address);

    TEST("Before: reg[300] = 0x1234", RAM512_read_register(&ram, 300) == 0x1234);

    RAM512_clock(&ram, 0xFFFF, 0, address);
    TEST("After load=0: reg[300] still 0x1234",
         RAM512_read_register(&ram, 300) == 0x1234);
}

// ==================== TEST 5: Overwrite ====================
void test_overwrite() {
    printf("=== Test 5: Overwrite Same Address ===");
    RAM512_t ram;
    RAM512_init(&ram);
    uint16_t address[9];

    set_address(address, 100);

    RAM512_clock(&ram, 0xAAAA, 1, address);
    RAM512_clock(&ram, 0x0000, 0, address);
    TEST("First write: reg[100] = 0xAAAA",
         RAM512_read_register(&ram, 100) == 0xAAAA);

    RAM512_clock(&ram, 0xBBBB, 1, address);
    TEST("After 2nd write (delay): reg[100] = 0xAAAA",
         RAM512_read_register(&ram, 100) == 0xAAAA);

    RAM512_clock(&ram, 0x0000, 0, address);
    TEST("After keep: reg[100] = 0xBBBB",
         RAM512_read_register(&ram, 100) == 0xBBBB);
}

// ==================== TEST 6: Cross-RAM64 Boundaries ====================
void test_boundaries() {
    printf("=== Test 6: Cross-RAM64 Boundaries ===");
    RAM512_t ram;
    RAM512_init(&ram);
    uint16_t address[9];

    // Address 63 and 64 are in different RAM64s (RAM64 #0 and #1)
    set_address(address, 63);
    RAM512_clock(&ram, 0x0063, 1, address);

    set_address(address, 64);
    RAM512_clock(&ram, 0x0064, 1, address);

    set_address(address, 0);
    RAM512_clock(&ram, 0x0000, 0, address);

    TEST("Address 63 (end of RAM64 #0) = 0x0063",
         RAM512_read_register(&ram, 63) == 0x0063);
    TEST("Address 64 (start of RAM64 #1) = 0x0064",
         RAM512_read_register(&ram, 64) == 0x0064);

    // Address 127 and 128 (RAM64 #1 and #2 boundary)
    set_address(address, 127);
    RAM512_clock(&ram, 0x0127, 1, address);
    set_address(address, 128);
    RAM512_clock(&ram, 0x0128, 1, address);

    set_address(address, 0);
    RAM512_clock(&ram, 0x0000, 0, address);

    TEST("Address 127 (end of RAM64 #1) = 0x0127",
         RAM512_read_register(&ram, 127) == 0x0127);
    TEST("Address 128 (start of RAM64 #2) = 0x0128",
         RAM512_read_register(&ram, 128) == 0x0128);
}

// ==================== TEST 7: All 512 Addresses ====================
void test_all_addresses() {
    printf("=== Test 7: All 512 Addresses ===");
    RAM512_t ram;
    RAM512_init(&ram);
    uint16_t address[9];

    printf("Writing to all 512 addresses...");
    for (int i = 0; i < 512; i++) {
        uint16_t pattern = 0x1000 + (i & 0x0FFF);
        set_address(address, i);
        RAM512_clock(&ram, pattern, 1, address);
    }

    set_address(address, 0);
    RAM512_clock(&ram, 0x0000, 0, address);

    printf("Reading back all 512 addresses...");
    int all_correct = 1;
    for (int i = 0; i < 512; i++) {
        uint16_t expected = 0x1000 + (i & 0x0FFF);
        uint16_t val = RAM512_read_register(&ram, i);
        if (val != expected) {
            printf("  [FAIL] Address %d: expected 0x%04X, got 0x%04X",
                   i, expected, val);
            all_correct = 0;
        }
    }
    TEST("All 512 addresses correct", all_correct);
    if (all_correct) {
        printf("  All 512 addresses verified successfully.");
    }
}

int main() {
    printf("============================================");
    printf("           RAM512 TEST SUITE                ");
    printf("============================================");

    test_init();
    test_single_write();
    test_multiple_writes();
    test_load_zero();
    test_overwrite();
    test_boundaries();
    test_all_addresses();

    printf("============================================");
    printf("  RESULTS: %d passed, %d failed", tests_passed, tests_failed);
    printf("============================================");

    return tests_failed > 0 ? 1 : 0;
}
