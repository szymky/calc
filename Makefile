
TARGET  := main
SRC_DIR := src
BIN_DIR := bin

CC      := gcc
CFLAGS  := -Wall -Wextra -std=gnu17 -O2 -g
ASFLAGS :=
LDFLAGS :=
LDLIBS  :=

SRCS := $(shell find $(SRC_DIR) -type f \( -name '*.c' -o -name '*.s' -o -name '*.S' \))

OBJS := $(SRCS:$(SRC_DIR)/%=$(BIN_DIR)/%.o)
DEPS := $(filter %.d,$(OBJS:.o=.d))

EXE := $(BIN_DIR)/$(TARGET)
.PHONY: all clean run

all: $(EXE)

$(EXE): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(BIN_DIR)/%.c.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BIN_DIR)/%.s.o: $(SRC_DIR)/%.s
	@mkdir -p $(dir $@)
	$(CC) $(ASFLAGS) -c $< -o $@

$(BIN_DIR)/%.S.o: $(SRC_DIR)/%.S
	@mkdir -p $(dir $@)
	$(CC) $(ASFLAGS) -MMD -MP -c $< -o $@

run: $(EXE)
	./$(EXE)

clean:
	rm -rf $(BIN_DIR)

-include $(DEPS)
