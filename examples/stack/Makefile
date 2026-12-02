CC      = gcc
CFLAGS  = -O2 -Wall -W -std=c99 -Werror -D_FORTIFY_SOURCE=2
AR      = ar
ARFLAGS = rcs
LDFLAGS =
LDLIBS  =

SRC     = src
BUILD   = build
OBJ_DIR = $(BUILD)/obj

STATIC_LIB  = $(BUILD)/libstack.a
TEST_TARGET = $(BUILD)/stack_test

LIB_OBJS  = $(OBJ_DIR)/stack.o
TEST_OBJ  = $(OBJ_DIR)/stack_test.o
TEST_OBJS = $(TEST_OBJ) $(LIB_OBJS)

all: $(STATIC_LIB)

# Compile source files
# @ suppresses command output
# $@ refers to the target name (binary file)
# $< refers to the first prerequisite (the .c file)
$(OBJ_DIR)/%.o: $(SRC)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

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

.PHONY: all test clean

clean:
	@rm -rf $(BUILD)
