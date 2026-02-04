#include <sstream>
#include <limits>

#include "window.h"

#include "wyrm_vm.hh"

//#define DEBUG     

WyrmVM::WyrmVM() {
  // Initialize the stack
  stack.reserve(256); // Reserve space for the stack
}

void WyrmVM::addInstruction(const WyrmInstruction& instruction) {
    program.push_back(instruction);
}

void WyrmVM::reset() {
    programCounter = 0; // Current position in the program
    running = true;
    stack.clear();
    stack.reserve(256);
}

int WyrmVM::top() {
    return stack.back();
}

void WyrmVM::execute() {
    while (programCounter < program.size() && running) {
        execute(program[programCounter]);
    }
}

#ifdef DEBUG 
void WyrmVM::setLogger(Logger *logger) {
  this->logger = logger;
}
#endif

void WyrmVM::execute(WyrmInstruction& instruction) {
#ifdef DEBUG
    if (logger != nullptr) {
      std::string msg = "[" + std::to_string(programCounter) + "] " + instruction.toString();
      logger->info() << msg;
    }
#endif
    switch (instruction.getType()) {
        case InstructionType::PUSH:
            push(instruction.getOperand()); 
            break;
        case InstructionType::POP:
            pop();
            break;
        case InstructionType::LOAD:
            load();
            break;
        case InstructionType::STORE:
            store();
            break;
        case InstructionType::EXCH:
            exchange();
            break;
        case InstructionType::DUP:
            duplicate();
            break;
        case InstructionType::ADD:
            arithmetic([](int a, int b) { return a + b; });
            break;
        case InstructionType::SUB:
            arithmetic([](int a, int b) { return a - b; });
            break;
        case InstructionType::MUL:
            arithmetic([](int a, int b) { return a * b; });
            break;
        case InstructionType::DIV:
            arithmetic([](int a, int b) { return a / b; });
            break;
        case InstructionType::XOR:
            arithmetic([](int a, int b) { return a ^ b; });
            break;
        case InstructionType::AND:
            logic([](int a, int b) { return a & b; });
            break;
        case InstructionType::OR:
            logic([](int a, int b) { return a | b; });
            break;
        case InstructionType::EQU:
            comparison([](int a, int b) { return a == b; });
            break;
        case InstructionType::NOT:
            unary([](int a) { return !a; });
            break;
        case InstructionType::LSS:
            comparison([](int a, int b) { return a < b; });
            break;
        case InstructionType::GTR:
            comparison([](int a, int b) { return a > b; });
            break;
        case InstructionType::LEQ:
            comparison([](int a, int b) { return a <= b; });
            break;
        case InstructionType::GEQ:
            comparison([](int a, int b) { return a >= b; });
            break;
        case InstructionType::NEG:
            unary([](int a) { return -a; });
            break;
        case InstructionType::JMP:
            programCounter = instruction.getOperand(); // Jump to the specified address
            return; // Skip the increment of programCounter
        case InstructionType::JFALSE:
            if (stack.back() == 0) {
                programCounter = instruction.getOperand(); // Jump if false
                return; // Skip the increment of programCounter
            }
            break;
        case InstructionType::JTRUE:
            if (stack.back() != 0) {
                programCounter = instruction.getOperand(); // Jump if true
                return; // Skip the increment of programCounter
            }
            break;
        case InstructionType::RET:
            // Jump to the return address located on top of the stack 
            programCounter = stack.back(); pop();
            return; // Skip the increment of programCounter
        case InstructionType::SYSCALL:
            syscall(instruction.getOperand());
            break;
        case InstructionType::HALT:
            running = false;
            return; // Skip the increment of programCounter
        default:
#ifdef DEBUG
            throw std::runtime_error("Unhandled instruction: " + instruction.toString());
#else 
            running = false; 
            return; // Skip the increment of programCounter
#endif

    }
    programCounter++; // Increment the program counter for the next instruction
}

bool WyrmVM::isRunning() const {
  return running;
}

#ifdef DEBUG
std::string WyrmVM::toString() const {
    std::ostringstream res;
    res << "Program Memory: " << std::endl;
    for (size_t addr = 0; addr < program.size(); ++addr) {
      res << "[" << std::to_string(addr) << "] " << program[addr].toString();
      if (addr == programCounter) {
        res << " <===== PC";
      }
      res << std::endl;
    }
    res << "Current Stack: " << std::endl;
    int size = stack.size();
    while (size > 0) {
      --size;
      res << stack[size] << std::endl;
    }
    return res.str(); 
}
#endif

void WyrmVM::push(int value) {
  stack.push_back(value);
}

void WyrmVM::pop() {
  if (stack.empty()) {
#ifdef DEBUG
    throw std::runtime_error("Stack underflow");
#else 
    throw std::runtime_error(""); 
#endif
  }
  stack.pop_back();
}

void WyrmVM::load() {
  if (stack.empty()) {
#ifdef DEBUG
    throw std::runtime_error("Stack underflow");
#else 
    throw std::runtime_error(""); 
#endif
  }
  unsigned long int addr = stack.back(); stack.pop_back();
  if (program.size() < addr) {
#ifdef DEBUG
    throw std::runtime_error("Out of bound error");
#else 
    throw std::runtime_error(""); 
#endif
  }
  WyrmInstruction instr = program[addr];
  if (instr.getType() == InstructionType::RAW) {
    stack.push_back(instr.getOperand());
  } else {
    stack.push_back(static_cast<int>(instr.getType()));
  }
}

