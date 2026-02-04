#ifndef SYMBOL_TABLE__HH
#define SYMBOL_TABLE__HH

class Symbol {
public:
    std::string name;
    long long int address;
    std::vector<size_t> usageLocations; // Store locations of usage

    Symbol(const std::string& name, long long int address)
        : name(name), address(address) {}

    void addUsage(size_t location) {
        usageLocations.push_back(location);
    }
};


class SymbolTable {
public:
    void addSymbol(const std::string& name, long long int address) {
        Symbol *symb = new Symbol(name, address);
        table.push_back(symb);
    }

    Symbol* getSymbol(const std::string& name) {
        for (Symbol *symb: table) {
          if (symb->name == name) {
            return symb;
          }
        }
        return nullptr; // Symbol not found
    }

    Symbol *getSymbolFromLocation(size_t location) {
        // We assume that one location can only reference a single symbol
        for (Symbol *symb: table) {
          for (size_t loc: symb->usageLocations) {
            if (loc == location) {
              return symb;
            }
          }
        }
        return nullptr; // Symbol not found
    }

    void printSymbols() {
        for (Symbol *symb: table) {
            std::cout << "Name: " << symb->name 
                      << ", Address: " << symb->address
                      << ", References: ";
            for (size_t addr: symb->usageLocations) {
                std::cout << addr << " ";
            }
            std::cout << std::endl;
        }
    }

private:
    std::vector<Symbol*> table;
};

#endif // !SYMBOL_TABLE__HH
