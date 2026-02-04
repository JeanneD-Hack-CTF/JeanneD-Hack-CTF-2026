#include <iostream>
#include <fstream>

#include "bytecode.tab.h"
#include "wyrm_vm.hh"
#include "argparse.hh"
#include "logging.hh"

extern int yyparse(void);
extern FILE *yyin;
extern WyrmVM vm;

Logger *logger = nullptr;

int main(int argc, char *argv[]) {
  ArgumentParser parser("wyrm");

  // Define options
  parser.addOption("h", "help", "Display this help message");
  parser.addOption("v", "version", "Display the version information", true);
  parser.addOption("d", "debug", "Enable VM debugging", true);

  // Parse arguments
  if (!parser.parse(argc, argv)) {
    return -1;
  }

  if (!parser.getOptionValue("v").empty()) {
    std::cout << "wyrmc version 1.0" << std::endl;
    return 0;
  }

  bool debug = !parser.getOptionValue("d").empty();
  if (debug) {
    logger = new Logger(std::cout, Logger::INFO);
  } else {
    logger = new Logger(std::cout, Logger::WARNING);
  }

  // Handle positional arguments
  const auto& positionalArgs = parser.getPositionalArgs();
  if (positionalArgs.empty()) {
    logger->error() << "no input files";
    return 1;
  }
  for (const auto& arg : positionalArgs) {
      // std::cout << "Parsing " << arg << std::endl;
      FILE *file = fopen(arg.c_str(), "r");
      if (!file) {
        logger->error() << "Cannot open file '" << arg << "'";
        return 1;
      }

      vm.setLogger(logger);
      try {
        yyin = file; // Set the input for the lexer
        yyparse();   // Start parsing
        fclose(file); // Close the file
        vm.execute();
        if (vm.isRunning()) {
          logger->warn() << "VM was not halted properly";
        }
        logger->info() << vm.toString();
      } catch (std::runtime_error& error) {
        logger->error() << "VM encounter an exception: " << error.what();
        return 1; 
      }
  }
  return 0;
}
