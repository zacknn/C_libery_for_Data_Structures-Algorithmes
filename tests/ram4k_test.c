#include "logic/ram4k.h"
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

// Helper: set 12-bit address from integer 0-4095
void set_address(uint16_t addr[12], int value) {
    for (int i = 0; i < 12; i++) {
        addr[i] = (value >> i) & 1;
    }
}

// ==================== TEST 1: Init ====================
void test_init() {
    printf("=== Test 1: Initialization ===");
    RAM4K_t ram;
    RAM4K_init(&ram);

    TEST("RAM4K init out=0", RAM4K_read(&ram) == 0);

    int all_zero = 1;
    for (int i = 0; i < 4096; i++) {
        if (RAM4K_read_register(&ram, i) != 0) {
            all_zero = 0;
            break;
        }
    }
    TEST("All 4096 registers initialized to 0", all_zero);
}

// ==================== TEST 2: Single Write + Delay ====================
void test_single_write() {
    printf("=== Test 2: Single Write with DFF Delay ===");
    RAM4K_t ram;
    RAM4K_init(&ram);
    uint16_t address[12];

    set_address(address, 0);
    RAM4K_clock(&ram, 0xABCD, 1, address);

    TEST("After write: reg[0] = 0 (delay)", RAM4K_read_register(&ram, 0) == 0);
    TEST("After write: output = 0 (delay)", RAM4K_read(&ram) == 0);

    RAM4K_clock(&ram, 0x0000, 0, address);
    TEST("After keep: reg[0] = 0xABCD", RAM4K_read_register(&ram, 0) == 0xABCD);
    TEST("After keep: output = 0xABCD", RAM4K_read(&ram) == 0xABCD);
}

// ==================== TEST 3: Multiple Scattered Writes ====================
void test_multiple_writes() {
    printf("=== Test 3: Multiple Scattered Writes ===");
    RAM4K_t ram;
    RAM4K_init(&ram);
    uint16_t address[12];

    int test_addrs[] = {0, 511, 512, 1023, 1024, 2047, 2048, 4095};
    uint16_t test_vals[] = {0x1111, 0x2222, 0x3333, 0x4444,
                            0x5555, 0x6666, 0x7777, 0x8888};
    int n = 8;

    for (int i = 0; i < n; i++) {
        set_address(address, test_addrs[i]);
        RAM4K_clock(&ram, test_vals[i], 1, address);
    }

    set_address(address, 0);
    RAM4K_clock(&ram, 0x0000, 0, address);

    int all_correct = 1;
    for (int i = 0; i < n; i++) {
        uint16_t val = RAM4K_read_register(&ram, test_addrs[i]);
        if (val != test_vals[i]) {
            printf("  [FAIL] Address %d: expected 0x%04X, got 0x%04X",
                   test_addrs[i], test_vals[i], val);
            all_correct = 0;
        }
    }
    TEST("All written values correct", all_correct);

    int untouched_ok = 1;
    for (int i = 0; i < 4096; i++) {
        int is_written = 0;
        for (int j = 0; j < n; j++) {
            if (test_addrs[j] == i) is_written = 1;
        }
        if (!is_written && RAM4K_read_register(&ram, i) != 0) {
            untouched_ok = 0;
            printf("  [FAIL] Untouched address %d is 0x%04X (should be 0)",
                   i, RAM4K_read_register(&ram, i));
            break;
        }
    }
    TEST("Untouched addresses remain 0", untouched_ok);
}

// ==================== TEST 4: load=0 Preserves ====================
void test_load_zero() {
    printf("=== Test 4: load=0 Preserves Value ===");
    RAM4K_t ram;
    RAM4K_init(&ram);
    uint16_t address[12];

    set_address(address, 3000);
    RAM4K_clock(&ram, 0x1234, 1, address);
    RAM4K_clock(&ram, 0x0000, 0, address);

    TEST("Before: reg[3000] = 0x1234", RAM4K_read_register(&ram, 3000) == 0x1234);

    RAM4K_clock(&ram, 0xFFFF, 0, address);
    TEST("After load=0: reg[3000] still 0x1234",
         RAM4K_read_register(&ram, 3000) == 0x1234);
}

