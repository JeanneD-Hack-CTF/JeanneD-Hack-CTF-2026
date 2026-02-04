#ifndef WINDOW__H
#define WINDOW__H

#ifdef __cplusplus
extern "C" {
#endif

#include "api.h"
#include "choices.h"
#include "player.h"
#include "ressources.h"

#define UI_WIDTH (80)
#define IS_EXIT_KEY(c) (((c) == 27) || ((c) == 113))

// Supported modes
#define FANCY_MODE (1)
#define SIMPLE_MODE (2)

// Initialize window
API int window_init(int mode);
// Clean up window
API void window_deinit();
// Get the screen size
API void window_get_screen_size(int *rowptr, int *colptr);
// Print a string at a specific position
API void window_print(int y, int x, const char *str);
// Get a character input
API int window_getch();
// Clear the screen
API void window_clear();
// Wait in tick speed
API void window_wait(int tick);

API void window_msg(const char *msg);
API char *window_prompt(const char *msg);
API int window_frame(const char *title, Image *img, const char *text,
                     Choices *choices);
API void fadein_image(Image *img);
API void fadeout_image(Image *img);
API void topdown_image(Image *img);

#ifdef __cplusplus
}
#endif

#endif  // !WINDOW__H
