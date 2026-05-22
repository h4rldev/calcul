#include <SDL3/SDL.h>
#include <htils/basictypes.h>

//
//
//

#define CLAY_IMPLEMENTATION
#include <calcul/alias.h>
#include <calcul/clay_wrapper.h>
#include <calcul/renderer.h>

/** The amount of circle segments for smooth curves, works for even 4K.  */
#define NUM_CIRCLE_SEGMENTS 16

/**
 * @brief Fills a rounded rectangle with a color.
 *
 * @details Uses the SDL3 renderer to fill an \ref sdl3_frect_t with a color in
 * a single SDL3 call.
 *
 * @param renderer_data The renderer data
 * @param rect The rectangle to fill
 * @param corner_radius The corner radius
 * @param _color The color to fill with
 *
 * @pre
 * - @c renderer_data, @c rect, @c corner_radius and @c _color must be valid.
 * - @c corner_radius can't be lower than 0.
 */
static void sdl3_render__fill_rounded_rect(sdl3_renderer_data_t *renderer_data,
                                           const sdl3_frect_t rect,
                                           const f32 corner_radius,
                                           const clay_color_t _color) {
  const sdl3_fcolor_t color = {_color.r / 255.f, _color.g / 255.f,
                               _color.b / 255.f, _color.a / 255.f};
  i64 index_count = 0, vertex_count = 0;

  const f32 min_radius = sdl3_min(rect.w, rect.h) / 2.0f;
  const f32 clamped_radius = sdl3_min(corner_radius, min_radius);

  const u64 num_circle_segments =
      sdl3_max(NUM_CIRCLE_SEGMENTS, (int)clamped_radius * 0.5f);

  i32 total_vertices = 4 + (4 * (num_circle_segments * 2)) + 2 * 4;
  i32 total_indices = 6 + (4 * (num_circle_segments * 3)) + 6 * 4;

  sdl3_vertex_t vertices[total_vertices];
  i32 indices[total_indices];

  sdl3_fpoint_t zero_center_tl = {.x = 0.0f, .y = 0.0f};
  sdl3_fpoint_t one_center_tr = {.x = 1.0f, .y = 0.0f};
  sdl3_fpoint_t two_center_br = {.x = 1.0f, .y = 1.0f};
  sdl3_fpoint_t three_center_bl = {.x = 0.0f, .y = 1.0f};

  sdl3_fpoint_t zero_center_tl_pos = {.x = rect.x + clamped_radius,
                                      .y = rect.y + clamped_radius};
  sdl3_fpoint_t one_center_tr_pos = {.x = rect.x + rect.w - clamped_radius,
                                     .y = rect.y + clamped_radius};
  sdl3_fpoint_t two_center_br_pos = {.x = rect.x + rect.w - clamped_radius,
                                     .y = rect.y + rect.h - clamped_radius};
  sdl3_fpoint_t three_center_bl_pos = {.x = rect.x + clamped_radius,
                                       .y = rect.y + rect.h - clamped_radius};

  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = zero_center_tl_pos,
      .color = color,
      .tex_coord = zero_center_tl,
  };
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = one_center_tr_pos,
      .color = color,
      .tex_coord = one_center_tr,
  };
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = two_center_br_pos,
      .color = color,
      .tex_coord = two_center_br,
  };
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = three_center_bl_pos,
      .color = color,
      .tex_coord = three_center_bl,
  };

  indices[index_count++] = 0;
  indices[index_count++] = 1;
  indices[index_count++] = 3;
  indices[index_count++] = 1;
  indices[index_count++] = 2;
  indices[index_count++] = 3;

  const f32 step = (sdl3_pi_f / 2) / num_circle_segments;
  for (u64 i = 0; i < num_circle_segments; i++) {
    const f32 angle1 = (f32)i * step;
    const f32 angle2 = (f32)(i + 1.0f) * step;

    for (u64 j = 0; j < 4; j++) {
      f32 cx, cy, sign_x, sign_y;
      switch (j) {
      case 0: /** Top Left */
        cx = rect.x + clamped_radius;
        cy = rect.y + clamped_radius;
        sign_x = -1;
        sign_y = -1;
        break;
      case 1: /** Top Right */
        cx = rect.x + rect.w - clamped_radius;
        cy = rect.y + clamped_radius;
        sign_x = 1;
        sign_y = -1;
        break;
      case 2: /** Bottom Right */
        cx = rect.x + rect.w - clamped_radius;
        cy = rect.y + rect.h - clamped_radius;
        sign_x = 1;
        sign_y = 1;
        break;
      case 3: /** Bottom Left */
        cx = rect.x + clamped_radius;
        cy = rect.y + rect.h - clamped_radius;
        sign_x = -1;
        sign_y = 1;
        break;
      default:
        return;
      }

      vertices[vertex_count++] = (sdl3_vertex_t){
          .position =
              {
                  .x = cx + sdl3_cosf(angle1) * clamped_radius * sign_x,
                  .y = cy + sdl3_sinf(angle1) * clamped_radius * sign_y,
              },
          .color = color,
          .tex_coord = {.x = 0, .y = 0},
      };
      vertices[vertex_count++] = (sdl3_vertex_t){
          .position =
              {
                  .x = cx + sdl3_cosf(angle2) * clamped_radius * sign_x,
                  .y = cy + sdl3_sinf(angle2) * clamped_radius * sign_y,
              },
          .color = color,
          .tex_coord = {.x = 0, .y = 0},
      };

      indices[index_count++] = j;
      indices[index_count++] = vertex_count - 2;
      indices[index_count++] = vertex_count - 1;
    }
  }

  /** Top Edge */
  sdl3_fpoint_t top_edge_top_left = {
      .x = rect.x + clamped_radius,
      .y = rect.y,
  };
  sdl3_fpoint_t top_edge_top_right = {
      .x = rect.x + rect.w - clamped_radius,
      .y = rect.y,
  };

  /** Top Edge Top Left */
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = top_edge_top_left,
      .color = color,
      .tex_coord = {.x = 1.0f, .y = 0.0f},
  };

  /** Top Edge Top Right */
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = top_edge_top_right,
      .color = color,
      .tex_coord = {.x = 1.0f, .y = 0.0f},
  };

  indices[index_count++] = 0;
  indices[index_count++] = vertex_count - 2; /** Top Edge Top Left */
  indices[index_count++] = vertex_count - 1; /** Top Edge Top Right */
  indices[index_count++] = 1;
  indices[index_count++] = 0;
  indices[index_count++] = vertex_count - 1; /** Top Edge Top Right */

  /** Right Edge */
  sdl3_fpoint_t right_edge_top_right = {
      .x = rect.x + rect.w,
      .y = rect.y + clamped_radius,
  };

  sdl3_fpoint_t right_edge_bottom_right = {
      .x = rect.x + rect.w,
      .y = rect.y + rect.h - clamped_radius,
  };

  /** Right Edge Top Right */
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = right_edge_top_right,
      .color = color,
      .tex_coord = {.x = 1.0f, .y = 0.0f},
  };

  /** Right Edge Bottom Right */
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = right_edge_bottom_right,
      .color = color,
      .tex_coord = {.x = 1.0f, .y = 1.0f},
  };

  indices[index_count++] = 1;
  indices[index_count++] = vertex_count - 2; /** Right Edge Top Right */
  indices[index_count++] = vertex_count - 1; /** Right Edge Bottom Right */
  indices[index_count++] = 2;
  indices[index_count++] = 1;
  indices[index_count++] = vertex_count - 1; /** Right Edge Bottom Right */

  /** Bottom Edge */
  sdl3_fpoint_t bottom_edge_bottom_right = {
      .x = rect.x + rect.w - clamped_radius,
      rect.y + rect.h,
  };

  sdl3_fpoint_t bottom_edge_bottom_left = {
      .x = rect.x + clamped_radius,
      rect.y + rect.h,
  };

  /** Bottom Edge Bottom Right */
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = bottom_edge_bottom_right,
      .color = color,
      .tex_coord = {.x = 1.0f, .y = 1.0f},
  };

  /** Bottom Edge Bottom Left */
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = bottom_edge_bottom_left,
      .color = color,
      .tex_coord = {.x = 0.0f, .y = 1.0f},
  };

  indices[index_count++] = 2;
  indices[index_count++] = vertex_count - 2; /** Bottom Edge Bottom Right */
  indices[index_count++] = vertex_count - 1; /** Bottom Edge Bottom Left */
  indices[index_count++] = 3;
  indices[index_count++] = 2;
  indices[index_count++] = vertex_count - 1; /** Bottom Edge Bottom Left */

  /** Left Edge */
  sdl3_fpoint_t left_edge_bottom_left = {
      .x = rect.x,
      .y = rect.y + rect.h - clamped_radius,
  };

  sdl3_fpoint_t left_edge_top_left = {
      .x = rect.x,
      .y = rect.y + clamped_radius,
  };

  /** Left Edge Bottom Left */
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = left_edge_bottom_left,
      .color = color,
      .tex_coord = {.x = 0.0f, .y = 1.0f},
  };

  /** Left Edge Top Left */
  vertices[vertex_count++] = (sdl3_vertex_t){
      .position = left_edge_top_left,
      .color = color,
      .tex_coord = {.x = 0.0f, .y = 0.0f},
  };

  indices[index_count++] = 3;
  indices[index_count++] = vertex_count - 2; /** Left Edge Bottom Left */
  indices[index_count++] = vertex_count - 1; /** Left Edge Top Left */
  indices[index_count++] = 0;
  indices[index_count++] = 3;
  indices[index_count++] = vertex_count - 1; /** Left Edge Top Left */

  sdl3_render_geometry(renderer_data->renderer, null, vertices, vertex_count,
                       (i32 *)indices, (i32)index_count);
}

