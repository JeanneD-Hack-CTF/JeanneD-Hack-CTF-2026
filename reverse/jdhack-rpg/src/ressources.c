#include "ressources.h"

#include <stdlib.h>
#include <string.h>
#if 0
#include "miniaudio.c"  // Recommanded way of using miniaudio
#endif

#include "debug.h"
#include "utils.h"

// Convenient type for casting
typedef struct Ressource {
  RawRessource *res;  // Raw ressource
} Ressource;

// Define a struct to represent images
struct Image {
  RawRessource *res;   // Raw ressource
  char **lines;        // Lines of the ressource
  size_t line_nb;      // The number of line of this ressource
  size_t line_length;  // Length a line of the ressource
};

#if 0
// Define a struct to represent audio
struct Audio {
  RawRessource *res;  // Raw ressource
  ma_audio_buffer_config config; // Configuration of the buffer 
  ma_audio_buffer buffer; // Buffer holding the song 
  ma_sound sound; // Song handle
};

// Global miniaudio engine 
static ma_engine sound_engine; 

// Current playing sound
static Audio *current_song = NULL;

// Global flag to enable sound or not
static int enable_sound = -1;
#endif

// Global handle to the list of ressources
static LinkedList *ressources_list = NULL;

// --- Ressource Backend API ---------------------------------------------------

static Image *create_image(RawRessource *r) {
  Image *img = malloc(sizeof(*img));
  if (img == NULL) {
    return NULL;
  }
  img->res = r;
  // Parse lines
  img->lines = split_string_into_lines((const char *)r->raw, &(img->line_nb));
  if (img->lines == NULL) {
    free(img);
    return NULL;
  }
  // All line are assumed to be of the same size
  img->line_length = strlen(img->lines[0]);
  return img;
}

static void free_image(Image *img) {
  if (img != NULL) {
    for (int i = 0; i < img->line_nb; i++) {
      free(img->lines[i]);
    }
    free(img->lines);
    free(img);
  }
}

#if 0
static Audio *create_audio(RawRessource *r) {
  Audio *audio = malloc(sizeof(*audio));
  if (audio == NULL) {
    return NULL;
  }
  audio->res = r;

  audio->config = ma_audio_buffer_config_init(ma_format_s16, 2, r->size, r->raw, NULL);
  ma_result result = ma_audio_buffer_init(&(audio->config), &(audio->buffer));
  if (result != MA_SUCCESS) {
    free(audio);
    return NULL;
  }

  result = ma_sound_init_from_data_source(&sound_engine, &(audio->buffer), 0, NULL, &(audio->sound));
  if (result != MA_SUCCESS) {
    ma_audio_buffer_uninit(&(audio->buffer));
    free(audio);
    return NULL;
  }
  return audio;
}

static void free_audio(Audio *audio) {
  if (audio != NULL) {
    // Config does not need to be uninit I guess 
    ma_sound_uninit(&(audio->sound));
    ma_audio_buffer_uninit(&(audio->buffer));
    free(audio);
  }
}
#endif

// --- Ressource API -----------------------------------------------------------

static void crypt_ressource(unsigned char *buffer, size_t size,
                            const char *key) {
  size_t key_length = strlen(key);
  for (size_t i = 0; i < size; i++) {
    buffer[i] ^= key[i % key_length];
  }
}

static Ressource *create_ressource(RawRessource *r) {
  Ressource *res = NULL;
  // Decrypt ressource using it's name
  crypt_ressource(r->raw, r->size, r->name);
  if (r->type == RC_TYPE_IMG) {
    res = (Ressource *)create_image(r);
  } else if (r->type == RC_TYPE_AUDIO) {
#if 0
    res = (Ressource *)create_audio(r);
#else
    res = NULL;
#endif
  } else {
    LOG_ERROR("Attemping to create unknown type: %d", r->type);
  }
  return res;
}

static int ressource_compare(void *r1, void *r2) {
  // Compare ressource based on their name
  return strncmp(((Ressource *)r1)->res->name, (char *)r2, RC_NAME_LEN);
}

static Ressource *get_ressource(const char *rcname) {
  if (ressources_list == NULL) {
    LOG_WARNING("Ressource are not initialized, fail");
    return NULL;
  }

  Ressource *ressource =
      list_search(ressources_list, (void *)rcname, ressource_compare);
  if (ressource == NULL) {
    LOG_WARNING("Ressource '%s' not found", rcname);
    return NULL;
  }
  return ressource;
}

static void *free_ressource(Ressource *res) {
  // Free the ressource
  if (res != NULL) {
    if (res->res->type == RC_TYPE_IMG) {
      free_image((Image *)res);
    } else if (res->res->type == RC_TYPE_AUDIO) {
#if 0
      free_audio((Audio *)res);
#else
      return NULL;
#endif
    } else {
      LOG_ERROR("Attemping to free unknown type: %d", res->res->type);
      return NULL;
    }
  }
  return NULL;
}

