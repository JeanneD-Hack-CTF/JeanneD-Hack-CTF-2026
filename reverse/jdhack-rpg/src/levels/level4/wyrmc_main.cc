#include <iostream>
#include <fstream>

#include "wyrm.tab.h"
#include "wyrm_bytecode.hh"
#include "argparse.hh"
#include "logging.hh"

extern int yyparse(void);
extern FILE *yyin;
extern WyrmBytecode bytecode;

Logger *logger = nullptr;

int main(int argc, char *argv[]) {
  ArgumentParser parser("wyrmc");

  // Define options
  parser.addOption("h", "help", "Display this help message");
  parser.addOption("v", "version", "Display the version information", true);
  parser.addOption("d", "debug", "Enable compiler debugging", true);
  parser.addOption("o", "output", "Specify the output file");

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
  // Retrieve the output file 
  std::string outputFile = parser.getOptionValue("o");
  for (const auto& arg : positionalArgs) {
      // std::cout << "Parsing " << arg << std::endl;
      FILE *file = fopen(arg.c_str(), "r");
      if (!file) {
        logger->error() << "Cannot open file '" << arg << "'";
        return 1;
      }
      
      std::string assembled;
      try {
        yyin = file; // Set the input for the lexer
        yyparse();   // Start parsing
        fclose(file); // Close the file
        assembled = bytecode.assemble();
      } catch (std::logic_error &error) {
        logger->error() << "compilation failed: " << error.what();
        return 1;
      } catch (std::runtime_error &error) {
        logger->error() << "compilation failed: " << error.what();
        return 1;
      }
      if (outputFile.empty()) {
        // Use stdin 
        std::cout << assembled << std::endl;
      } else {
        // Write the assembled bytecode to a file
        std::ofstream outFile(outputFile);
        if (outFile.is_open()) {
            outFile << assembled; 
            outFile.close();
        } else {
            logger->error() << "error: opening file '" << outputFile << "' for writing";
            return 1;
        }
      }

  }
  return 0;
}
