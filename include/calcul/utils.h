#ifndef CALCUL_UTILS_H
#define CALCUL_UTILS_H

/** Set of utilities to make calcul less messy to implement */

#define USE_ARENA
#define USE_DARRAY
#define USE_STRING
#include <htils.h>

#include <SDL3/SDL.h>

//
//
//

#include <calcul/alias.h>
#include <calcul/calcul_init.h>
#include <calcul/renderer.h>

typedef clay_dimensions_t (*text_measure_function_t)(
    clay_string_slice_t, clay_text_element_config_t *, void *);

typedef void (*error_handler_function_t)(clay_error_data_t);

/**
 * @brief Creates a SDL3 window and renderer.
 *
 * @details Handles errors internally instead of an ugly if block.
 *
 * @param title The title of the window
 * @param width The width of the window
 * @param height The height of the window
 * @param flags The window flags
 * @param window The created window
 * @param renderer The created renderer
 */
void calcul_window_create(string *title, i32 width, i32 height, i32 flags,
                          sdl3_window_t **window, sdl3_renderer_t **renderer);

/**
 * @brief Adds a font to the dynamic array of fonts.
 *
 * @details Uses the SDL3_TTF font engine to add a font to the dynamic array of
 * fonts.
 *
 * @param arena The arena
 * @param fonts_darray The dynamic array of fonts
 * @param path The path to the font
 * @param font_size The font size
 *
 * @return void, will return early if no fonts dynamic array is initialized, and
 * if the font failed to load.
 */
void calcul_add_font(arena_t *arena, sdl3_ttf_font_t **fonts_darray,
                     string *path, i32 font_size);

/**
 * @brief Initializes the clay renderer for calcul.
 *
 * @details Uses the SDL3 renderer to initialize the clay renderer for calcul
 * aswell as allocates an arena that's used by Clay, sets the measure text
 * function, and sets the error handler function.
 *
 * @param arena The arena
 * @param state The app state
 * @param text_measure_function The text measure function
 * @param text_measure_user_data The text measure user data
 * @param error_handler_function The error handler function
 */
void calcul_initialize(arena_t *arena, app_state_t *state,
                       text_measure_function_t text_measure_function,
                       void *text_measure_user_data,
                       error_handler_function_t error_handler_function);

#endif // !CALCUL_UTILS_H
