#define _GNU_SOURCE
#include "level_loader.h"

#include <dirent.h>
#include <dlfcn.h>
#include <elf.h>
#include <errno.h>
#include <fcntl.h>
#include <link.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "API_export.h"
#include "debug.h"
#include "ressources.h"

typedef struct Reloc {
  char *symbol;      // Symbol name
  uint64_t section;  // Index of the ELF section
  uint64_t offset;   // Offset from the loaded section
  uint64_t info;     // mirror of Elf64_Rela.r_info
} Reloc;

static Reloc *create_reloc(char *symbol, uint64_t section, uint64_t offset,
                           uint64_t info) {
  Reloc *r = malloc(sizeof(*r));
  if (r != NULL) {
    r->symbol = strdup(symbol);
    if (r->symbol == NULL) {
      free(r);
      r = NULL;
    } else {
      r->section = section;
      r->offset = offset;
      r->info = info;
    }
  }
  return r;
}

// static void *display_reloc(Reloc *r) {
//   if (r != NULL) {
//     fprintf(stderr, "Reloc(symbol=\"%s\", offset=%ld)\n", r->symbol,
//     r->offset);
//   }
//   // Return the object as is to be able to pass display_reloc to list_map
//   return r;
// }

static int compare_reloc(Reloc *r, char *name) {
  return strcmp(r->symbol, name);
}

static void *dispose_reloc(Reloc *r) {
  if (r != NULL) {
    if (r->symbol != NULL) {
      free(r->symbol);
    }
    free(r);
  }
  return NULL;
}

static Elf64_Ehdr *read_elf_header(int fd) {
  static const char elf_magic[] = {0x7f, 'E', 'L', 'F', '\0'};
  // Return the header of the ELF file
  Elf64_Ehdr *hdr = malloc(sizeof(Elf64_Ehdr));
  if (hdr == NULL) {
    return NULL;
  }

  // Rewind to the start of the file
  if (lseek(fd, 0, SEEK_SET) != 0) {
    free(hdr);
    return NULL;
  }

  // Read the ELF header
  if (read(fd, hdr, sizeof(Elf64_Ehdr)) != sizeof(Elf64_Ehdr)) {
    free(hdr);
    return NULL;
  }

  // Unsure that the magic of the header is correct
  if (memcmp(hdr->e_ident, elf_magic, strlen(elf_magic)) != 0) {
    LOG_ERROR("Invalid magic for ELF file");
    free(hdr);
    return NULL;
  }

  // Unsure that the file is 64bit
  if (hdr->e_ident[4] != ELFCLASS64) {
    LOG_ERROR("Wrong class for ELF file");
    free(hdr);
    return NULL;
  }

  return hdr;
}

static Elf64_Shdr *read_section_table(int fd, Elf64_Ehdr *hdr) {
  // Return the section table of the ELF file

  // Allocate for section header table
  Elf64_Shdr *sh_tbl = malloc(hdr->e_shentsize * hdr->e_shnum);
  if (sh_tbl == NULL) {
    return NULL;
  }

  // Read section header table
  if (lseek(fd, hdr->e_shoff, SEEK_SET) != hdr->e_shoff) {
    free(sh_tbl);
    return NULL;
  }

  for (uint16_t i = 0; i < hdr->e_shnum; i++) {
    if (read(fd, &sh_tbl[i], hdr->e_shentsize) != hdr->e_shentsize) {
      free(sh_tbl);
      return NULL;
    }
  }
  return sh_tbl;
}

static char *read_section(int32_t fd, Elf64_Shdr *sh) {
  // Return the content of the given section
  char *buff = malloc(sh->sh_size);
  if (buff == NULL) {
    return NULL;
  }

  if (lseek(fd, sh->sh_offset, SEEK_SET) != sh->sh_offset) {
    free(buff);
    return NULL;
  }

  if (read(fd, buff, sh->sh_size) != sh->sh_size) {
    free(buff);
    return NULL;
  }

  return buff;
}

