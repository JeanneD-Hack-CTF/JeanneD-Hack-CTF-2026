#ifndef RESSOURCES__H
#define RESSOURCES__H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>

#include "api.h"
#include "list.h"
#include "raw_ressources.h"

#define MAX_VOLUME (128)

typedef struct Image Image;
#if 0
typedef struct Audio Audio;
#endif

// Initialize ressources that have are allowed in the filter (RC_TYPE_IMG,
// RC_TYPE_AUDIO, RC_TYPE_ALL)
API int ressources_init(int filter);
API void ressources_deinit(void);
#ifdef DEBUG
LinkedList *get_ressources(void);
#endif  // !DEBUG

#if 0
#API Audio *get_audio(const char *name);
#API int play_audio(Audio *audio, int repeat);
#API int set_audio_volume(int level);
#API int stop_audio(void);
#endif

API Image *get_image(const char *name);
API char *get_nth_line(Image *img, int n);
API int get_line_nb(Image *img);
API int get_line_length(Image *img);

#ifdef __cplusplus
}
#endif

#endif
