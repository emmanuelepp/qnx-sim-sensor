CC = qcc
CFLAGS = -Vgcc_ntox86_64 -Iheaders -Wall -Wextra -g
BUILD = build
TARGET = $(BUILD)/sim-sensor

.PHONY: all clean test

all: $(TARGET)

$(TARGET): src/main.c src/resmgr.c $(wildcard headers/*.h)
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -o $@ $(filter %.c,$^)

HOST_CC = gcc
HOST_CFLAGS = -std=c11 -Wall -Wextra -g -Iheaders -fsanitize=address,undefined
TEST = $(BUILD)/test_ringbuf

TESTS = $(BUILD)/test_ringbuf $(BUILD)/test_sensor

test: $(TESTS)
	./$(BUILD)/test_ringbuf
	./$(BUILD)/test_sensor

$(BUILD)/test_%: tests/test_%.c src/%.c $(wildcard headers/*.h)
	mkdir -p $(BUILD)
	$(HOST_CC) $(HOST_CFLAGS) -o $@ $(filter %.c,$^)

clean:
	rm -rf $(BUILD)