// ==================== TEST 5: Overwrite ====================
void test_overwrite() {
    printf("=== Test 5: Overwrite Same Address ===");
    RAM4K_t ram;
    RAM4K_init(&ram);
    uint16_t address[12];

    set_address(address, 1000);

    RAM4K_clock(&ram, 0xAAAA, 1, address);
    RAM4K_clock(&ram, 0x0000, 0, address);
    TEST("First write: reg[1000] = 0xAAAA",
         RAM4K_read_register(&ram, 1000) == 0xAAAA);

    RAM4K_clock(&ram, 0xBBBB, 1, address);
    TEST("After 2nd write (delay): reg[1000] = 0xAAAA",
         RAM4K_read_register(&ram, 1000) == 0xAAAA);

    RAM4K_clock(&ram, 0x0000, 0, address);
    TEST("After keep: reg[1000] = 0xBBBB",
         RAM4K_read_register(&ram, 1000) == 0xBBBB);
}

// ==================== TEST 6: Cross-RAM512 Boundaries ====================
void test_boundaries() {
    printf("=== Test 6: Cross-RAM512 Boundaries ===");
    RAM4K_t ram;
    RAM4K_init(&ram);
    uint16_t address[12];

    // Address 511 and 512 are in different RAM512s (RAM512 #0 and #1)
    set_address(address, 511);
    RAM4K_clock(&ram, 0x0511, 1, address);

    set_address(address, 512);
    RAM4K_clock(&ram, 0x0512, 1, address);

    set_address(address, 0);
    RAM4K_clock(&ram, 0x0000, 0, address);

    TEST("Address 511 (end of RAM512 #0) = 0x0511",
         RAM4K_read_register(&ram, 511) == 0x0511);
    TEST("Address 512 (start of RAM512 #1) = 0x0512",
         RAM4K_read_register(&ram, 512) == 0x0512);

    // Address 1023 and 1024 (RAM512 #1 and #2 boundary)
    set_address(address, 1023);
    RAM4K_clock(&ram, 0x1023, 1, address);
    set_address(address, 1024);
    RAM4K_clock(&ram, 0x1024, 1, address);

    set_address(address, 0);
    RAM4K_clock(&ram, 0x0000, 0, address);

    TEST("Address 1023 (end of RAM512 #1) = 0x1023",
         RAM4K_read_register(&ram, 1023) == 0x1023);
    TEST("Address 1024 (start of RAM512 #2) = 0x1024",
         RAM4K_read_register(&ram, 1024) == 0x1024);
}

// ==================== TEST 7: Spot Check All 4096 ====================
void test_all_addresses() {
    printf("=== Test 7: Spot Check All 4096 Addresses ===");
    RAM4K_t ram;
    RAM4K_init(&ram);
    uint16_t address[12];

    printf("Writing to all 4096 addresses...");
    for (int i = 0; i < 4096; i++) {
        uint16_t pattern = 0x1000 + (i & 0x0FFF);
        set_address(address, i);
        RAM4K_clock(&ram, pattern, 1, address);
    }

    set_address(address, 0);
    RAM4K_clock(&ram, 0x0000, 0, address);

    printf("Reading back all 4096 addresses...");
    int all_correct = 1;
    for (int i = 0; i < 4096; i++) {
        uint16_t expected = 0x1000 + (i & 0x0FFF);
        uint16_t val = RAM4K_read_register(&ram, i);
        if (val != expected) {
            printf("  [FAIL] Address %d: expected 0x%04X, got 0x%04X",
                   i, expected, val);
            all_correct = 0;
        }
    }
    TEST("All 4096 addresses correct", all_correct);
    if (all_correct) {
        printf("  All 4096 addresses verified successfully.");
    }
}

int main() {
    printf("============================================");
    printf("           RAM4K TEST SUITE                 ");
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
