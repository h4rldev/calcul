#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>

#include <calcul/alias.h>
#include <calcul/calcul_init.h>

sdl3_app_result_t SDL_AppInit(void **app_state, int argc, cstr **argv) {
  return calcul_init(app_state, argc, argv);
}

sdl3_app_result_t SDL_AppEvent(void *app_state, sdl3_event_t *event) {
  return calcul_event(app_state, event);
}

sdl3_app_result_t SDL_AppIterate(void *app_state) {
  return calcul_iterate(app_state);
}

void SDL_AppQuit(void *app_state, sdl3_app_result_t result) {
  calcul_quit(app_state, result);
}