/**
 * @brief Renders an arc.
 *
 * @details Uses the SDL3 renderer to render an arc using <a
 * href="https://wiki.libsdl.org/SDL3/SDL_RenderLines"
 * target="_blank">SDL_RenderLines()</a>.
 *
 * @param renderer_data The renderer data
 * @param center The center of the arc
 * @param radius The radius of the arc
 * @param start_angle The start angle of the arc
 * @param end_angle The end angle of the arc
 * @param thickness The thickness of the arc
 * @param color The color of the arc
 *
 * @pre
 *  - @c renderer_data, @c center, @c radius, @c start_angle, @c end_angle, @c
 * thickness and @c color must be valid.
 *  - @c start_angle and @c end_angle must be in the range [0, 360].
 *
 *  @see <a href="https://wiki.libsdl.org/SDL3/SDL_RenderLines"
 * target="_blank">SDL_RenderLines()</a>
 */
static void sdl3_render__render_arc(sdl3_renderer_data_t *renderer_data,
                                    const sdl3_fpoint_t center,
                                    const f32 radius, const f32 start_angle,
                                    const f32 end_angle, const f32 thickness,
                                    const clay_color_t color) {
  sdl3_set_render_draw_color(renderer_data->renderer, color.r, color.g, color.b,
                             color.a);

  const f32 rad_start = start_angle * (sdl3_pi_f / 180.0f);
  const f32 rad_end = end_angle * (sdl3_pi_f / 180.0f);

  const u64 num_segments = sdl3_max(NUM_CIRCLE_SEGMENTS, (int)(radius * 1.5f));
  const f32 angle_step = (rad_end - rad_start) / (f32)num_segments;
  const f32 thickness_step = 0.4f;

  for (f32 t = thickness_step; t < thickness - thickness_step;
       t += thickness_step) {
    sdl3_fpoint_t points[num_segments + 1];
    const f32 clamped_radius = sdl3_max(radius - t, 1.0f);

    for (u64 i = 0; i <= num_segments; i++) {
      const f32 angle = rad_start + i * angle_step;
      points[i] = (sdl3_fpoint_t){
          .x = sdl3_roundf(center.x + sdl3_cosf(angle) * clamped_radius),
          .y = sdl3_roundf(center.y + sdl3_sinf(angle) * clamped_radius),
      };
    }

    sdl3_render_lines(renderer_data->renderer, points, num_segments + 1);
  }
}

