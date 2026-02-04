SHELL := /bin/bash
# Source files
SRCS = utils.c debug_console.c random.c player.c list.c choices.c ressources.c window.c level_loader.c main.c 
# Object files
OBJS = $(SRCS:.c=.o) 
# Compiler
CC = gcc
# Linking flags
LDFLAGS = `pwd`/libncurses.a -ldl -lm -static 
# Compiler
CFLAGS = -I./ncurses/build/include/ -Wall -fvisibility=hidden 
TARGET = jdhack-rpg

LEVELS_DIR = levels

default: help

help: # Show help for each of the Makefile recipes.
	@grep -E '^[a-zA-Z0-9 -]+:.*#'  Makefile | sort | while read -r l; do printf "\033[1;32m$$(echo $$l | cut -f 1 -d':')\033[00m:$$(echo $$l | cut -f 2- -d'#')\n"; done 

# May require to install following packages:
# apt install -y build-essential git cmake libogg-dev libvorbis-dev libmpg123-dev libasound2-dev
build-dependencies: # Build the software dependencies
	@if [ ! -f libncurses.a ]; then 																	\
		echo "[+] Building ncurses in static mode"; 										\
		rm -rf ncurses; 																								\
		git clone https://github.com/mirror/ncurses/; 									\
		mkdir ncurses/build; 																					  \
		cd ncurses/build; 																						  \
		../configure --with-normal && make -j8;													\
		cd ../..; 																										  \
		cp ncurses/build/lib/libncurses.a .;														\
	else 																															\
		echo "[+] libncurses.a already exists. Skipping."; 							\
	fi

# if [ ! -f miniaudio.h ]; then 																		\
# 	echo "[+] Getting miniaudio"; 																\
# 	curl https://raw.githubusercontent.com/mackron/miniaudio/master/miniaudio.h -o miniaudio.h; \
# 	curl https://raw.githubusercontent.com/mackron/miniaudio/master/miniaudio.c -o miniaudio.c; \
# else																															\
# 	echo "[+] miniaudio.h/c already exists. Skipping."; 							\
# fi

build-ressources: # Build the game ressources 
	@echo "[+] Generating game ressources"
	@python3 scripts/gen-ressource.py ressources -o . 

build-exports: # Build API exports 
	@echo "[+] Exporting API functions"
	@python3 scripts/export-api.py . -o .

levels: # Rule to compile levels
	@echo "[+] Building levels"
	@$(MAKE) -C ./levels/level1/ all
	@$(MAKE) -C ./levels/level2/ all
	@$(MAKE) -C ./levels/level3/ all
	@$(MAKE) -C ./levels/level4/ all

# Rule to link object files to create the executable
$(TARGET): $(OBJS) 
	@echo "[+] Linking"
	@$(CC) $(CFLAGS) -o $@ $^ raw_ressources.o $(LDFLAGS) 

# Rule to compile source files into object files
%.o: %.c
	@echo "[+] Compiling $<"
	@$(CC) $(CFLAGS) -c $< -o $@

release: # Build the challenge in release mode
release: CFLAGS += -O2
release: build-dependencies build-ressources build-exports levels $(TARGET) 
	@strip $(TARGET) 
	@echo "[+] Done"

debug: # Build the challenge in debugging mode
debug: CFLAGS += -g -DDEBUG
debug: build-dependencies build-ressources build-exports levels $(TARGET) 
	@echo "[+] Done"

format: # Format source files
	@echo "[+] Formatting code"
	@find . -maxdepth 1 -type f -name '*.h' -exec clang-format -style=google -i {} \;
	@find . -maxdepth 1 -type f -name '*.c' ! -name 'raw_ressources.c' -exec clang-format -style=google -i {} \;
	@find ./levels/ -type f -name '*.h' -exec clang-format -style=google -i {} \;
	@find ./levels/ -type f -name '*.c*' -exec clang-format -style=google -i {} \;
	@echo "[+] Done"

clean: # Clean challenge artefacts
	@echo "[+] Cleaning..."
	@rm -rf $(TARGET) $(OBJS) API_export.h player.save 
	@$(MAKE) -B clean -C ./levels/level1/
	@$(MAKE) -B clean -C ./levels/level2/
	@$(MAKE) -B clean -C ./levels/level3/
	@$(MAKE) -B clean -C ./levels/level4/

fullclean: # Clean everything 
fullclean: clean
	@rm -rf miniaudio.h miniaudio.c ncurses *.a raw_ressources.* .raw_hash .hash
