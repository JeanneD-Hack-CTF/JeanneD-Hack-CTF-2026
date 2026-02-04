%{
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <string>

#include "logging.hh"
#include "wyrm_bytecode.hh"
#include "wyrm_vm.hh"

extern FILE *yyin;
extern Logger *logger;
WyrmVM vm;

void yyerror(const char *s) {
    std::string error = "Error: " + std::string(s);
    throw std::runtime_error(error);
}

void emit(InstructionType type, int operand = 0) {
    WyrmInstruction instr = WyrmInstruction(type, operand);
    vm.addInstruction(instr);
    #if 0
    std::string msg = "Parsing " + instr.toString();
    std::cerr << msg;
    #endif
}

int yyparse(void);
int yylex(void);
%}

%token START_NUM END_NUM DIGIT
%token PUSH POP LOAD STORE EXCH DUP ADD SUB MUL DIV XOR AND OR EQU NOT LSS GTR LEQ GEQ NEG JMP JFALSE JTRUE RET SYSCALL HALT
%token RAW

%%

program:
    statement_list
    ;

statement_list:
    statement
    | statement_list statement
    ;

number:
    START_NUM digits END_NUM {
        $$ = $2; // The value of the number
    }
    ;

digits:
    DIGIT {
        $$ = $1; // The value of the single digit
    }
    | digits DIGIT {
        $$ = $1 * 10 + $2; // Combine the digits into a single integer
    }
    ;

statement:
    PUSH number { 
        emit(InstructionType::PUSH, $2); 
    } 
    | POP { 
        emit(InstructionType::POP); 
    }
    | LOAD {
        emit(InstructionType::LOAD);
    }
    | STORE {
        emit(InstructionType::STORE);
    }
    | EXCH { 
        emit(InstructionType::EXCH); 
    }
    | DUP { 
        emit(InstructionType::DUP); 
    }
    | ADD { 
        emit(InstructionType::ADD); 
    }
    | SUB { 
        emit(InstructionType::SUB); 
    }
    | MUL { 
        emit(InstructionType::MUL); 
    }
    | DIV { 
        emit(InstructionType::DIV); 
    }
    | XOR {
        emit(InstructionType::XOR);
    }
    | AND { 
        emit(InstructionType::AND); 
    }
    | OR { 
        emit(InstructionType::OR); 
    }
    | EQU { 
        emit(InstructionType::EQU); 
    }
    | NOT { 
        emit(InstructionType::NOT); 
    }
    | LSS { 
        emit(InstructionType::LSS); 
    }
    | GTR { 
        emit(InstructionType::GTR); 
    }
    | LEQ { 
        emit(InstructionType::LEQ); 
    }
    | GEQ { 
        emit(InstructionType::GEQ); 
    }
    | NEG { 
        emit(InstructionType::NEG); 
    }
    | JMP number { 
        emit(InstructionType::JMP, $2);
    }
    | JFALSE number { 
        emit(InstructionType::JFALSE, $2);
    }
    | JTRUE number { 
        emit(InstructionType::JTRUE, $2); 
    }
    | SYSCALL number {
        emit(InstructionType::SYSCALL, $2);
    }
    | RAW number {
        emit(InstructionType::RAW, $2);
    }
    | RET {
        emit(InstructionType::RET);
    }
    | HALT { 
        emit(InstructionType::HALT); 
    }
    ;

%%