sdl3_rect_t current_clipping_rectangle;

static void handle_rect(sdl3_renderer_data_t *renderer_data,
                        clay_render_command_t *rcommand, sdl3_frect_t rect) {
  clay_rectangle_render_data_t *rectangle_data =
      &rcommand->renderData.rectangle;

  sdl3_set_render_draw_blend_mode(renderer_data->renderer, SDL_BLENDMODE_BLEND);
  sdl3_set_render_draw_color(
      renderer_data->renderer, rectangle_data->backgroundColor.r,
      rectangle_data->backgroundColor.g, rectangle_data->backgroundColor.b,
      rectangle_data->backgroundColor.a);

  if (rectangle_data->cornerRadius.topLeft > 0)
    sdl3_render__fill_rounded_rect(renderer_data, rect,
                                   rectangle_data->cornerRadius.topLeft,
                                   rectangle_data->backgroundColor);
  else
    sdl3_render_fill_rect(renderer_data->renderer, &rect);
}

static void handle_text(sdl3_renderer_data_t *renderer_data,
                        clay_render_command_t *rcommand, sdl3_frect_t rect) {
  clay_text_render_data_t *text_data = &rcommand->renderData.text;

  sdl3_ttf_font_t *font = renderer_data->fonts[text_data->fontId];
  sdl3_ttf_set_font_size(font, text_data->fontSize);

  sdl3_ttf_text_t *text = sdl3_ttf_create_text(
      renderer_data->text_engine, font, text_data->stringContents.chars,
      text_data->stringContents.length);

  sdl3_ttf_set_text_color(text, text_data->textColor.r, text_data->textColor.g,
                          text_data->textColor.b, text_data->textColor.a);

  sdl3_ttf_draw_renderer_text(text, rect.x, rect.y);
  sdl3_ttf_destroy_text(text);
}

