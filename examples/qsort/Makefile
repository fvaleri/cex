CC      = gcc
CFLAGS  = -O2 -Wall -Wextra -std=c99 -Werror -D_FORTIFY_SOURCE=2
LDFLAGS =
LDLIBS  =

SRC     = src/qsort.c
TARGET  = build/qsort

all: $(TARGET)

# @ suppresses command output
# $@ refers to the target name (binary file)
# $< refers to the first prerequisite (the .c file)
$(TARGET): $(SRC)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS) $(LDLIBS)

.PHONY: all clean
clean:
	@rm -rf $(dir $(TARGET))
