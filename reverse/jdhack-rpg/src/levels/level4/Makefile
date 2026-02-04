SHELL := /bin/bash

# Compiler sources
WYRMC_C = argparse.cc wyrm_bytecode.cc wyrmc_main.cc
WYRMC_O = $(WYRMC_C:.cc=.o)

# Level files
LEVEL_C = level_4.cc wyrm_vm.cc wyrm_bytecode.cc
LEVEL_O = $(LEVEL_C:.cc=.o)

# Compiler
CC = g++
# Compiler flags
CFLAGS = -fno-rtti -I ../../ -fPIC -fvisibility=hidden

all: gen_chall wyrm_parser level4 

level4: $(LEVEL_O)
	@echo "[+] Compiling bytecode.yy.cc"
	@$(CC) $(CFLAGS) -c bytecode.yy.cc -o bytecode.yy.cc.o
	@echo "[+] Compiling bytecode.tab.cc"
	@$(CC) $(CFLAGS) -c bytecode.tab.cc -o bytecode.tab.cc.o
	@echo "[+] Building level_4"
	@$(CC) $(CFLAGS) $^ bytecode.yy.cc.o bytecode.tab.cc.o -shared -o level_4.so
	@strip level_4.so
	@cp level_4.so ..

gen_chall: wyrmc_parser wyrmc 
	@echo "[+] Compiling challenge"
	@python3 flag-gen.py > chall.wyrm 
	@./wyrmc chall.wyrm -o chall.wyrmb
	@echo -e "#ifndef CHALL__H\n#define CHALL__H\n\nstd::string chall_bytecode = \"`cat chall.wyrmb`\";\n\n#endif" > chall.h

wyrmc_parser:
	@echo "[+] Building scanner with flex"
	@flex --header-file=wyrm.h -o wyrm.yy.cc wyrm.l
	@echo "[+] Building parser with bison"
	@bison --defines=wyrm.tab.h -o wyrm.tab.cc wyrm.y

wyrm_parser:
	@echo "[+] Building scanner with flex"
	@flex --header-file=bytecode.h -o bytecode.yy.cc bytecode.l
	@echo "[+] Building parser with bison"
	@bison --defines=bytecode.tab.h -o bytecode.tab.cc bytecode.y

wyrmc: $(WYRMC_O)
	@echo "[+] Compiling wyrm.yy.cc"
	@$(CC) $(CFLAGS) -c wyrm.yy.cc -o wyrm.yy.cc.o
	@echo "[+] Compiling wyrm.tab.cc"
	@$(CC) $(CFLAGS) -c wyrm.tab.cc -o wyrm.tab.cc.o
	@echo "[+] Compiling wyrmc"
	@$(CC) $(CFLAGS) $^ wyrm.yy.cc.o wyrm.tab.cc.o -o $@ 

# Rule to compile source files into object files
%.o: %.cc
	@echo "[+] Compiling $<"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf wyrmc *.o *.so wyrm.yy.cc wyrm.h wyrm.tab.h wyrm.tab.cc bytecode.yy.cc bytecode.h bytecode.tab.h bytecode.tab.cc chall.wyrm chall.wyrmb ../level_4.so