static void handle_border(sdl3_renderer_data_t *renderer_data,
                          clay_render_command_t *rcommand, sdl3_frect_t rect) {
  clay_border_render_data_t *border_data = &rcommand->renderData.border;
  f32 starting_x, starting_y, length;
  sdl3_frect_t line;
  sdl3_fpoint_t arc_pos;

  const f32 min_radius = sdl3_min(rect.w, rect.h) / 2.0f;
  const clay_corner_radius_t clamped_radii = {
      .topLeft = sdl3_min(border_data->cornerRadius.topLeft, min_radius),
      .topRight = sdl3_min(border_data->cornerRadius.topRight, min_radius),
      .bottomLeft = sdl3_min(border_data->cornerRadius.bottomLeft, min_radius),
      .bottomRight =
          sdl3_min(border_data->cornerRadius.bottomRight, min_radius),
  };

  sdl3_set_render_draw_color(renderer_data->renderer, border_data->color.r,
                             border_data->color.g, border_data->color.b,
                             border_data->color.a);

  if (border_data->width.left > 0) {
    starting_y = rect.y + clamped_radii.topLeft;
    length = rect.h - clamped_radii.topLeft - clamped_radii.bottomLeft;

    line.x = rect.x - 1;
    line.y = starting_y;
    line.w = border_data->width.left;
    line.h = length;
    sdl3_render_fill_rect(renderer_data->renderer, &line);
  }

  if (border_data->width.right > 0) {
    starting_x = rect.x + rect.w - (f32)border_data->width.right + 1;
    starting_y = rect.y + clamped_radii.topRight;
    length = rect.h - clamped_radii.topRight - clamped_radii.bottomRight;

    line.x = starting_x;
    line.y = starting_y;
    line.w = border_data->width.right;
    line.h = length;
    sdl3_render_fill_rect(renderer_data->renderer, &line);
  }

  if (border_data->width.top > 0) {
    starting_x = rect.x + clamped_radii.topLeft;
    length = rect.w - clamped_radii.topLeft - clamped_radii.topRight;

    line.x = starting_x;
    line.y = rect.y - 1;
    line.w = length;
    line.h = border_data->width.top;
    sdl3_render_fill_rect(renderer_data->renderer, &line);
  }

  if (border_data->width.bottom > 0) {
    starting_x = rect.x + clamped_radii.bottomLeft;
    starting_y = rect.y + rect.h - (f32)border_data->width.bottom + 1;
    length = rect.w - clamped_radii.bottomLeft - clamped_radii.bottomRight;

    line.x = starting_x;
    line.y = starting_y;
    line.w = length;
    line.h = border_data->width.bottom;
    sdl3_render_fill_rect(renderer_data->renderer, &line);
  }

  /** Corners */

  if (border_data->cornerRadius.topLeft > 0) {
    arc_pos.x = rect.x + clamped_radii.topLeft - 1;
    arc_pos.y = rect.y + clamped_radii.topLeft - 1;

    sdl3_render__render_arc(renderer_data, arc_pos, clamped_radii.topLeft,
                            180.0f, 270.0f, border_data->width.top,
                            border_data->color);
  }

  if (border_data->cornerRadius.topRight > 0) {
    arc_pos.x = rect.x + rect.w - clamped_radii.topRight + 1;
    arc_pos.y = rect.y + clamped_radii.topRight - 1;

    sdl3_render__render_arc(renderer_data, arc_pos, clamped_radii.topRight,
                            270.0f, 360.0f, border_data->width.top,
                            border_data->color);
  }

  if (border_data->cornerRadius.bottomLeft > 0) {
    arc_pos.x = rect.x + clamped_radii.bottomLeft - 1;
    arc_pos.y = rect.y + rect.h - clamped_radii.bottomLeft;

    sdl3_render__render_arc(renderer_data, arc_pos, clamped_radii.bottomLeft,
                            90.0f, 180.0f, border_data->width.bottom,
                            border_data->color);
  }

  if (border_data->cornerRadius.bottomRight > 0) {
    arc_pos.x = rect.x + rect.w - clamped_radii.bottomRight;
    arc_pos.y = rect.y + rect.h - clamped_radii.bottomRight;

    sdl3_render__render_arc(renderer_data, arc_pos, clamped_radii.bottomRight,
                            0.0f, 90.0f, border_data->width.bottom,
                            border_data->color);
  }
}