int ressources_init(int filter) {
  LOG_INFO("Initializing ressources");
  if (ressources_list != NULL) {
    LOG_INFO("Ressources already initialized");
    return -1;
  }

#if 0
  // If the filter does not load sound, disable audio API
  if (!(filter & RC_TYPE_AUDIO)) {
    LOG_DEBUG("Disabling audio due to filter");
    enable_sound = 0;
  } else {
    // Initialize engine 
    ma_result result = ma_engine_init(NULL, &sound_engine);
    if (result != MA_SUCCESS) {
      LOG_ERROR("Failed to initialize audio engine.");
      return -1;
    }
  }
#endif

  ressources_list = create_list();
  if (ressources_list == NULL) {
    LOG_ERROR("Fail to allocate ressource list");
    return -1;
  }

  // Parse ressource list
  for (size_t i = 0; i < sizeof(raw_ressources) / sizeof(raw_ressources[0]);
       ++i) {
    LOG_DEBUG("Parsing ressource %ld: %s", i, raw_ressources[i].name);
    if (raw_ressources[i].type & filter) {
      Ressource *ressource = create_ressource(&raw_ressources[i]);
      if (ressource == NULL) {
        LOG_ERROR("Failed to allocate ressource");
        list_map(ressources_list, (void *(*)(void *))free_ressource);
        list_dispose(ressources_list);
        ressources_list = NULL;
        return -1;
      }
      list_add(ressources_list, ressource);
      LOG_DEBUG("Ressource %ld: %s created", i, raw_ressources[i].name);
    } else {
      LOG_DEBUG("Skiping ressource %ld: %s", i, raw_ressources[i].name);
    }
  }
  LOG_INFO("Ressources initialized");
  return 0;
}

void ressources_deinit(void) {
  LOG_INFO("Deinitializing ressources");
  if (ressources_list != NULL) {
    // Cleanup ressources
    list_map(ressources_list, (void *(*)(void *))free_ressource);
    list_dispose(ressources_list);
    ressources_list = NULL;
#if 0
    current_song = NULL;
    // Free engine if enable
    if (enable_sound) {
      ma_engine_uninit(&sound_engine);
    }
#endif
  }
}

#ifdef DEBUG
LinkedList *get_ressources(void) { return ressources_list; }
#endif  // !DEBUG

// --- Audio API ---------------------------------------------------------------

#if 0
static int is_sound_enabled() {
  if (enable_sound == -1) {
    // Get the environment variable
    const char *sound_str = getenv("SOUND");
    // Check if the environment variable is set
    if (sound_str == NULL) {
      enable_sound = 1;
      LOG_DEBUG("SOUND is not set. Using default value of %d", enable_sound);
      return enable_sound;
    }
    // Convert the string to an integer
    int enable = 0;
    if ((sscanf(sound_str, "%d", &enable) == 1) &&
        (enable == 0 || enable == 1)) {
      enable_sound = enable;
      LOG_DEBUG("SOUND is set: %d (%s)", enable_sound, sound_str);
    } else {
      enable_sound = 1;
      LOG_ERROR("Invalid SOUND value: %s", sound_str);
    }
  }
  return enable_sound;
}

Audio *get_audio(const char *name) {
  Ressource *res = get_ressource(name);
  if (res == NULL || res->res->type != RC_TYPE_AUDIO) {
    return NULL;
  }
  return (Audio *)res;
}

int play_audio(Audio *audio, int repeat) {
  if (!is_sound_enabled()) {
    // Return success if sound is not enable
    return 0;
  }
  if (audio == NULL) {
    return -1;
  }
  // Update global pointer
  current_song = audio;
  ma_sound_set_looping(&(current_song->sound), repeat < 0 ? MA_TRUE : MA_FALSE);
  if (ma_sound_seek_to_pcm_frame(&(current_song->sound), 0) != MA_SUCCESS) {
    current_song = NULL;
    return -1;
  }
  if (ma_sound_start(&(current_song->sound)) != MA_SUCCESS) {
    current_song = NULL;
    return -1;
  }
  return 0;
}

int set_audio_volume(int level) { 
  if (!is_sound_enabled()) {
    // Return success if sound is not enable
    return 0;
  }
  // return Mix_VolumeMusic(level); 
  // @TODO: change me
  return 0;
}

int stop_audio(void) {
  if (!is_sound_enabled() || current_song == NULL) {
    // Return success if sound is not enable
    return 0;
  }
  ma_sound_stop(&(current_song->sound));
  return 0;
}
#endif

// --- Image API ---------------------------------------------------------------

Image *get_image(const char *name) {
  Ressource *res = get_ressource(name);
  if (res == NULL || res->res->type != RC_TYPE_IMG) {
    return NULL;
  }
  return (Image *)res;
}

char *get_nth_line(Image *img, int n) {
  if (img == NULL || n > img->line_nb) {
    return NULL;
  }
  return img->lines[n];
}

int get_line_nb(Image *img) { return img == NULL ? 0 : img->line_nb; }

int get_line_length(Image *img) { return img == NULL ? 0 : img->line_length; }
