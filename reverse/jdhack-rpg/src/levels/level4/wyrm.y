%{
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>

#include "logging.hh"
#include "wyrm_bytecode.hh"
#include "symbol_table.hh"

#define NO_OPERAND          (-1)
#define LABEL_PLACEHOLDER   (-2)

extern char yytext[];
extern int column;
extern int line;
extern FILE *yyin;
extern Logger *logger;

WyrmBytecode bytecode;
SymbolTable symbtab; 
unsigned long int current_address = 0;

void emit(InstructionType type, int operand = NO_OPERAND) {
    bytecode.addInstruction(WyrmInstruction(type, operand));
    current_address += 1; 
}

void recordUsage(std::string label, unsigned long int address) {
  // First lookup symbol
  Symbol *s = symbtab.getSymbol(label);
  if (s == nullptr) {
    // Symbol does not exists, create it 
    symbtab.addSymbol(label, LABEL_PLACEHOLDER);
    s = symbtab.getSymbol(label);
    assert(s != nullptr);
  } 
  // Record usage
  s->addUsage(current_address);
  std::string msg = "Adding reference to " + s->name + " at " + std::to_string(address);
  logger->info() << msg;
}

void resolve_labels() {
    logger->info() << "Symbol table:";
    if (logger->getLevel() <= Logger::INFO) {
      symbtab.printSymbols();
    }
    for (size_t i = 0; i < bytecode.getInstructions().size(); ++i) {
        WyrmInstruction instr = bytecode.getInstructions()[i];
        InstructionType type = instr.getType();
        if ((type == InstructionType::JMP || type == InstructionType::JFALSE || type == InstructionType::JTRUE || type == InstructionType::PUSH) && instr.getOperand() == LABEL_PLACEHOLDER) {
            // Replace placeholder with actual address
            Symbol *symb = symbtab.getSymbolFromLocation(i);
            if (symb == nullptr) {
              std::string error = "undefined symbol at location " + std::to_string(i);
              throw std::runtime_error(error);
            }
            bytecode.getInstruction(i) = WyrmInstruction(type, symb->address);
#if 0
            std::string msg = "Updating label: " + bytecode.getInstruction(i).toString();
            logger->info() << msg;
#endif
        }
    }
}

void yyerror(const char *s) {
  std::string error = "Error at " + std::to_string(line) + ":" + std::to_string(column) + ": " + s;
  throw std::runtime_error(error);
}

int yyparse(void);
int yylex(void);
%}

// Add include requirement for std::vector
%code requires{
    #include <string>
    #include <vector>
}


// Union of all the values possible for the nodes 
%union {
	std::string *label;
  std::string *literal;
  long long int number;
  std::vector<long long int> *numbers;
}

%token <number> NUMBER
%token <label> LABEL
%token <literal> STRING_LITERAL
%token PUSH POP LOAD STORE EXCH DUP ADD SUB MUL DIV XOR AND OR EQU NOT LSS GTR LEQ GE GEQ NEG JMP JFALSE JTRUE RET SYSCALL HALT 
%token DATA COLON COMMA

%type <numbers> data_item;
%type <numbers> data_list;

%start program 

%%

program: 
    statement_list { resolve_labels(); }
    ;

statement_list:
    statement
    | statement_list statement 
    ;

data_item:
    NUMBER {
      $$ = new std::vector<long long int>();
      $$->push_back($1);
    }
    | STRING_LITERAL {
      $$ = new std::vector<long long int>();
      for (auto &ch : *$1) {
         $$->push_back(static_cast<int>(ch));
      }
    }
    ;

data_list:
    data_item {
      $$ = $1;
    }
    | data_list COMMA data_item {
      $$ = $1;
      // Concatenate the item to the current list
      $$->insert($$->end(), $3->begin(), $3->end());
      // $$->push_back($3);
    }
    ;

statement:
    LABEL COLON { 
        Symbol *s = symbtab.getSymbol(*$1);
        if (s == nullptr) {
          symbtab.addSymbol(*$1, current_address);
          std::string msg = "Parsing label '" + *$1 + "' at " + std::to_string(current_address);
          logger->info() << msg;
        } else if (s->address != LABEL_PLACEHOLDER) {
          std::string error = "label '" + *$1 + "' already defined";
          yyerror(error.c_str());
        } else {
          // Symbol was referenced before declaration. Update address placeholder 
          s->address = current_address;
          std::string msg = "Parsing label '" + *$1 + "' at " + std::to_string(current_address);
          logger->info() << msg;
        }
    }
    | DATA data_list {
       for (long long int value: *$2) {
          emit(InstructionType::RAW, value);
       }
    }
    | PUSH NUMBER { 
        emit(InstructionType::PUSH, $2); 
    }
    | PUSH LABEL {
        recordUsage(*$2, current_address);
        emit(InstructionType::PUSH, LABEL_PLACEHOLDER); 
    } 
    | LOAD {
        emit(InstructionType::LOAD);
    }
    | STORE {
        emit(InstructionType::STORE);
    }
    | POP { 
        emit(InstructionType::POP); 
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
    | JMP LABEL { 
        recordUsage(*$2, current_address);
        emit(InstructionType::JMP, LABEL_PLACEHOLDER); 
    }
    | JFALSE LABEL { 
        recordUsage(*$2, current_address);
        emit(InstructionType::JFALSE, LABEL_PLACEHOLDER);
    }
    | JTRUE LABEL { 
        recordUsage(*$2, current_address);
        emit(InstructionType::JTRUE, LABEL_PLACEHOLDER);
    }
    | SYSCALL NUMBER {
        if ($2 < Syscall::READ || $2 >= Syscall::MAX_SYSCALL) {
          std::string error = "Invalid syscall number " + std::to_string($2);
          yyerror(error.c_str());
        }
        emit(InstructionType::SYSCALL, $2);
    }
    | RET {
        emit(InstructionType::RET);
    }
    | HALT { 
        emit(InstructionType::HALT); 
    }
    ;

%%

