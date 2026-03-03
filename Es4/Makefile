# Directory structure
SRC_DIR = src
TEST_DIR = test
BUILD_DIR = build
BIN_DIR = bin
DOC_DIR = doc
EXT_DIR = external

# Path to the external hash function source
HASH_DIR = $(EXT_DIR)/hash_func/src
HASH_SRC = $(HASH_DIR)/hash_func.c

# Path to the Unity test framework source
UNITY_DIR = Unity/src
UNITY_SRC = $(UNITY_DIR)/unity.c

# Specify the compiler to use
CC = gcc

# Compiler flags:
# -g: Include debugging information
# -Wall, -Wextra, -Wpedantic: Enable various warning messages
# -Wconversion: Warn about implicit conversions
CFLAGS = -g -Wall -Wextra -Wpedantic -Wconversion -Iexternal/hash_func/src -Isrc

# Include all header files from the src directory
INCLUDES = $(SRC_DIR)/*.h

# Phony targets - targets always out-of-date
.PHONY: all clean doc

# Default target: build both the main program and tests
all: $(BIN_DIR)/main_ex4 $(BIN_DIR)/Ex4_tests

# Rule to compile .c files into .o files
# $<: the first dependency (source file)
# $@: the target file (object file)
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@ -I$(SRC_DIR)

$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@ -I$(SRC_DIR) -I$(UNITY_DIR)

# Rule to compile Unity framework
$(BUILD_DIR)/unity.o: $(UNITY_SRC)
	$(CC) $(CFLAGS) -c $< -o $@

# Rule to compile hash function
$(BUILD_DIR)/hash_func.o: $(HASH_SRC)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@ 

# Rule to build the main program
$(BIN_DIR)/main_ex4: $(BUILD_DIR)/graph.o $(BUILD_DIR)/hash_func.o $(BUILD_DIR)/bfs.o $(BUILD_DIR)/main_ex4.o   $(INCLUDES)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

# Rule to build the test program
$(BIN_DIR)/Ex4_tests: $(BUILD_DIR)/hash_func.o $(BUILD_DIR)/graph.o $(BUILD_DIR)/bfs.o $(BUILD_DIR)/graph_tests.o $(BUILD_DIR)/unity.o $(INCLUDES) 
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@


# Clean target: remove all built files and documentation
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR) $(DOC_DIR) Doxyfile

valgrind_test: $(BIN_DIR)/Ex4_tests
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/Ex4_tests

valgrind_main: $(BIN_DIR)/main_ex4
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/main_ex4 italian_dist_graph.csv frontone tout.csv