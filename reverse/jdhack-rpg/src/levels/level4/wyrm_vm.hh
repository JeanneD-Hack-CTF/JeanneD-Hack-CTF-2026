#ifndef WYRM_VM__HH
#define WYRM_VM__HH

#include <iostream>
#include <vector>
#include <stdexcept>
#include <functional>
#include <string>

#include "logging.hh"
#include "wyrm_bytecode.hh"

class WyrmVM {
public:
    WyrmVM();
    void addInstruction(const WyrmInstruction& instruction);
    void reset();
    void execute();
    int top();
    bool isRunning() const;
    std::string toString() const;
#ifdef DEBUG
    void setLogger(Logger *logger);
#endif // DEBUG

private:
    std::vector<int> stack;
    std::vector<WyrmInstruction> program;
    size_t programCounter = 0; // Current position in the program
    bool running = true;
    Logger *logger = nullptr;

    void execute(WyrmInstruction& instruction);
    void push(int value);
    void pop();
    void load();
    void store();
    void exchange();
    void duplicate();
    void arithmetic(std::function<int(int, int)> operation);
    void logic(std::function<int(int, int)> operation);
    void comparison(std::function<bool(int, int)> operation);
    void unary(std::function<int(int)> operation);
    void syscall(int syscall);
};

#endif // !WYRM_VM__HH
