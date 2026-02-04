# Compiler
CC = gcc
# Compiler flags
CFLAGS = -I ../../ -fPIC -fvisibility=hidden

all:
	@echo "Building level_1"
	@$(CC) $(CFLAGS) level_1.c -shared -o level_1.so
	@cp level_1.so ..

clean:
	@rm -rf *.o *.so ../level_1.so
