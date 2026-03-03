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
CFLAGS = -g -Wall -Wextra -Wpedantic -Wconversion -Iexternal/hash_func/src

# Include all header files from the src directory
INCLUDES = $(SRC_DIR)/*.h

# Phony targets - targets always out-of-date
.PHONY: all clean doc

# Default target: build both the main program and tests
all: $(BIN_DIR)/main_ex3 $(BIN_DIR)/Ex3_tests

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
$(BIN_DIR)/main_ex3: $(BUILD_DIR)/main_ex3.o $(BUILD_DIR)/hash_func.o $(BUILD_DIR)/prio_queue.o $(INCLUDES)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

# Rule to build the test program
$(BIN_DIR)/Ex3_tests: $(BUILD_DIR)/hash_func.o $(BUILD_DIR)/prio_queue.o $(BUILD_DIR)/prio_queue_tests.o $(BUILD_DIR)/unity.o $(INCLUDES)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

# Doxygen documentation generation
doc: Doxyfile
	@mkdir -p $(DOC_DIR)
	@doxygen $<
	@echo "Documentation generated in $(DOC_DIR)"

# Create Doxyfile if it doesn't exist
Doxyfile:
	@echo "Generating Doxyfile..."
	@doxygen -g $@
	@sed -i 's|OUTPUT_DIRECTORY *=|OUTPUT_DIRECTORY = $(DOC_DIR)|' $@
	@sed -i 's|GENERATE_LATEX *= YES|GENERATE_LATEX = NO|' $@
	@sed -i 's|EXTRACT_ALL *= NO|EXTRACT_ALL = YES|' $@
	@sed -i 's|PROJECT_NAME *= "My Project"|PROJECT_NAME = "Ibrid Algorithm"|' $@
	@echo "Doxyfile created and configured."

# Clean target: remove all built files and documentation
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR) $(DOC_DIR) Doxyfile

valgrind_test: $(BIN_DIR)/Ex3_tests
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/Ex3_tests

valgrind_main: $(BIN_DIR)/main_ex3
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/main_ex3 tasks.csv out.csv