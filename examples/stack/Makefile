CC      = gcc
CFLAGS  = -O2 -Wall -W -std=c99 -Werror -D_FORTIFY_SOURCE=2 -Iinclude
AR      = ar
ARFLAGS = rcs
LDFLAGS =
LDLIBS  =

SRC     = src
BUILD   = build
OBJ_DIR = $(BUILD)/obj

TARGET      = $(BUILD)/example
STATIC_LIB  = $(BUILD)/libstack.a
TEST_TARGET = $(BUILD)/stack_test

# Explicitly define object files
MAIN_OBJ = $(OBJ_DIR)/example.o
LIB_OBJS = $(OBJ_DIR)/stack.o
OBJS     = $(MAIN_OBJ) $(LIB_OBJS)

TEST_OBJ  = $(OBJ_DIR)/stack_test.o
TEST_OBJS = $(TEST_OBJ) $(LIB_OBJS)

# Default target: builds only the executable
all: $(TARGET)

# Build only the static library
lib: $(STATIC_LIB)

# Compile source files
# @ suppresses command output
# $@ refers to the target name (binary file)
# $< refers to the first prerequisite (the .c file)
$(OBJ_DIR)/%.o: $(SRC)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

# Compile test source
$(TEST_OBJ): tests/stack_test.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

# Link example executable
$(TARGET): $(OBJS)
	@mkdir -p $(BUILD)
	$(CC) $^ -o $@ $(LDFLAGS) $(LDLIBS)

# Build static library
$(STATIC_LIB): $(LIB_OBJS)
	@mkdir -p $(BUILD)
	$(AR) $(ARFLAGS) $@ $^

# Build test executable
$(TEST_TARGET): $(TEST_OBJS)
	@mkdir -p $(BUILD)
	$(CC) $^ -o $@ $(LDFLAGS) $(LDLIBS)

# Build and execute tests
test: $(TEST_TARGET)
	./$(TEST_TARGET)

.PHONY: all lib test clean

clean:
	@rm -rf $(BUILD)
