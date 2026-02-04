from pathlib import Path 
from argparse import ArgumentParser 
from textwrap import dedent
from hashlib import sha256
from subprocess import run

def xor_with_key(input_buffer: bytes, key: bytes) -> bytes:
    key_length = len(key)
    output_buffer = bytearray(len(input_buffer))
    # Pre-calculate the key indices to avoid repeated modulo operations
    key_indices = [key[i % key_length] for i in range(len(input_buffer))]

    for i in range(len(input_buffer)):
        output_buffer[i] = input_buffer[i] ^ key_indices[i]

    return output_buffer

def xxd_i(file: Path, out: object) -> None:
    """Write a xxd -i like output of the given file to out"""
    name = file.name.replace(".", "_")
    # Read the entire file content
    with open(str(file), 'rb') as fp:
        data = fp.read()

    # Add null byte if there are none
    if data[-1] != 0x00:
        data += b'\x00'

    data = xor_with_key(data, file.name.encode()) 
    hex_array = "".join(map(lambda e: hex(e) + ",", data)) 

    # Print the output in the format of xxd -i
    out.write('unsigned char {}[] = {{\n'.format(name))
    out.write('    {}'.format(hex_array))
    out.write('\n};\n')
    out.write('const size_t {}_len = {};\n'.format(name, len(data)))

    return file.name

def gen_ressources(directory: Path, outdir: Path) -> None:
    images = directory / "images"
    #musics = directory / "musics"
    if not images.exists() or not images.is_dir(): # or not musics.exists() or not musics.is_dir():
        print("Error: directory does not contains valid images/musics directories")
        exit(1)

    raw_ressources_c = outdir / "raw_ressources.c"
    raw_ressources_h = outdir / "raw_ressources.h"

    # Compute hash for cache
    hash = sha256()
    for file in images.iterdir():
        # Read the entire file content
        with open(str(file), 'rb') as fp:
            data = fp.read()
            hash.update(data)

    # for file in musics.iterdir():
    #     # Read the entire file content
    #     with open(str(file), 'rb') as fp:
    #         data = fp.read()
    #         hash.update(data)

    # First read files and check for hash
    cache_file = outdir / ".hash"
    # Cache exists but files where deleted
    if cache_file.exists() and (not raw_ressources_c.exists() or not raw_ressources_h.exists()):
        cache_file.unlink()

    # Cache exists & files also exists
    elif cache_file.exists():
        with open(cache_file, "r") as fp:
            prev = fp.read().strip()
            if prev == hash.hexdigest():
                print("[+] Ressources already generated")
                return

    with open(cache_file, "w") as fp:
        fp.write(hash.hexdigest())

    ressources = set()
    with open(raw_ressources_c, "w") as fp:
        fp.write('#include "raw_ressources.h"\n')
        # Write all the ressources contained in the given directory
        for file in images.iterdir():
            ressources.add((xxd_i(file, fp), 1))

        # for file in musics.iterdir():
        #     ressources.add((xxd_i(file, fp), 2))

        # Generate the ressources table 
        fp.write("RawRessource raw_ressources[] = {\n")
        for name, kind in ressources:
            var = name.replace(".", "_")
            fp.write('    {{ "{}", {}, {}_len, {} }},\n'.format(name, kind, var, var))
        fp.write("\n};")

    with open(raw_ressources_h, "w") as fp:
        fp.write(dedent(
        """
          #ifndef RAW_RESSOURCES__H 
          #define RAW_RESSOURCES__H 

          #include <stddef.h>

          #define RC_NAME_LEN     (64)
          #define RC_TYPE_IMG      (1)
          #define RC_TYPE_AUDIO    (2)
          #define RC_TYPE_ALL     (RC_TYPE_IMG | RC_TYPE_AUDIO)

          // Define a struct to raw ressource 
          typedef struct {{
              const char name[RC_NAME_LEN];     // String (character array)
              const int type;                   // Type of the ressource
              const size_t size;                // Size of the ressource
              unsigned char *raw;               // Pointer to any type
          }} RawRessource;

          extern RawRessource raw_ressources[{}]; 

          #endif
        """.format(len(ressources))
      )) 

def compile_ressources(directory: Path, outdir: Path) -> None:
    raw_ressources_c = outdir / "raw_ressources.c"
    raw_ressources_o = outdir / "raw_ressources.o"

    # Compute hash for cache
    hash = sha256()
    # Read the entire file content
    with open(str(raw_ressources_c), 'rb') as fp:
        data = fp.read()
        hash.update(data)

    # First read files and check for hash
    cache_file = outdir / ".raw_hash"
    # Cache exists but files where deleted
    if cache_file.exists() and (not raw_ressources_c.exists() or not raw_ressources_o.exists()):
        cache_file.unlink()

    # Cache exists & files also exists
    elif cache_file.exists():
        with open(cache_file, "r") as fp:
            prev = fp.read().strip()
            if prev == hash.hexdigest():
                print("[+] Ressources already compiled")
                return 

    with open(cache_file, "w") as fp:
        fp.write(hash.hexdigest())

    # Compile the C program using gcc
    try:
        result = run(['gcc', str(raw_ressources_c), '-c'], check=True, text=True, capture_output=True)
        print("[+] Compilation successful!")
    except subprocess.CalledProcessError as e:
        print("[!] Compilation failed!")
        print("[!] Error message:", e.stderr)
        
def main():
    current = Path(__file__).parent
    parser = ArgumentParser(description="Generate ressources for the game")
    parser.add_argument("ressources", type=str, help="Directory containing the ressources")
    parser.add_argument("-o", "--outputdir", type=str, default=str(current), help="Ouput directory to put the generated file")

    args = parser.parse_args()
    
    directory = Path(args.ressources)
    if not directory.exists() or not directory.is_dir():
        print("Error: directory '{}' is invalid".format(directory))
        exit(1)

    outdir = Path(args.outputdir)
    if not outdir.exists() or not outdir.is_dir():
        print("Error: outdir '{}' is invalid".format(outdir))
        exit(1)

    gen_ressources(directory, outdir)
    compile_ressources(directory, outdir)

if __name__ == '__main__':
    main()
