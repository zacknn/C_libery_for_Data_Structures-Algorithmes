#include "logic/memory.h"
#include <stdio.h>
#include <stdint.h>

int tests_passed = 0;
int tests_failed = 0;

#define TEST(name, condition) do {     if (condition) {         tests_passed++;         printf("  [PASS] %s", name);     } else {         tests_failed++;         printf("  [FAIL] %s (line %d)", name, __LINE__);     } } while(0)

// Helper: set 15-bit address
void set_address(uint16_t addr[15], int value) {
    for (int i = 0; i < 15; i++) {
        addr[i] = (value >> i) & 1;
    }
}

// ==================== TEST 1: Init ====================
void test_init() {
    printf("=== Test 1: Initialization ===");
    Memory_t mem;
    Memory_init(&mem);

    TEST("Memory init out=0", Memory_read(&mem) == 0);
    TEST("RAM[0] = 0", Memory_read_direct(&mem, 0) == 0);
    TEST("Screen[0] = 0", Memory_read_direct(&mem, SCREEN_BASE) == 0);
    TEST("Keyboard = 0", Memory_read_direct(&mem, KEYBOARD_ADDR) == 0);
}

// ==================== TEST 2: RAM Write/Read ====================
void test_ram_write_read() {
    printf("=== Test 2: RAM Write/Read ===");
    Memory_t mem;
    Memory_init(&mem);
    uint16_t address[15];

    // Write to RAM address 0
    set_address(address, 0);
    Memory_clock(&mem, 0xABCD, 1, address);
    Memory_clock(&mem, 0, 0, address);  // keep to see value
    TEST("RAM[0] write: read = 0xABCD", Memory_read_direct(&mem, 0) == 0xABCD);

    // Write to RAM address 100
    set_address(address, 100);
    Memory_clock(&mem, 0x1234, 1, address);
    Memory_clock(&mem, 0, 0, address);
    TEST("RAM[100] write: read = 0x1234", Memory_read_direct(&mem, 100) == 0x1234);

    // Verify RAM[0] still intact
    set_address(address, 0);
    Memory_clock(&mem, 0, 0, address);
    TEST("RAM[0] still 0xABCD", Memory_read_direct(&mem, 0) == 0xABCD);
}

// ==================== TEST 3: Screen Write/Read ====================
void test_screen_write_read() {
    printf("=== Test 3: Screen Write/Read ===");
    Memory_t mem;
    Memory_init(&mem);
    uint16_t address[15];

    // Write to screen address 16384 (first word)
    set_address(address, SCREEN_BASE);
    Memory_clock(&mem, 0xFFFF, 1, address);
    TEST("Screen[0] write: read = 0xFFFF", Memory_read_direct(&mem, SCREEN_BASE) == 0xFFFF);

    // Write to screen address 16385
    set_address(address, SCREEN_BASE + 1);
    Memory_clock(&mem, 0xAAAA, 1, address);
    TEST("Screen[1] write: read = 0xAAAA", Memory_read_direct(&mem, SCREEN_BASE + 1) == 0xAAAA);

    // Verify screen[0] still intact
    set_address(address, SCREEN_BASE);
    Memory_clock(&mem, 0, 0, address);
    TEST("Screen[0] still 0xFFFF", Memory_read_direct(&mem, SCREEN_BASE) == 0xFFFF);
}

// ==================== TEST 4: Keyboard Read ====================
void test_keyboard_read() {
    printf("=== Test 4: Keyboard Read ===");
    Memory_t mem;
    Memory_init(&mem);
    uint16_t address[15];

    // Set keyboard value externally
    Memory_set_keyboard(&mem, 65);  // 'A'

    // Read keyboard
    set_address(address, KEYBOARD_ADDR);
    Memory_clock(&mem, 0, 0, address);
    TEST("Keyboard read = 65", Memory_read(&mem) == 65);

    // Change keyboard
    Memory_set_keyboard(&mem, 66);  // 'B'
    Memory_clock(&mem, 0, 0, address);
    TEST("Keyboard read = 66", Memory_read(&mem) == 66);
}

