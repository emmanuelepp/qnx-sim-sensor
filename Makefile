CC = qcc
CFLAGS = -Vgcc_ntox86_64 -Wall -Wextra -g
BUILD = build
TARGET = $(BUILD)/sim-sensor

.PHONY: all clean

all: $(TARGET)

$(TARGET): src/main.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -rf $(BUILD)
