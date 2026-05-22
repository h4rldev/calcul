#ifndef CALCUL_ALIAS_H
#define CALCUL_ALIAS_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

//
//
//

#include <calcul/clay_wrapper.h>

//
//
//

/** Type aliases to make naming-schemes a little more sane. */

/** SDL3 specific */
typedef SDL_Renderer sdl3_renderer_t;
typedef SDL_FRect sdl3_frect_t;
typedef SDL_Rect sdl3_rect_t;
typedef SDL_FPoint sdl3_fpoint_t;
typedef SDL_FColor sdl3_fcolor_t;
typedef SDL_Vertex sdl3_vertex_t;
typedef SDL_Texture sdl3_texture_t;
typedef SDL_Window sdl3_window_t;

typedef SDL_AppResult sdl3_app_result_t;
typedef SDL_Event sdl3_event_t;

/** SDL3_TTF specific */
typedef TTF_TextEngine sdl3_ttf_text_engine_t;
typedef TTF_Font sdl3_ttf_font_t;
typedef TTF_Text sdl3_ttf_text_t;

//
//
//

/** Clay specific */
typedef Clay_Color clay_color_t;
typedef Clay_RenderCommandArray clay_render_command_array_t;
typedef Clay_RenderCommand clay_render_command_t;
typedef Clay_BoundingBox clay_bounding_box_t;
typedef Clay_CornerRadius clay_corner_radius_t;
typedef Clay_Dimensions clay_dimensions_t;
typedef Clay_StringSlice clay_string_slice_t;
typedef Clay_ErrorData clay_error_data_t;
typedef Clay_Sizing clay_sizing_t;
typedef Clay_Arena clay_arena_t;
typedef Clay_ErrorHandler clay_error_handler_t;
typedef Clay_String clay_string_t;
typedef Clay_Vector2 clay_vector2_t;
typedef Clay_PointerData clay_pointer_data_t;
typedef Clay_ElementId clay_element_id_t;

typedef Clay_RectangleRenderData clay_rectangle_render_data_t;
typedef Clay_TextRenderData clay_text_render_data_t;
typedef Clay_BorderRenderData clay_border_render_data_t;
typedef Clay_TextElementConfig clay_text_element_config_t;
typedef Clay_LayoutConfig clay_layout_config_t;

//
//
//

/** Function aliases using macros */

/** SDL3 specific */
#define sdl3_min(a, b) SDL_min(a, b)
#define sdl3_max(a, b) SDL_max(a, b)
#define sdl3_roundf(num) SDL_roundf(num)

#define sdl3_pi_f SDL_PI_F

#define sdl3_cosf(num) SDL_cosf(num)
#define sdl3_sinf(num) SDL_sinf(num)

#define sdl3_log(fmt, ...) SDL_Log(fmt, ##__VA_ARGS__)
#define sdl3_log_error(log_category, fmt, ...)                                 \
  SDL_LogError(log_category, fmt, ##__VA_ARGS__)
#define sdl3_get_error() SDL_GetError()

#define sdl3_render_geometry(renderer, texture, vertices, num_vertices,        \
                             indices, num_indices)                             \
  SDL_RenderGeometry(renderer, texture, vertices, num_vertices, indices,       \
                     num_indices)
#define sdl3_render_texture(renderer, texture, src_rect, dst_rect)             \
  SDL_RenderTexture(renderer, texture, src_rect, dst_rect)

#define sdl3_set_render_draw_color(renderer, r, g, b, a)                       \
  SDL_SetRenderDrawColor(renderer, r, g, b, a)
#define sdl3_render_lines(renderer, points, segments)                          \
  SDL_RenderLines(renderer, points, segments)
#define sdl3_set_render_draw_blend_mode(renderer, mode)                        \
  SDL_SetRenderDrawBlendMode(renderer, mode)
