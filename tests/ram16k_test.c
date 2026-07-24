#include "logic/ram16k.h"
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


// Helper: set 14-bit address from integer 0-16383
void set_address(uint16_t addr[14], int value) {
    for (int i = 0; i < 14; i++) {
        addr[i] = (value >> i) & 1;
    }
}

// ==================== TEST 1: Init ====================
void test_init() {
    printf("=== Test 1: Initialization ===");
    RAM16K_t ram;
    RAM16K_init(&ram);

    TEST("RAM16K init out=0", RAM16K_read(&ram) == 0);

    int all_zero = 1;
    for (int i = 0; i < 16384; i++) {
        if (RAM16K_read_register(&ram, i) != 0) {
            all_zero = 0;
            break;
        }
    }
    TEST("All 16384 registers initialized to 0", all_zero);
}

// ==================== TEST 2: Single Write + Delay ====================
void test_single_write() {
    printf("=== Test 2: Single Write with DFF Delay ===");
    RAM16K_t ram;
    RAM16K_init(&ram);
    uint16_t address[14];

    set_address(address, 0);
    RAM16K_clock(&ram, 0xABCD, 1, address);

    TEST("After write: reg[0] = 0 (delay)", RAM16K_read_register(&ram, 0) == 0);
    TEST("After write: output = 0 (delay)", RAM16K_read(&ram) == 0);

    RAM16K_clock(&ram, 0x0000, 0, address);
    TEST("After keep: reg[0] = 0xABCD", RAM16K_read_register(&ram, 0) == 0xABCD);
    TEST("After keep: output = 0xABCD", RAM16K_read(&ram) == 0xABCD);
}

// ==================== TEST 3: Multiple Scattered Writes ====================
void test_multiple_writes() {
    printf("=== Test 3: Multiple Scattered Writes ===");
    RAM16K_t ram;
    RAM16K_init(&ram);
    uint16_t address[14];

    int test_addrs[] = {0, 4095, 4096, 8191, 8192, 12287, 12288, 16383};
    uint16_t test_vals[] = {0x1111, 0x2222, 0x3333, 0x4444,
                            0x5555, 0x6666, 0x7777, 0x8888};
    int n = 8;

    for (int i = 0; i < n; i++) {
        set_address(address, test_addrs[i]);
        RAM16K_clock(&ram, test_vals[i], 1, address);
    }

    set_address(address, 0);
    RAM16K_clock(&ram, 0x0000, 0, address);

    int all_correct = 1;
    for (int i = 0; i < n; i++) {
        uint16_t val = RAM16K_read_register(&ram, test_addrs[i]);
        if (val != test_vals[i]) {
            printf("  [FAIL] Address %d: expected 0x%04X, got 0x%04X",
                   test_addrs[i], test_vals[i], val);
            all_correct = 0;
        }
    }
    TEST("All written values correct", all_correct);

    int untouched_ok = 1;
    for (int i = 0; i < 16384; i++) {
        int is_written = 0;
        for (int j = 0; j < n; j++) {
            if (test_addrs[j] == i) is_written = 1;
        }
        if (!is_written && RAM16K_read_register(&ram, i) != 0) {
            untouched_ok = 0;
            printf("  [FAIL] Untouched address %d is 0x%04X (should be 0)",
                   i, RAM16K_read_register(&ram, i));
            break;
        }
    }
    TEST("Untouched addresses remain 0", untouched_ok);
}

// ==================== TEST 4: load=0 Preserves ====================
void test_load_zero() {
    printf("=== Test 4: load=0 Preserves Value ===");
    RAM16K_t ram;
    RAM16K_init(&ram);
    uint16_t address[14];

    set_address(address, 10000);
    RAM16K_clock(&ram, 0x1234, 1, address);
    RAM16K_clock(&ram, 0x0000, 0, address);

    TEST("Before: reg[10000] = 0x1234", RAM16K_read_register(&ram, 10000) == 0x1234);

    RAM16K_clock(&ram, 0xFFFF, 0, address);
    TEST("After load=0: reg[10000] still 0x1234",
         RAM16K_read_register(&ram, 10000) == 0x1234);
}

