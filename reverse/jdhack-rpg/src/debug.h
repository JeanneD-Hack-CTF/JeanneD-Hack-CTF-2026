#ifndef DEBUG__H
#define DEBUG__H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdarg.h>
#include <stdio.h>

#ifdef DEBUG

// Define color codes
#define COLOR_RESET "\033[0m"
#define COLOR_INFO "\033[32m"     // Green
#define COLOR_WARNING "\033[33m"  // Yellow
#define COLOR_ERROR "\033[31m"    // Red

#define LOG_FMT "[%12s:%04d] "
// Log levels
#define LOG_DEBUG(fmt, ...)                                               \
  do {                                                                    \
    fprintf(stderr, LOG_FMT fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__); \
    fflush(stderr);                                                       \
  } while (0)
#define LOG_INFO(fmt, ...)                                             \
  do {                                                                 \
    fprintf(stderr, COLOR_INFO LOG_FMT fmt COLOR_RESET "\n", __FILE__, \
            __LINE__, ##__VA_ARGS__);                                  \
    fflush(stderr);                                                    \
  } while (0)
#define LOG_WARNING(fmt, ...)                                             \
  do {                                                                    \
    fprintf(stderr, COLOR_WARNING LOG_FMT fmt COLOR_RESET "\n", __FILE__, \
            __LINE__, ##__VA_ARGS__);                                     \
    fflush(stderr);                                                       \
  } while (0)
#define LOG_ERROR(fmt, ...)                                             \
  do {                                                                  \
    fprintf(stderr, COLOR_ERROR LOG_FMT fmt COLOR_RESET "\n", __FILE__, \
            __LINE__, ##__VA_ARGS__);                                   \
    fflush(stderr);                                                     \
  } while (0)

#else

// Log levels
#define LOG_DEBUG(fmt, ...)
#define LOG_INFO(fmt, ...)
#define LOG_WARNING(fmt, ...)
#define LOG_ERROR(fmt, ...)

#endif  // DEBUG

#ifdef __cplusplus
}
#endif

#endif  // !DEBUG__H