// void print_section_headers64(int fd, Elf64_Ehdr *eh, Elf64_Shdr *sh_table) {
//   // Read the string table section
//   char *sh_str = read_section(fd, &sh_table[eh->e_shstrndx]);
//   if (sh_str != NULL) {
//     printf("========================================");
//     printf("========================================\n");
//     printf(" idx offset     load-addr  size       algn"
//         " flags      type       section\n");
//     printf("========================================");
//     printf("========================================\n");
//
//     for (uint32_t i = 0; i< eh->e_shnum; i++) {
//       printf(" %03d ", i);
//       printf("0x%08lx ", sh_table[i].sh_offset);
//       printf("0x%08lx ", sh_table[i].sh_addr);
//       printf("0x%08lx ", sh_table[i].sh_size);
//       printf("%4ld ", sh_table[i].sh_addralign);
//       printf("0x%08lx ", sh_table[i].sh_flags);
//       printf("0x%08x ", sh_table[i].sh_type);
//       printf("%s\t", (sh_str + sh_table[i].sh_name));
//       printf("\n");
//     }
//     printf("========================================");
//     printf("========================================\n");
//     printf("\n");	/* end of section header table */
//     free(sh_str);
//   }
// }

static uint64_t get_got_plt_loadaddr(int fd, Elf64_Ehdr *eh,
                                     Elf64_Shdr *sh_table) {
  uint64_t addr = 0;
  // Read the string table section
  char *sh_str = read_section(fd, &sh_table[eh->e_shstrndx]);
  if (sh_str != NULL) {
    for (uint32_t i = 0; i < eh->e_shnum; i++) {
      if (!strcmp(".got.plt", sh_str + sh_table[i].sh_name)) {
        addr = sh_table[i].sh_addr;
        break;
      }
    }
    free(sh_str);
  }
  return addr;
}

static LinkedList *get_dyn_relocations(int fd, Elf64_Ehdr *eh,
                                       Elf64_Shdr *sh_table) {
  // Get the address of the .got.plt section
  uint64_t addr = get_got_plt_loadaddr(fd, eh, sh_table);
  LOG_DEBUG("Parsing dynamic relocations, Section .got.plt at @0x%p",
            (void *)addr);
  LinkedList *relocs = create_list();
  if (relocs == NULL) {
    return NULL;
  }

  // Read the string table section
  char *sh_str = read_section(fd, &sh_table[eh->e_shstrndx]);
  if (sh_str == NULL) {
    list_dispose(relocs);
    return NULL;
  }

  // Find .dynsym section and related string table
  Elf64_Sym *sym_tbl = NULL;
  char *str_tbl = NULL;
  for (uint32_t i = 0; i < eh->e_shnum; i++) {
    if ((sh_table[i].sh_type == SHT_DYNSYM)) {
      sym_tbl = (Elf64_Sym *)read_section(fd, &sh_table[i]);
      if (sym_tbl) {
        // Read linked string-table containing the string table having names
        // of symbols of this section
        uint32_t str_tbl_ndx = sh_table[i].sh_link;
        str_tbl = read_section(fd, &sh_table[str_tbl_ndx]);
        if (str_tbl == NULL) {
          free(sym_tbl);
          sym_tbl = NULL;
        }
      }
      break;
    }
  }

  // Fail to find section (or allocations failed)
  if (sym_tbl == NULL) {
    LOG_ERROR("Fail to find/allocate symbol table");
    list_dispose(relocs);
    free(sh_str);
    return NULL;
  }

  // Loop over all the sections, trying to find the .rela.plt section
  Elf64_Rela *rela = NULL;
  Elf64_Shdr *relaplt = NULL;
  for (uint32_t i = 0; i < eh->e_shnum; i++) {
    if (!strcmp(".rela.plt", sh_str + sh_table[i].sh_name)) {
      rela = (Elf64_Rela *)read_section(fd, &sh_table[i]);
      relaplt = &sh_table[i];
      break;
    }
  }

  // Check if we failed to find the section (or read it)
  if (rela == NULL) {
    LOG_ERROR("Fail to find/allocate dynamic relocation table");
    free(sym_tbl);
    free(str_tbl);
    list_dispose(relocs);
    free(sh_str);
    return NULL;
  }

  // Process each relocation entry
  int failed = 0;
  for (size_t j = 0; j < relaplt->sh_size / sizeof(Elf64_Rela); j++) {
    // Create a relocation with the symbol name and compute the distance between
    // the start of the .got.plt section and the sumbol entry in this section
    Reloc *r =
        create_reloc(str_tbl + sym_tbl[ELF64_R_SYM(rela[j].r_info)].st_name, j,
                     rela[j].r_offset - addr, rela[j].r_info);
    if (r == NULL) {
      failed = 1;
      break;
    } else {
      list_add(relocs, r);
    }

    // // Extract r_offset, r_info, and r_addend
    // uint64_t r_offset = entry.r_offset;
    // uint64_t r_info = entry.r_info;
    // uint32_t r_addend = entry.r_addend;

    // // Decode r_info to get symbol index and relocation type
    // unsigned int symbol_index = ELF64_R_SYM(r_info);
    // unsigned int relocation_type = ELF64_R_TYPE(r_info);

    // // Here we are only interested in R_X86_64_JUMP_SLOT
    // printf("Relocation Entry %zu:\n", j);
    // printf("  r_offset: 0x%lx\n", r_offset);
    // printf("  r_info: 0x%lx\n", r_info);
    // printf("  Symbol Index: %u\n", symbol_index);
    // printf("  Relocation Type: %u\n", relocation_type);
    // printf("  r_addend: %ld\n", r_addend);
    // printf("  Symbol: %s\n", str_tbl + sym_tbl[symbol_index].st_name);
    // printf("  .got.plt offset: %ld\n", (j * sizeof(uint64_t)));
    // printf("\n");
  }

  if (failed) {
    list_map(relocs, (void *(*)(void *))dispose_reloc);
    list_dispose(relocs);
    relocs = NULL;
  }

  // Clean up
  free(sym_tbl);
  free(str_tbl);
  free(sh_str);
  return relocs;
}

