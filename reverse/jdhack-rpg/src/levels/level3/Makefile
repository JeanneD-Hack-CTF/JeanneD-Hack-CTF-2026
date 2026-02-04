SHELL := /bin/bash
# Source files
SRCS = flag.cc room.cc dungeon.cc enemy.cc level_3.cc
# Object files
OBJS = $(SRCS:.cc=.o)
# Compiler
CC = g++
# Compiler flags
CFLAGS = -I ../../ -fPIC -fvisibility=hidden

all: $(OBJS)
	@echo "Building level_3"
	@$(CC) $(CFLAGS) $^ -shared -o level_3.so
	@strip level_3.so
	@cp level_3.so ..

# Rule to compile source files into object files
%.o: %.cc
	@echo "[+] Compiling $<"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf *.o *.so ../level_3.so
