CC      = gcc
CFLAGS  = -Iinclude -Wall -Wextra
AR      = ar
ARFLAGS = rcs

# Directories
SRC_DIR     = src
TEST_DIR    = tests
LC_DIR      = tests/leetcode_test

# Library name
LIB = libds.a

# ===============================
# Library sources (AUTO)
# ===============================
SRC := $(wildcard $(SRC_DIR)/**/*.c $(SRC_DIR)/*.c)
OBJ := $(SRC:.c=.o)

# ===============================
# Main tests
# ===============================
TEST_SRC           = $(TEST_DIR)/main.c
TEST_BIN           = testprog
NAND_TEST_SRC      = $(TEST_DIR)/nand_test.c
NAND_TEST_BIN      = nand_test
ARITMITIC_TEST_SRC = $(TEST_DIR)/aritmitic_test.c
ARITMITIC_TEST_BIN = aritmitic_test
ALU_TEST_SRC = $(TEST_DIR)/alu_test.c
ALU_TEST_BIN = alu_test
DFF_TEST_SRC = $(TEST_DIR)/dff_test.c
DFF_TEST_BIN = dff_test
BIT_TEST_SRC = $(TEST_DIR)/bit_test.c
BIT_TEST_BIN = bit_test
REGISTER_TEST_SRC = $(TEST_DIR)/register_test.c
REGISTER_TEST_BIN = register_test
RAM8_TEST_SRC = $(TEST_DIR)/ram8_test.c
RAM8_TEST_BIN = ram8_test
RAM64_TEST_SRC = $(TEST_DIR)/ram64_test.c
RAM64_TEST_BIN = ram64_test
RAM512_TEST_SRC	= $(TEST_DIR)/ram512_test.c
RAM512_TEST_BIN = ram512_test
RAM4K_TEST_SRC = $(TEST_DIR)/ram4k_test.c
RAM4K_TEST_BIN = ram4k_test
RAM16K_TEST_SRC = $(TEST_DIR)/ram16k_test.c
RAM16K_TEST_BIN = ram16k_test
PC_TEST_SRC = $(TEST_DIR)/pc_test.c
PC_TEST_BIN = pc_test
MEMORY_TEST_SRC = $(TEST_DIR)/memory_test.c
MEMORY_TEST_BIN = memory_test
CPU_TEST_SRC = $(TEST_DIR)/cpu_test.c
CPU_TEST_BIN = cpu_test
COMPUTER_TEST_SRC = $(TEST_DIR)/computer_test.c
COMPUTER_TEST_BIN = computer_test

# ===============================
# LeetCode tests (AUTO)
# ===============================
LC_SRC  := $(wildcard $(LC_DIR)/*.c)
LC_BIN  := $(patsubst $(LC_DIR)/%.c,$(LC_DIR)/%,$(LC_SRC))

# ===============================
# Targets
# ===============================
all: $(LIB) test leetcode

# Static library
$(LIB): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

# Generic compile rule
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Main tests
test: $(TEST_BIN) $(NAND_TEST_BIN) $(ARITMITIC_TEST_BIN) $(ALU_TEST_BIN) $(DFF_TEST_BIN) $(BIT_TEST_BIN) $(REGISTER_TEST_BIN) $(RAM8_TEST_BIN) $(RAM64_TEST_BIN) $(RAM512_TEST_BIN) $(RAM4K_TEST_BIN) $(RAM16K_TEST_BIN) $(PC_TEST_BIN) $(MEMORY_TEST_BIN) $(CPU_TEST_BIN) $(COMPUTER_TEST_BIN)

$(TEST_BIN): $(TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(NAND_TEST_BIN): $(NAND_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(ARITMITIC_TEST_BIN): $(ARITMITIC_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(ALU_TEST_BIN): $(ALU_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(DFF_TEST_BIN): $(DFF_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(BIT_TEST_BIN): $(BIT_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(REGISTER_TEST_BIN): $(REGISTER_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(RAM8_TEST_BIN): $(RAM8_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(RAM64_TEST_BIN): $(RAM64_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(RAM512_TEST_BIN): $(RAM512_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(RAM4K_TEST_BIN): $(RAM4K_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(RAM16K_TEST_BIN): $(RAM16K_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(MEMORY_TEST_BIN): $(MEMORY_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(CPU_TEST_BIN): $(CPU_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(COMPUTER_TEST_BIN): $(COMPUTER_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

$(PC_TEST_BIN): $(PC_TEST_SRC) $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

# LeetCode binaries
leetcode: $(LC_BIN)

$(LC_DIR)/%: $(LC_DIR)/%.c $(LIB)
	$(CC) $(CFLAGS) $< -L. -lds -o $@

# Run everything
run: test leetcode
	./$(TEST_BIN)
	./$(NAND_TEST_BIN)
	./$(ARITMITIC_TEST_BIN)
	./$(ALU_TEST_BIN)
	./$(DFF_TEST_BIN)
	./$(BIT_TEST_BIN)
	./$(REGISTER_TEST_BIN)
	./$(RAM8_TEST_BIN)
	./$(RAM64_TEST_BIN)
	./$(RAM512_TEST_BIN)
	./$(RAM4K_TEST_BIN)
	./$(RAM16K_TEST_BIN)
	./$(PC_TEST_BIN)
	./$(MEMORY_TEST_BIN)
	./$(CPU_TEST_BIN)
	./$(COMPUTER_TEST_BIN)
	@for bin in $(LC_BIN); do $$bin; done
clean:
	rm -f $(OBJ) $(LIB) $(TEST_BIN) $(NAND_TEST_BIN) $(ARITMITIC_TEST_BIN) $(ALU_TEST_BIN) $(DFF_TEST_BIN) $(BIT_TEST_BIN) $(REGISTER_TEST_BIN) $(RAM8_TEST_BIN) $(RAM64_TEST_BIN) $(RAM512_TEST_BIN) $(RAM4K_TEST_BIN) $(RAM16K_TEST_BIN) $(PC_TEST_BIN) $(MEMORY_TEST_BIN) $(CPU_TEST_BIN) $(COMPUTER_TEST_BIN) $(LC_BIN)

.PHONY: all test leetcode run clean
