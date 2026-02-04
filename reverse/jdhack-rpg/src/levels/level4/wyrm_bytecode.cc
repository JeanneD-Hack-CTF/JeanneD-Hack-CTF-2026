#include "wyrm_bytecode.hh"
#include <sstream>

// WyrmInstruction Implementation
WyrmInstruction::WyrmInstruction(InstructionType type, int operand)
    : type(type), operand(operand) {}

InstructionType WyrmInstruction::getType() const {
    return type;
}

int WyrmInstruction::getOperand() const {
    return operand;
}

void WyrmInstruction::setOperand(int value) {
    this->operand = value;
}

#if 0
// Only usefull in dev
std::string WyrmInstruction::toString() const {
    switch (type) {
      case InstructionType::PUSH: return "push " + std::to_string(operand);
        case InstructionType::POP: return "pop";
        case InstructionType::LOAD: return "load";
        case InstructionType::STORE: return "store";
        case InstructionType::EXCH: return "exch";
        case InstructionType::DUP: return "dup";
        case InstructionType::ADD: return "add";
        case InstructionType::SUB: return "sub";
        case InstructionType::MUL: return "mul";
        case InstructionType::DIV: return "div";
        case InstructionType::XOR: return "xor";
        case InstructionType::AND: return "and";
        case InstructionType::OR: return "or";
        case InstructionType::EQU: return "equ";
        case InstructionType::NOT: return "not";
        case InstructionType::LSS: return "lss";
        case InstructionType::GTR: return "gtr";
        case InstructionType::LEQ: return "leq";
        case InstructionType::GEQ: return "geq";
        case InstructionType::NEG: return "neg";
        case InstructionType::JMP: return "jmp " + std::to_string(operand);
        case InstructionType::JFALSE: return "jfalse " + std::to_string(operand);
        case InstructionType::JTRUE: return "jtrue " + std::to_string(operand);
        case InstructionType::SYSCALL: return "syscall " + std::to_string(operand);
        case InstructionType::RET: return "ret";
        case InstructionType::HALT: return "halt";
        case InstructionType::LABEL: return "label " + std::to_string(operand); 
        case InstructionType::RAW: return "raw " + std::to_string(operand);
        default: return "(Bad) " + std::to_string(static_cast<int>(type)); // throw std::runtime_error("Unknown instruction: " + std::to_string(static_cast<int>(type)));
    }
}
#endif

// WyrmBytecode Implementation
void WyrmBytecode::addInstruction(const WyrmInstruction& instruction) {
    instructions.push_back(instruction);
}

std::string WyrmBytecode::assemble() const {
   std::ostringstream bytecode;

   for (const auto& instruction : instructions) {
       // Add the instruction type as a string
       bytecode << encodeInstruction(instruction);

       // If there's an operand, add it as well
       int operand = instruction.getOperand();
       if (operand >= 0) {
           bytecode << " " << encodeOperand(operand);
       }
       bytecode << " ";
   }

   return bytecode.str();
}

std::string WyrmBytecode::encodeInstruction(const WyrmInstruction& instruction) const {
   switch (instruction.getType()) {
       case InstructionType::PUSH: return "Dah"; // Push
       case InstructionType::POP: return "Nol"; // From
       case InstructionType::LOAD: return "Uth"; // Command
       case InstructionType::STORE: return "Dein"; // Keep 
       case InstructionType::EXCH: return "Bodiis"; // Borrow
       case InstructionType::DUP: return "Feim"; // Fade
       case InstructionType::ADD: return "Gahrot"; // Steal
       case InstructionType::SUB: return "Thur"; // Overlord
       case InstructionType::MUL: return "Hadrim"; // Mind
       case InstructionType::DIV: return "Staadnau"; // Unbound
       case InstructionType::XOR: return "Evgir"; // Season
       case InstructionType::AND: return "Rotmulaag"; // Word of Power
       case InstructionType::OR: return "Kogaan"; // Blessing 
       case InstructionType::EQU: return "Ahrk"; // And
       case InstructionType::NOT: return "Folaas"; // Wrong
       case InstructionType::LSS: return "Qahnaar"; // Vanquish
       case InstructionType::GTR: return "Kest"; // Tempest
       case InstructionType::LEQ: return "Lahvraan"; // Gather 
       case InstructionType::GEQ: return "Onikaan"; // Wisdom 
       case InstructionType::NEG: return "Kriid"; // Slayer
       case InstructionType::JMP: return "Ahst"; // At
       case InstructionType::JFALSE: return "Nahlot"; // Silenced
       case InstructionType::JTRUE: return "Mindok"; // Knowable 
       case InstructionType::SYSCALL: return "Thu'um"; // Shout (Storm Voice)
       case InstructionType::RET: return "Daal"; // Return
       case InstructionType::HALT: return "Dinok"; // Death
       case InstructionType::RAW: return "Suleyk"; // Power 
       default: throw std::runtime_error("Unknown instruction");
   }
}

std::string WyrmBytecode::encodeOperand(int operand) const {
  if (operand < 0) {
    throw std::runtime_error("Cannot encode negative operand");
  }
  std::ostringstream encoded;
  std::vector<std::string> stringDigits;
  const char *digits[] = {
      "Onik",       // Wise
      "Bormah",     // Father
      "Qethsegol",  // Stone 
      "Ruvaak",     // Raven 
      "Sahqon",     // Crimson
      "Tah",        // Pack 
      "Ul",         // Eternity 
      "Vahrukt",    // Memory
      "Werid",      // Praise 
      "Zu'u",       // I am 
  };

  // Convert each digit to a string
  int number = operand;
  do {
    int digit = number % 10; // Get the last digit
    stringDigits.insert(stringDigits.begin(), digits[digit]); // Insert at the beginning
    number /= 10; // Remove the last digit
  } while (number > 0);

  // Encode into the final string
  encoded << "Osos "; // Some
  for (std::string digit: stringDigits) {
    encoded << digit << " ";
  }
  encoded << "Oblaan"; // End
  return encoded.str();
}

WyrmInstruction& WyrmBytecode::getInstruction(size_t index) {
    return instructions[index]; // Return a non-const reference
}

const std::vector<WyrmInstruction>& WyrmBytecode::getInstructions() const {
    return instructions;
}