// ==================== TEST 5: Keyboard Write-Protected ====================
void test_keyboard_write_protected() {
    printf("=== Test 5: Keyboard Write-Protected ===");
    Memory_t mem;
    Memory_init(&mem);
    uint16_t address[15];

    Memory_set_keyboard(&mem, 65);

    // Try to write to keyboard (should be ignored)
    set_address(address, KEYBOARD_ADDR);
    Memory_clock(&mem, 0xFFFF, 1, address);

    // Read keyboard
    Memory_clock(&mem, 0, 0, address);
    TEST("Keyboard still 65 after write attempt", Memory_read(&mem) == 65);
}

// ==================== TEST 6: Memory Output ====================
void test_memory_output() {
    printf("=== Test 6: Memory Output ===");
    Memory_t mem;
    Memory_init(&mem);
    uint16_t address[15];

    // Read RAM
    set_address(address, 50);
    Memory_clock(&mem, 0xBEEF, 1, address);
    Memory_clock(&mem, 0, 0, address);
    TEST("Output from RAM[50] = 0xBEEF", Memory_read(&mem) == 0xBEEF);

    // Read screen
    set_address(address, SCREEN_BASE + 10);
    Memory_clock(&mem, 0xDEAD, 1, address);
    TEST("Output from Screen[10] = 0xDEAD", Memory_read(&mem) == 0xDEAD);

    // Read keyboard
    Memory_set_keyboard(&mem, 0x1234);
    set_address(address, KEYBOARD_ADDR);
    Memory_clock(&mem, 0, 0, address);
    TEST("Output from Keyboard = 0x1234", Memory_read(&mem) == 0x1234);
}

// ==================== TEST 7: Boundary RAM to Screen ====================
void test_boundary_ram_screen() {
    printf("=== Test 7: Boundary RAM/Screen ===");
    Memory_t mem;
    Memory_init(&mem);
    uint16_t address[15];

    // Last RAM address
    set_address(address, 16383);
    Memory_clock(&mem, 0x1111, 1, address);
    Memory_clock(&mem, 0, 0, address);
    TEST("RAM[16383] = 0x1111", Memory_read_direct(&mem, 16383) == 0x1111);

    // First screen address
    set_address(address, SCREEN_BASE);
    Memory_clock(&mem, 0x2222, 1, address);
    TEST("Screen[0] = 0x2222", Memory_read_direct(&mem, SCREEN_BASE) == 0x2222);

    // Verify RAM[16383] unchanged
    set_address(address, 16383);
    Memory_clock(&mem, 0, 0, address);
    TEST("RAM[16383] still 0x1111", Memory_read_direct(&mem, 16383) == 0x1111);
}

// ==================== TEST 8: Screen Buffer Direct Access ====================
void test_screen_buffer_access() {
    printf("=== Test 8: Screen Buffer Direct Access ===");
    Memory_t mem;
    Memory_init(&mem);

    uint16_t *screen = Memory_get_screen(&mem);
    screen[0] = 0x1234;
    screen[100] = 0x5678;
    screen[8191] = 0x9ABC;

    TEST("Direct screen[0] = 0x1234", Memory_read_direct(&mem, SCREEN_BASE) == 0x1234);
    TEST("Direct screen[100] = 0x5678", Memory_read_direct(&mem, SCREEN_BASE + 100) == 0x5678);
    TEST("Direct screen[8191] = 0x9ABC", Memory_read_direct(&mem, SCREEN_BASE + 8191) == 0x9ABC);
}

int main() {
    printf("============================================");
    printf("           MEMORY TEST SUITE                ");
    printf("============================================");

    test_init();
    test_ram_write_read();
    test_screen_write_read();
    test_keyboard_read();
    test_keyboard_write_protected();
    test_memory_output();
    test_boundary_ram_screen();
    test_screen_buffer_access();

    printf("============================================");
    printf("  RESULTS: %d passed, %d failed", tests_passed, tests_failed);
    printf("============================================");

    return tests_failed > 0 ? 1 : 0;
}
