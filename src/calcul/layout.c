#include <calcul/alias.h>
#include <calcul/clay_wrapper.h>
#include <calcul/layout.h>

clay_render_command_array_t calcul_create_layout(void) {
  clay_begin_layout();

  return clay_end_layout(0.1f);
}