static void handle_scissor_start(sdl3_renderer_data_t *renderer_data,
                                 clay_render_command_t *rcommand) {
  clay_bounding_box_t scissor_bounding_box = rcommand->boundingBox;
  current_clipping_rectangle = (sdl3_rect_t){
      .x = scissor_bounding_box.x,
      .y = scissor_bounding_box.y,
      .w = scissor_bounding_box.width,
      .h = scissor_bounding_box.height,
  };
  sdl3_set_render_clip_rect(renderer_data->renderer,
                            &current_clipping_rectangle);
}

static void handle_image(sdl3_renderer_data_t *renderer_data,
                         clay_render_command_t *rcommand, sdl3_frect_t rect) {
  sdl3_texture_t *image =
      (sdl3_texture_t *)rcommand->renderData.image.imageData;
  const sdl3_frect_t image_rect = {
      .x = rect.x,
      .y = rect.y,
      .w = rect.w,
      .h = rect.h,
  };
  sdl3_render_texture(renderer_data->renderer, image, null, &image_rect);
}

void sdl3_render__render_clay_commands(sdl3_renderer_data_t *renderer_data,
                                       clay_render_command_array_t *rcommands) {
  for (i32 i = 0; i < rcommands->length; i++) {
    clay_render_command_t *rcommand =
        clay_render_command_array_get(rcommands, i);
    clay_bounding_box_t bounding_box = rcommand->boundingBox;
    const sdl3_frect_t rect = {
        .x = bounding_box.x,
        .y = bounding_box.y,
        .w = bounding_box.width,
        .h = bounding_box.height,
    };

    switch (rcommand->commandType) {
    case CLAY_RENDER_COMMAND_TYPE_RECTANGLE:
      handle_rect(renderer_data, rcommand, rect);
      break;

    case CLAY_RENDER_COMMAND_TYPE_TEXT:
      handle_text(renderer_data, rcommand, rect);
      break;
    case CLAY_RENDER_COMMAND_TYPE_BORDER:
      handle_border(renderer_data, rcommand, rect);
      break;
    case CLAY_RENDER_COMMAND_TYPE_SCISSOR_START:
      handle_scissor_start(renderer_data, rcommand);
      break;
    case CLAY_RENDER_COMMAND_TYPE_SCISSOR_END:
      sdl3_set_render_clip_rect(renderer_data->renderer, null);
      break;
    case CLAY_RENDER_COMMAND_TYPE_IMAGE:
      handle_image(renderer_data, rcommand, rect);
      break;
    default:
      sdl3_log("Unknown render command type: %d", rcommand->commandType);
    }
  }
}
