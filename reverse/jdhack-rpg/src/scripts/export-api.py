from argparse import ArgumentParser
from textwrap import dedent
from pathlib import Path
import re

def extract_api_function_name(prototype):
    # Regular expression to match the function definition and extract the function name
    pattern = r'^API .* \*?(\w+)\('
    
    match = re.search(pattern, prototype)
    if match:
        return match.group(1)  # Return the function name
    else:
        return None

def main():
    current = Path(__file__).parent
    parser = ArgumentParser(description="Generate API for the game")
    parser.add_argument("sources", type=str, help="Directory containing the sources of the API")
    parser.add_argument("-o", "--outputdir", type=str, default=str(current), help="Ouput directory to put the generated file")

    args = parser.parse_args()

    directory = Path(args.sources)
    if not directory.exists() or not directory.is_dir():
        print("Error: directory '{}' is invalid".format(directory))
        exit(1)

    outdir = Path(args.outputdir)
    if not outdir.exists() or not outdir.is_dir():
        print("Error: outdir '{}' is invalid".format(outdir))
        exit(1)

    functions = set()
    includes = set()
    # Iterate over all the files that are C files or Header files
    for file in directory.rglob("**/*"):
        if file.suffix not in [".c", ".h"]:
            continue 

        with open(file, "r") as fp:
            for line in fp:
                name = extract_api_function_name(line)
                if name:
                    print("Found API function: '{}'".format(name))
                    functions.add('{{ "{}", {} }},'.format(name, name))
                    includes.add('#include "{}{}"'.format(file.stem, file.suffix))

    with open(str(outdir / "API_export.h"), "w") as fp:
        fp.write(dedent(
        """
          #ifndef API_EXPORT__H
          #define API_EXPORT__H

          #include <stddef.h>
        """
        ))
        # Write the list of includes
        fp.write("\n".join(includes))
        fp.write(dedent(
        """

          // Define a structure to hold function pointers and their names
          typedef struct {
              const char *name; // Name of the function
              void *func;       // Pointer to the function
          } API_Function;

          API_Function API_functions[] = {
        """
        ))
        # Write the content of the array
        fp.write("\n".join(functions))
        fp.write(dedent("""
          };
          #endif
        """))

if __name__ == "__main__":
    main()
