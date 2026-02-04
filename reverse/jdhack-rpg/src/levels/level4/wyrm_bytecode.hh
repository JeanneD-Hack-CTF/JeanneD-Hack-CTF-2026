#ifndef WYRM_BYTECODE__HH
#define WYRM_BYTECODE__HH

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

enum class InstructionType {
    PUSH,
    POP,
    LOAD,
    STORE,
    EXCH,
    DUP,
    ADD,
    SUB,
    MUL,
    DIV,
    XOR,
    AND,
    OR,
    EQU,
    NOT,
    LSS,
    GTR,
    LEQ,
    GEQ,
    NEG,
    JMP,
    JFALSE,
    JTRUE,
    RET,
    SYSCALL,
    HALT,
    // These are not real instructions, but allow to keep the same way of encoding
    LABEL,
    RAW
};

enum Syscall {
  READ = 1,
  WRITE,
  MAX_SYSCALL
};

class WyrmInstruction {
public:
    WyrmInstruction(InstructionType type, int operand = 0);
    
    InstructionType getType() const;
    int getOperand() const;
    void setOperand(int value);
#if 0
    std::string toString() const;
#endif

private:
    InstructionType type;
    int operand; // Used for immediate values or jump addresses
};

class WyrmBytecode {
public:
    void addInstruction(const WyrmInstruction& instruction);
    std::string assemble() const;
    const std::vector<WyrmInstruction>& getInstructions() const;
    WyrmInstruction& getInstruction(size_t index);

private:
    std::vector<WyrmInstruction> instructions;

    std::string encodeInstruction(const WyrmInstruction& instruction) const;
    std::string encodeOperand(int operand) const;
};

#endif // !WYRM_BYTECODE__HH
