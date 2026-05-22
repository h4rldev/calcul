#include "calcul/layout.h"
#define USE_DARRAY
#define USE_ARENA
#define USE_STRING
#include <htils.h>

#include <calcul/calcul_init.h>
#include <calcul/clay_wrapper.h>
#include <calcul/utils.h>

/**
 * @brief Measures the width and height of text.
 *
 * @details Uses the SDL3_TTF text engine to measure the width of a text.
 *
 * @param text The text to measure
 * @param text_config The text element config
 * @param user_data The user data
 *
 * @pre @c text and @c text_config must be valid.
 *
 * @return The width of the text as \ref clay_dimensions_t.
 */
static inline clay_dimensions_t
sdl3_measure_text(clay_string_slice_t text,
                  clay_text_element_config_t *text_config, void *user_data) {
  sdl3_ttf_font_t **fonts = user_data, *font = fonts[text_config->fontId];
  i32 width = 0, height = 0;

  sdl3_ttf_set_font_size(font, text_config->fontSize);
  if (!sdl3_ttf_get_string_size(font, text.chars, text.length, &width,
                                &height)) {
    sdl3_log_error(SDL_LOG_CATEGORY_ERROR, "Failed to measure text: %s",
                   sdl3_get_error());
  }

  return (clay_dimensions_t){.width = (f32)width, .height = (f32)height};
}

static void log_clay_error(clay_error_data_t error_data) {
  sdl3_log_error(SDL_LOG_CATEGORY_ERROR, "Error: %s",
                 error_data.errorText.chars);
}

sdl3_app_result_t calcul_init(void **app_state, int argc, cstr **argv) {
  (void)argc;
  (void)argv;

  arena_t *arena = arena_new(MiB(32), MiB(8));

  if (!sdl3_ttf_init())
    return SDL_APP_FAILURE;

  app_state_t *state = arena_alloc(arena, app_state_t, 1);
  if (!state)
    return SDL_APP_FAILURE;

  *app_state = state;

  calcul_window_create(HTILS_STR("SDL3 Video Demo"), 800, 600,
                       SDL_WINDOW_RESIZABLE, &state->window,
                       &state->renderer_data.renderer);

  if ((state->renderer_data.text_engine = sdl3_ttf_create_renderer_text_engine(
           state->renderer_data.renderer)) == null) {
    sdl3_log_error(SDL_LOG_CATEGORY_ERROR, "Failed to create text engine: %s",
                   sdl3_get_error());
    return SDL_APP_FAILURE;
  }

  da_new(arena, state->renderer_data.fonts, 1);
  calcul_add_font(arena, state->renderer_data.fonts,
                  HTILS_STR("./assets/Roboto-Regular.ttf"), 24);

  calcul_initialize(arena, state, sdl3_measure_text, state->renderer_data.fonts,
                    log_clay_error);

  *app_state = state;
  return SDL_APP_CONTINUE;
}

sdl3_app_result_t calcul_event(void *app_state, sdl3_event_t *event) {
  clay_dimensions_t dimensions;
  clay_vector2_t scroll_delta;

  switch (event->type) {
  case SDL_EVENT_QUIT:
    return SDL_APP_SUCCESS;
  case SDL_EVENT_WINDOW_RESIZED:
    dimensions.height = (f32)event->window.data1;
    dimensions.width = (f32)event->window.data2;
    clay_set_layout_dimensions(dimensions);
    break;
  case SDL_EVENT_MOUSE_WHEEL:
    scroll_delta.x = event->wheel.x;
    scroll_delta.y = event->wheel.y;
    clay_update_scroll_containers(true, scroll_delta, 0.01f);
    break;
  default:
    break;
  }

  return SDL_APP_CONTINUE;
}

sdl3_app_result_t calcul_iterate(void *app_state) {
  app_state_t *state = app_state;
  f32 mouse_x, mouse_y;

  u32 buttons = sdl3_get_mouse_state(&mouse_x, &mouse_y);
  clay_vector2_t mouse_pos = {
      .x = mouse_x,
      .y = mouse_y,
  };
  clay_set_pointer_state(mouse_pos, buttons & SDL_BUTTON_LMASK);

  clay_render_command_array_t render_commands = calcul_create_layout();

  sdl3_set_render_draw_color(state->renderer_data.renderer, 0, 0, 0, 255);
  sdl3_render_clear(state->renderer_data.renderer);

  sdl3_render__render_clay_commands(&state->renderer_data, &render_commands);
  sdl3_render_present(state->renderer_data.renderer);

  return SDL_APP_CONTINUE;
}

void calcul_quit(void *app_state, sdl3_app_result_t result) {
  if (result != SDL_APP_SUCCESS)
    sdl3_log_error(SDL_LOG_CATEGORY_ERROR, "Application failed: %s",
                   sdl3_get_error());

  app_state_t *state = app_state;
  if (state) {
    if (state->renderer_data.renderer)
      sdl3_destroy_renderer(state->renderer_data.renderer);
    if (state->window)
      sdl3_destroy_window(state->window);
    if (state->renderer_data.fonts)
      for (u64 i = 0; i < da_len(state->renderer_data.fonts); i++)
        sdl3_ttf_close_font(state->renderer_data.fonts[i]);
    if (state->renderer_data.text_engine)
      sdl3_ttf_destroy_renderer_text_engine(state->renderer_data.text_engine);
    if (state->arena)
      arena_free(state->arena);
  }

  sdl3_ttf_quit();
}