#define sdl3_render_fill_rect(renderer, rect) SDL_RenderFillRect(renderer, rect)
#define sdl3_set_render_clip_rect(renderer, rectangle)                         \
  SDL_SetRenderClipRect(renderer, rectangle)
#define sdl3_create_window_and_renderer(title, width, height, window_flags,    \
                                        window, renderer)                      \
  SDL_CreateWindowAndRenderer(title, width, height, window_flags, window,      \
                              renderer)
#define sdl3_destroy_renderer(renderer) SDL_DestroyRenderer(renderer)
#define sdl3_destroy_window(window) SDL_DestroyWindow(window)

#define sdl3_set_window_resizable(window, boolean)                             \
  SDL_SetWindowResizable(window, boolean)
#define sdl3_get_window_size(window, width, height)                            \
  SDL_GetWindowSize(window, width, height)
#define sdl3_get_mouse_state(mouse_x, mouse_y)                                 \
  SDL_GetMouseState(mouse_x, mouse_y)
#define sdl3_render_clear(renderer) SDL_RenderClear(renderer)
#define sdl3_render_present(renderer) SDL_RenderPresent(renderer)
#define sdl3_destroy_texture(texture) SDL_DestroyTexture(texture)

/** SDL3_Image specific */
#define sdl3_img_load_texture(renderer, path) IMG_LoadTexture(renderer, path)

/** SDL3_TTF specific */
#define sdl3_ttf_init() TTF_Init()
#define sdl3_ttf_quit() TTF_Quit()

#define sdl3_ttf_create_renderer_text_engine(renderer)                         \
  TTF_CreateRendererTextEngine(renderer)
#define sdl3_ttf_destroy_renderer_text_engine(text_engine)                     \
  TTF_DestroyRendererTextEngine(text_engine)

#define sdl3_ttf_open_font(path, size) TTF_OpenFont(path, size)
#define sdl3_ttf_close_font(font) TTF_CloseFont(font)

#define sdl3_ttf_set_font_size(font, size) TTF_SetFontSize(font, size)
#define sdl3_ttf_create_text(text_engine, font, string, string_length)         \
  TTF_CreateText(text_engine, font, string, string_length)
#define sdl3_ttf_set_text_color(text, r, g, b, a)                              \
  TTF_SetTextColor(text, r, g, b, a)
#define sdl3_ttf_destroy_text(text) TTF_DestroyText(text)

#define sdl3_ttf_draw_renderer_text(text, x, y) TTF_DrawRendererText(text, x, y)
#define sdl3_ttf_get_string_size(font, string, string_length, w, h)            \
  TTF_GetStringSize(font, string, string_length, w, h)

/** Clay specific */
#define clay_initialize(arena, dimensions, error_handler)                      \
  Clay_Initialize(arena, dimensions, error_handler)
#define clay_set_measure_text_function(function, fonts)                        \
  Clay_SetMeasureTextFunction(function, fonts)

#define clay_render_command_array_get(commands, index)                         \
  Clay_RenderCommandArray_Get(commands, index)
#define clay_begin_layout() Clay_BeginLayout()
#define clay_end_layout(delta_time) Clay_EndLayout(delta_time)
#define clay_min_memory_size() Clay_MinMemorySize()
#define clay_set_layout_dimensions(dimensions)                                 \
  Clay_SetLayoutDimensions(dimensions)
#define clay_update_scroll_containers(drag_scrolling, scroll_delta,            \
                                      delta_time)                              \
  Clay_UpdateScrollContainers(drag_scrolling, scroll_delta, delta_time)
#define clay_set_pointer_state(mouse_pos, button_mask)                         \
  Clay_SetPointerState(mouse_pos, button_mask)

#define clay_pointer_over(element_id) Clay_PointerOver(element_id)
#define clay_get_element_id(string) Clay_GetElementId(string)
#define clay_hovered() \ Clay_Hovered()
#define clay_on_hover(func, data) Clay_OnHover(func, data)

#endif // !CALCUL_ALIAS_H
