#define USE_ARENA
#include <htils.h>

int main(void) {
  arena_t *arena = arena_new(MiB(1), KiB(128));

  return 0;
}