// ==================== TEST 5: Overwrite ====================
void test_overwrite() {
    printf("=== Test 5: Overwrite Same Address ===");
    RAM16K_t ram;
    RAM16K_init(&ram);
    uint16_t address[14];

    set_address(address, 5000);

    RAM16K_clock(&ram, 0xAAAA, 1, address);
    RAM16K_clock(&ram, 0x0000, 0, address);
    TEST("First write: reg[5000] = 0xAAAA",
         RAM16K_read_register(&ram, 5000) == 0xAAAA);

    RAM16K_clock(&ram, 0xBBBB, 1, address);
    TEST("After 2nd write (delay): reg[5000] = 0xAAAA",
         RAM16K_read_register(&ram, 5000) == 0xAAAA);

    RAM16K_clock(&ram, 0x0000, 0, address);
    TEST("After keep: reg[5000] = 0xBBBB",
         RAM16K_read_register(&ram, 5000) == 0xBBBB);
}

// ==================== TEST 6: Cross-RAM4K Boundaries ====================
void test_boundaries() {
    printf("=== Test 6: Cross-RAM4K Boundaries ===");
    RAM16K_t ram;
    RAM16K_init(&ram);
    uint16_t address[14];

    // Address 4095 and 4096 are in different RAM4Ks (RAM4K #0 and #1)
    set_address(address, 4095);
    RAM16K_clock(&ram, 0x4095, 1, address);

    set_address(address, 4096);
    RAM16K_clock(&ram, 0x4096, 1, address);

    set_address(address, 0);
    RAM16K_clock(&ram, 0x0000, 0, address);

    TEST("Address 4095 (end of RAM4K #0) = 0x4095",
         RAM16K_read_register(&ram, 4095) == 0x4095);
    TEST("Address 4096 (start of RAM4K #1) = 0x4096",
         RAM16K_read_register(&ram, 4096) == 0x4096);

    // Address 8191 and 8192 (RAM4K #1 and #2 boundary)
    set_address(address, 8191);
    RAM16K_clock(&ram, 0x8191, 1, address);
    set_address(address, 8192);
    RAM16K_clock(&ram, 0x8192, 1, address);

    set_address(address, 0);
    RAM16K_clock(&ram, 0x0000, 0, address);

    TEST("Address 8191 (end of RAM4K #1) = 0x8191",
         RAM16K_read_register(&ram, 8191) == 0x8191);
    TEST("Address 8192 (start of RAM4K #2) = 0x8192",
         RAM16K_read_register(&ram, 8192) == 0x8192);
}

// ==================== TEST 7: Spot Check All 16384 ====================
void test_all_addresses() {
    printf("=== Test 7: Spot Check All 16384 Addresses ===");
    RAM16K_t ram;
    RAM16K_init(&ram);
    uint16_t address[14];

    printf("Writing to all 16384 addresses...");
    for (int i = 0; i < 16384; i++) {
        uint16_t pattern = 0x1000 + (i & 0x0FFF);
        set_address(address, i);
        RAM16K_clock(&ram, pattern, 1, address);
    }

    set_address(address, 0);
    RAM16K_clock(&ram, 0x0000, 0, address);

    printf("Reading back all 16384 addresses...");
    int all_correct = 1;
    for (int i = 0; i < 16384; i++) {
        uint16_t expected = 0x1000 + (i & 0x0FFF);
        uint16_t val = RAM16K_read_register(&ram, i);
        if (val != expected) {
            printf("  [FAIL] Address %d: expected 0x%04X, got 0x%04X",
                   i, expected, val);
            all_correct = 0;
        }
    }
    TEST("All 16384 addresses correct", all_correct);
    if (all_correct) {
        printf("  All 16384 addresses verified successfully.");
    }
}

int main() {
    printf("============================================");
    printf("           RAM16K TEST SUITE                ");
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
