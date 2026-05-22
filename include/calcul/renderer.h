#ifndef CALCUL_RENDERER_H
#define CALCUL_RENDERER_H

#include <SDL3/SDL_main.h>
#include <htils/basictypes.h>

//
//
//

#include <calcul/alias.h>
#include <calcul/clay_wrapper.h>

/**
 * @brief SDL3 Renderer Data
 *
 * @param renderer The SDL3 renderer
 * @param text_engine The SDL3_TTF text engine
 * @param fonts The fonts to use (a dynamic array)
 */
typedef struct sdl3_renderer_data {
  sdl3_renderer_t *renderer;
  sdl3_ttf_text_engine_t *text_engine;
  sdl3_ttf_font_t **fonts;
} sdl3_renderer_data_t;

/**
 * @brief Renders each of Clay's render commands provided.
 *
 * @details Uses the SDL3 renderer to render each of Clay's render commands
 * depending on type of render_command.
 *
 * @param renderer_data The renderer data
 * @param rcommands The render commands to render
 *
 * @pre @c renderer_data and @c rcommands must be valid.
 */
void sdl3_render__render_clay_commands(sdl3_renderer_data_t *renderer_data,
                                       clay_render_command_array_t *rcommands);

#endif // !CALCUL_RENDERER_H
