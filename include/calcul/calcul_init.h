#ifndef CALCUL_CALCUL_INIT_H
#define CALCUL_CALCUL_INIT_H

#define USE_ARENA
#include <SDL3/SDL.h>
#include <htils.h>

//
//
//

#include <calcul/alias.h>
#include <calcul/renderer.h>

//
//
//

typedef struct app_state {
  sdl3_window_t *window;
  sdl3_renderer_data_t renderer_data;
  arena_t *arena;
} app_state_t;

//
//
//

sdl3_app_result_t calcul_init(void **app_state, int argc, cstr **argv);

sdl3_app_result_t calcul_event(void *app_state, sdl3_event_t *event);
sdl3_app_result_t calcul_iterate(void *app_state);

void calcul_quit(void *app_state, sdl3_app_result_t result);

#endif // !CALCUL_CALCUL_INIT_H
