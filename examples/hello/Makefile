CC      = gcc
CFLAGS  = -O2 -Wall -W -std=c99 -Werror -D_FORTIFY_SOURCE=2
LDFLAGS =
LDLIBS  =

SRC_FILE   = src/hello.c
TARGET        = build/hello
TARGET_STATIC = build/hello_st

# Default target: builds dynamic binary via "make"
all: $(TARGET)

# Explicit target: builds static binary via "make static"
# Requires: sudo dnf install glibc-static
static: $(TARGET_STATIC)

# Dynamic build
$(TARGET): $(SRC_FILE)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS) $(LDLIBS)

# Static build
$(TARGET_STATIC): $(SRC_FILE)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -static -o $@ $< $(LDFLAGS) $(LDLIBS)

.PHONY: all static clean
clean:
	@rm -rf $(dir $(TARGET))
