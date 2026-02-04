#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to split a string into lines
char** split_string_into_lines(const char* str, size_t* line_count) {
  if (str == NULL) {
    *line_count = 0;
    return NULL;
  }

  // Count the number of lines
  int count = 0;
  const char* temp = str;
  while (*temp) {
    if (*temp == '\n') {
      count++;
    }
    temp++;
  }
  // Add one for the last line if it doesn't end with a newline
  if (*(temp - 1) != '\n') {
    count++;
  }

  // Return if no line were detected
  if (count == 0) {
    *line_count = 0;
    return NULL;
  }

  // Allocate memory for the array of strings
  char** lines = malloc(count * sizeof(char*));
  if (lines == NULL) {
    *line_count = 0;
    return NULL;  // Memory allocation failed
  }

  // Split the string into lines
  int line_index = 0;
  const char* start = str;
  const char* end = str;

  while (*end) {
    if (*end == '\n') {
      // Allocate memory for the line and copy it
      size_t length = end - start;
      lines[line_index] = (char*)malloc((length + 1) * sizeof(char));
      if (lines[line_index] == NULL) {
        // Free previously allocated memory in case of failure
        for (int i = 0; i < line_index; i++) {
          free(lines[i]);
        }
        free(lines);
        *line_count = 0;
        return NULL;  // Memory allocation failed
      }
      strncpy(lines[line_index], start, length);
      lines[line_index][length] = '\0';  // Null-terminate the string
      line_index++;
      start = end + 1;  // Move to the start of the next line
    }
    end++;
  }

  // Handle the last line if it doesn't end with a newline
  if (start < end) {
    size_t length = end - start;
    lines[line_index] = malloc((length + 1) * sizeof(char));
    if (lines[line_index] == NULL) {
      // Free previously allocated memory in case of failure
      for (int i = 0; i < line_index; i++) {
        free(lines[i]);
      }
      free(lines);
      *line_count = 0;
      return NULL;  // Memory allocation failed
    }
    strncpy(lines[line_index], start, length);
    lines[line_index][length] = '\0';  // Null-terminate the string
    line_index++;
  }

  *line_count = line_index;  // Set the number of lines
  return lines;              // Return the array of lines
}

int count_newlines(const char* str) {
  int count = 0;         // Initialize a counter for newlines
  while (*str) {         // Loop until the end of the string
    if (*str == '\n') {  // Check if the current character is a newline
      count++;           // Increment the counter
    }
    str++;  // Move to the next character
  }
  return count;  // Return the total count of newlines
}

void hexdump(FILE* stream, const unsigned char* buffer, size_t size) {
  for (size_t i = 0; i < size; i += 16) {
    // Print the offset
    fprintf(stream, "%04zx  ", i);

    // Print the hex values
    for (size_t j = 0; j < 16; j++) {
      if (i + j < size) {
        fprintf(stream, "%02x ", buffer[i + j]);
      } else {
        fprintf(stream, "   ");  // Print spaces for padding
      }
    }

    // Print the ASCII representation
    fprintf(stream, " |");
    for (size_t j = 0; j < 16; j++) {
      if (i + j < size) {
        unsigned char c = buffer[i + j];
        if (c >= 32 && c <= 126) {  // Printable ASCII range
          fprintf(stream, "%c", c);
        } else {
          fprintf(stream, ".");  // Non-printable characters
        }
      }
    }
    fprintf(stream, "|\n");
  }
}
