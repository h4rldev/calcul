#include <htils/darray.h>
#define USE_ARENA
#define USE_DARRAY
#define USE_STRING
#include <htils.h>

#include <calcul/alias.h>
#include <calcul/calcul_init.h>
#include <calcul/utils.h>

void calcul_window_create(string *title, i32 width, i32 height, i32 flags,
                          sdl3_window_t **window, sdl3_renderer_t **renderer) {
  if (!sdl3_create_window_and_renderer(string_to_cstr(title), width, height,
                                       flags, window, renderer)) {
    sdl3_log_error(SDL_LOG_CATEGORY_ERROR,
                   "Failed to create window and renderer: %s\n",
                   sdl3_get_error());
    exit(1);
  }
}

void calcul_add_font(arena_t *arena, sdl3_ttf_font_t **fonts_darray,
                     string *path, i32 font_size) {
  if (!fonts_darray) {
    sdl3_log_error(SDL_LOG_CATEGORY_ERROR,
                   "No fonts dynamic array initialized");
    return;
  }

  sdl3_ttf_font_t *font = sdl3_ttf_open_font(string_to_cstr(path), font_size);
  if (!font) {
    sdl3_log_error(SDL_LOG_CATEGORY_ERROR, "Failed to open font: %s\n",
                   sdl3_get_error());
    return;
  }

  da_append(arena, fonts_darray, font);
}
void calcul_initialize(arena_t *arena, app_state_t *state,
                       text_measure_function_t text_measure_function,
                       void *text_measure_user_data,
                       error_handler_function_t error_handler_function) {
  u64 total_mem_size = clay_min_memory_size();
  clay_arena_t clay_mem;
  clay_mem.memory = arena_alloc(arena, u8, total_mem_size);
  clay_mem.capacity = total_mem_size;

  i32 width, height;
  sdl3_get_window_size(state->window, &width, &height);

  clay_dimensions_t dimensions =
      (clay_dimensions_t){.width = (f32)width, .height = (f32)height};
  clay_error_handler_t error_handler;
  error_handler.errorHandlerFunction = error_handler_function;

  clay_initialize(clay_mem, dimensions, error_handler);
  clay_set_measure_text_function(text_measure_function, text_measure_user_data);

  state->arena = arena;
}
