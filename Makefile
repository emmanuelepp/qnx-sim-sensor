CC = qcc
CFLAGS = -Vgcc_ntox86_64 -Wall -Wextra -g
BUILD = build
TARGET = $(BUILD)/sim-sensor

.PHONY: all clean test

all: $(TARGET)

$(TARGET): src/main.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -o $@ $^

HOST_CC = gcc
HOST_CFLAGS = -std=c11 -Wall -Wextra -g -Isrc -fsanitize=address,undefined
TEST = $(BUILD)/test_ringbuf

test: $(TEST)
	./$(TEST)

$(TEST): tests/test_ringbuf.c src/ringbuf.c src/ringbuf.h
	mkdir -p $(BUILD)
	$(HOST_CC) $(HOST_CFLAGS) -o $@ $(filter %.c,$^)

clean:
	rm -rf $(BUILD)
