#ifndef ARGPARSE__HH
#define ARGPARSE__HH

#include <iostream>
#include <map>
#include <vector>
#include <string>

class ArgumentParser {
public:
    ArgumentParser(const std::string& name);
    void addOption(const std::string& shortOpt, const std::string& longOpt, const std::string& description, bool isSwitch = false);
    bool parse(int argc, char* argv[]);
    const std::vector<std::string>& getPositionalArgs() const;
    std::string getOptionValue(const std::string& opt) const;

private:
    struct Option {
        std::string opt;
        std::string description;
        std::string value; // To store the value of the option
        bool isSwitch;
    };

    std::string name;
    std::map<std::string, Option> shortOptions;
    std::map<std::string, Option> longOptions;
    std::vector<std::string> positionalArgs;

    bool handleLongOption(const std::string& opt, int& i, int argc, char* argv[]);
    bool handleShortOption(const std::string& opt, int& i, int argc, char* argv[]);
    void printHelp();
};

#endif // !ARGPARSE__HH
