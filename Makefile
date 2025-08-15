CC = gcc
CFLAGS = -Wall -Wextra
BUILD_DIR = build
SRC_DIR = src

.PHONY: all clean

all: $(BUILD_DIR)/main | $(BUILD_DIR)
	$(BUILD_DIR)/main

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/main: $(BUILD_DIR)/main.o $(BUILD_DIR)/list.o $(BUILD_DIR)/storage.o $(BUILD_DIR)/util.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/main.o: $(SRC_DIR)/main.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $^ -o $@

$(BUILD_DIR)/list.o: $(SRC_DIR)/list.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $^ -o $@

$(BUILD_DIR)/storage.o: $(SRC_DIR)/storage.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $^ -o $@

$(BUILD_DIR)/util.o: $(SRC_DIR)/util.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $^ -o $@

clean:
	rm -rf $(BUILD_DIR)