SHELL := /bin/bash
# Source files
SRCS = ripemd160.c level_2.c
# Object files
OBJS = $(SRCS:.c=.o)
# Compiler
CC = gcc
# Compiler flags
CFLAGS = -I ../../ -fPIC -fvisibility=hidden

all: $(OBJS)
	@echo "Building level_2"
	@$(CC) $(CFLAGS) $^ -shared -o level_2.so
	@strip level_2.so
	@cp level_2.so ..

# Rule to compile source files into object files
%.o: %.c
	@echo "[+] Compiling $<"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf *.o *.so ../level_2.so
