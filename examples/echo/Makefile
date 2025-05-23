CC      = gcc
CFLAGS  = -O2 -Wall -Wextra -std=c99 -Werror -D_FORTIFY_SOURCE=2
LDFLAGS =
LDLIBS  =

SRC_DIR   = src
BUILD_DIR = build
TARGETS   = $(BUILD_DIR)/client $(BUILD_DIR)/server

all: $(TARGETS)

# @ suppresses command output
# $@ refers to the target name (binary file)
# $< refers to the first prerequisite (the .c file)
$(BUILD_DIR)/%: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS) $(LDLIBS)

.PHONY: all clean
clean:
	@rm -rf $(BUILD_DIR)