typedef struct dl_iterator_t {
  const char *library;
  uint64_t ptr;
} dl_iterator_t;

static int dl_callback(struct dl_phdr_info *info, size_t size, void *data) {
  int p_type;
  dl_iterator_t *res = (dl_iterator_t *)data;
  LOG_DEBUG("Looking at \"%s\" (%d segments)", info->dlpi_name,
            info->dlpi_phnum);
  if (strcmp(info->dlpi_name, res->library) != 0) {
    // Return 0 will continue the iteration
    return 0;
  }

  for (size_t j = 0; j < info->dlpi_phnum; j++) {
    p_type = info->dlpi_phdr[j].p_type;
    if (p_type == PT_DYNAMIC) {
      ElfW(Dyn) *dyn =
          (ElfW(Dyn) *)(info->dlpi_addr + info->dlpi_phdr[j].p_vaddr);
      while (dyn->d_tag != DT_NULL) {
        if (dyn->d_tag == DT_PLTGOT) {
          LOG_DEBUG("Found '.plt.got' of \"%s\" at %p", info->dlpi_name,
                    (void *)dyn->d_un.d_ptr);
          res->ptr = dyn->d_un.d_ptr;
          // A non zero value stop the iteration
          return 1;
        }
        dyn++;
      }
    }
  }
  return 0;
}

static uint64_t get_got_plt_runtime_addr(const char *libname) {
  dl_iterator_t res;
  res.library = libname;
  res.ptr = 0;
  dl_iterate_phdr(dl_callback, &res);
  return res.ptr;
}

static LinkedList *get_relocations_from_file(const char *filename) {
  // Open the file
  int fd = open(filename, O_RDONLY | O_SYNC);
  if (fd < 0) {
    return NULL;
  }

  // Read the ELF header (for string sections table)
  Elf64_Ehdr *hdr = read_elf_header(fd);
  if (hdr == NULL) {
    close(fd);
    return NULL;
  }

  // Read the string section table
  Elf64_Shdr *sh_table = read_section_table(fd, hdr);
  if (sh_table == NULL) {
    free(hdr);
    close(fd);
    return NULL;
  }

  // print_section_headers64(fd, hdr, sh_table);
  LinkedList *relocs = get_dyn_relocations(fd, hdr, sh_table);
  free(hdr);
  free(sh_table);
  close(fd);
  return relocs;
}

LinkedList *list_levels(const char *directory) {
  LinkedList *levels = create_list();
  if (levels == NULL) {
    return NULL;
  }

  struct dirent *entry;
  DIR *dp = opendir(directory);
  if (dp == NULL) {
    LOG_ERROR("Fail to open directory: %s", strerror(errno));
    levels_dispose(levels);
    return NULL;
  }

  while ((entry = readdir(dp)) != NULL) {
    // Check if the entry is a regular file and ends with .so
    if (entry->d_type == DT_REG) {  // DT_REG indicates a regular file
      if (strstr(entry->d_name, ".so") != NULL) {
        char *path = NULL;
        if (asprintf(&path, "%s/%s", directory, entry->d_name) < 0) {
          levels_dispose(levels);
          return NULL;
        }
        list_add(levels, path);
      }
    }
  }

  closedir(dp);
  // Sort levels alphabetically
  list_sort(levels, (int (*)(void *, void *))strcmp);
  return levels;
}

int run_level(const char *level, Player *player) {
  LOG_INFO("Running level: %s", level);
  LinkedList *relocs = get_relocations_from_file(level);
  if (relocs == NULL) {
    LOG_ERROR("Fail to parse relocations");
    return -1;
  }
  // list_map(relocs, (void*(*)(void *))display_reloc);

  // Load the shared library
  void *handle = dlopen(level, RTLD_LAZY);
  if (!handle) {
    LOG_ERROR("Error when loading: %s\n", dlerror());
    // clean up
    list_map(relocs, (void *(*)(void *))dispose_reloc);
    list_dispose(relocs);
    return -1;
  }

  uint64_t addr = get_got_plt_runtime_addr(level);
  // Fix all the missing relocations for the API functions
  for (int i = 0; i < (sizeof(API_functions) / sizeof(*API_functions)); ++i) {
    Reloc *r = list_search(relocs, (char *)API_functions[i].name,
                           (int (*)(void *, void *))compare_reloc);
    if (r != NULL) {
      LOG_DEBUG("Patching API functions entry for '%s'", API_functions[i].name);
      // Replace address
      uint64_t *gotaddr = (uint64_t *)(addr + r->offset);
      *gotaddr = (uint64_t)API_functions[i].func;
    }
  }

  int result = -1;
  int (*enter_level)(Player *) = dlsym(handle, "enter_level");
  if (enter_level != NULL) {
    result = enter_level(player);
  }
  int (*leave_level)(void) = dlsym(handle, "leave_level");
  if (leave_level != NULL) {
    leave_level();
  }

  // clean up
  list_map(relocs, (void *(*)(void *))dispose_reloc);
  list_dispose(relocs);
  // Close the shared library
  dlclose(handle);
  return result;
}

static void *dispose_level(char *name) {
  free(name);
  return NULL;
}

void levels_dispose(LinkedList *levels) {
  if (levels != NULL) {
    list_map(levels, (void *(*)(void *))dispose_level);
    list_dispose(levels);
  }
}

// int main(int argc, const char *argv[]) {
//   ressources_init();
//   LinkedList *levels = list_levels("./levels");
//   if (levels != NULL) {
//     ListIterator *iter = create_list_iterator(levels);
//     while (iterator_has_next(iter)) {
//       char *value = (char *)iterator_next(iter);
//       LOG_INFO("Found %s level", value);
//       run_level(value, NULL);
//     }
//     iterator_dispose(iter);
//     list_dispose(levels);
//   }
//   ressources_deinit();
//   return EXIT_SUCCESS;
// }
