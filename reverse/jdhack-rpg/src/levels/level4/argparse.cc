#include "argparse.hh"

ArgumentParser::ArgumentParser(const std::string& name) : name(name) {}

void ArgumentParser::addOption(const std::string& shortOpt, const std::string& longOpt, const std::string& description, bool isSwitch) {
    shortOptions[shortOpt] = {longOpt, description, "", isSwitch};
    longOptions[longOpt] = {shortOpt, description, "", isSwitch};
}

bool ArgumentParser::parse(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            printHelp();
            exit(0);
        } else if (arg.rfind("--", 0) == 0) {
            if (!handleLongOption(arg.substr(2), i, argc, argv)) {
                return false;
            }
        } else if (arg.rfind("-", 0) == 0) {
            if (!handleShortOption(arg.substr(1), i, argc, argv)) {
                return false;
            }
        } else {
            positionalArgs.push_back(arg);
        }
    }
    return true;
}

const std::vector<std::string>& ArgumentParser::getPositionalArgs() const {
    return positionalArgs;
}

std::string ArgumentParser::getOptionValue(const std::string& opt) const {
    auto it = shortOptions.find(opt);
    if (it != shortOptions.end()) {
        return it->second.value;
    }
    it = longOptions.find(opt);
    if (it != longOptions.end()) {
        return it->second.value;
    }
    return "";
}

bool ArgumentParser::handleLongOption(const std::string& opt, int& i, int argc, char* argv[]) {
    if (longOptions.find(opt) != longOptions.end()) {
        if (longOptions[opt].isSwitch) {
            longOptions[opt].value = "true";
            shortOptions[longOptions[opt].opt].value = "true";
        } else if (i + 1 < argc) {
            std::string value = argv[++i]; // Get the next argument as the value
            longOptions[opt].value = value;
            shortOptions[longOptions[opt].opt].value = value;
        } else {
            std::cerr << "Missing option for --" << opt << std::endl;
            return false;
        }
    } else {
        std::cerr << "Unknown option: --" << opt << std::endl;
        return false;
    }
    return true;
}

bool ArgumentParser::handleShortOption(const std::string& opt, int& i, int argc, char* argv[]) {
    if (shortOptions.find(opt) != shortOptions.end()) {
        if (shortOptions[opt].isSwitch) {
            shortOptions[opt].value = "true";
            longOptions[shortOptions[opt].opt].value = "true";
        } else if (i + 1 < argc) {
            std::string value = argv[++i]; // Get the next argument as the value
            shortOptions[opt].value = value;
            longOptions[shortOptions[opt].opt].value = value;
        } else {
            std::cerr << "Missing option for -" << opt << std::endl;
            return false;
        }
    } else {
        std::cerr << "Unknown option: -" << opt << std::endl;
        return false;
    }
    return true;
}

void ArgumentParser::printHelp() {
    std::cout << "Usage: " << name << " [options] [args]\n";
    std::cout << "Options:\n";
    for (const auto& [shortOpt, opt] : shortOptions) {
        std::cout << "  -" << shortOpt << ", --" << opt.opt << ": " << opt.description << std::endl;
    }
}