void WyrmVM::store() {
  if (stack.size() < 2) {
#ifdef DEBUG
    throw std::runtime_error("Stack underflow");
#else 
    throw std::runtime_error(""); 
#endif
  }
  unsigned long int value = stack.back(); stack.pop_back();
  unsigned long int addr = stack.back(); stack.pop_back();
  if (program.size() < addr) {
#ifdef DEBUG
    throw std::runtime_error("Out of bound error");
#else 
    throw std::runtime_error(""); 
#endif
  }
  WyrmInstruction instr = program[addr];
  if (instr.getType() == InstructionType::RAW) {
    instr.setOperand(value);
  } else {
    // @TODO: For now we only change the instruction type and not the operand value, this means 
    //        that if we change, for example, an 'add' to a 'push', the value will stay the same (push 0)
    instr = WyrmInstruction(static_cast<InstructionType>(value), instr.getOperand());
  }
  // Update instruction
  program[addr] = instr;
}

void WyrmVM::exchange() {
  if (stack.size() < 2) {
#ifdef DEBUG
    throw std::runtime_error("Not enough items to exchange");
#else 
    throw std::runtime_error(""); 
#endif
  }
  std::swap(stack[stack.size() - 1], stack[stack.size() - 2]);
}

void WyrmVM::duplicate() {
  if (stack.empty()) {
#ifdef DEBUG
    throw std::runtime_error("Stack is empty, cannot duplicate");
#else 
    throw std::runtime_error(""); 
#endif
  }
  stack.push_back(stack.back());
}

void WyrmVM::arithmetic(std::function<int(int, int)> operation) {
  if (stack.size() < 2) {
#ifdef DEBUG
    throw std::runtime_error("Not enough items for arithmetic operation");
#else 
    throw std::runtime_error(""); 
#endif
  }
  int b = stack.back(); stack.pop_back();
  int a = stack.back(); stack.pop_back();
  stack.push_back(operation(a, b));
}

void WyrmVM::logic(std::function<int(int, int)> operation) {
  if (stack.size() < 2) {
#ifdef DEBUG
    throw std::runtime_error("Not enough items for logic operation");
#else 
    throw std::runtime_error(""); 
#endif
  }
  int b = stack.back(); stack.pop_back();
  int a = stack.back(); stack.pop_back();
  stack.push_back(operation(a, b));
}

void WyrmVM::comparison(std::function<bool(int, int)> operation) {
  if (stack.size() < 2) {
#ifdef DEBUG
    throw std::runtime_error("Not enough items for comparison");
#else 
    throw std::runtime_error(""); 
#endif
  }
  int b = stack.back(); stack.pop_back();
  int a = stack.back(); stack.pop_back();
  stack.push_back(operation(a, b) ? 1 : 0);
}

void WyrmVM::unary(std::function<int(int)> operation) {
  if (stack.empty()) {
#ifdef DEBUG
    throw std::runtime_error("Stack is empty, cannot perform unary operation");
#else 
    throw std::runtime_error(""); 
#endif
  }
  int a = stack.back(); stack.pop_back();
  stack.push_back(operation(a));
}

// Global vector to store characters and mimic stdin
static std::vector<char> stdinVector;
static std::vector<char> stdoutVector;

void WyrmVM::syscall(int syscall) {
   switch (syscall) {
     case Syscall::READ:
       {
          if (stdinVector.empty()) {
            // Stdin is empty, trigger read 
            std::string s = std::string(stdoutVector.begin(), stdoutVector.end());
            // 'Flush' the stdout
            stdoutVector.clear();
            char *input = window_prompt(s.c_str());
            for (char *ptr = input; *ptr != 0; ++ptr) {
              stdinVector.push_back(*ptr);
            }
            // window_prompt does not insert newline, add it ourselves
            stdinVector.push_back('\n');
          } 
          char c = stdinVector.front();
          stdinVector.erase(stdinVector.begin());
          stack.push_back(c); // Push the read value onto the stack
       }
       break;
     case Syscall::WRITE:
       {
          if (stack.empty()) {
#ifdef DEBUG
             throw std::runtime_error("Stack is empty, cannot print");
#else 
             throw std::runtime_error(""); 
#endif
          }
          if (stack.back() < 0 || stack.back() > 255) {
#ifdef DEBUG
             throw std::runtime_error("Hex value out of range (0-255)");
#else 
             throw std::runtime_error(""); 
#endif
          }
          char c = static_cast<char>(stack.back());
          if (c != '\n') {
              stdoutVector.push_back(c);
          } else {
              std::string s = std::string(stdoutVector.begin(), stdoutVector.end());
              window_msg(s.c_str());
              // 'Flush' the stdout
              stdoutVector.clear();
          }
       }
       break;
     default:
#ifdef DEBUG
       throw std::runtime_error("Unknown syscall");
#else 
       throw std::runtime_error(""); 
#endif
       break;
   }
}
