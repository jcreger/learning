CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c17 -Iinclude -MMD -MP -g
LDFLAGS = -g

SRC_DIR = src
BUILD_DIR = build

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

main: $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o main

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) main

-include $(DEPS)

.PHONY: clean
