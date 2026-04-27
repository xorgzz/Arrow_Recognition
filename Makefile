# Compiler and flags
CC = gcc
CFLAGS = -Ilib -Wall -Wextra -g

# Directories
LIB_DIR = lib
OBJ_DIR = obj

# Files
TARGET = arrow_recog
SRCS = main.c $(wildcard $(LIB_DIR)/*.c)
# This converts lib/file.c to obj/file.o and main.c to obj/main.o
OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)

# Default rule
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

# Compile source files into object files
$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Create the object directory if it doesn't exist
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Clean up build artifacts
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean
