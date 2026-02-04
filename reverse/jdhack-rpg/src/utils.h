#ifndef UTILS__H
#define UTILS__H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdio.h>

#include "api.h"

#define MIN(x, y) ((x) < (y) ? (x) : (y))
#define MAX(x, y) ((x) < (y) ? (y) : (x))

// Count the number of newlines in text
API int count_newlines(const char *str);
// Function to split a string into lines
API char **split_string_into_lines(const char *str, size_t *line_count);
// Print the hexadecimal representation of the buffer into the given stream
API void hexdump(FILE *stream, const unsigned char *buffer, size_t size);

#ifdef __cplusplus
}
#endif

#endif  // !UTILS__H
