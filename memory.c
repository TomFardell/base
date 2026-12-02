#include "memory.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Takes same args as printf
#define memory_abort(...) statement(_memory_abort(__FILE__, __LINE__, __func__, __VA_ARGS__))

[[noreturn]] static void _memory_abort(const char *file, int line, const char *func, ...) {
  va_list args;
  va_start(args);

  const char *message = va_arg(args, const char *);

  fprintf(stderr, "\n");
  fprintf(stderr, "> ---| Memory error |---\n");
  fprintf(stderr, "> Error in %s->%s (line %d)\n", file, func, line);
  fprintf(stderr, "> ");
  vfprintf(stderr, message, args);
  fprintf(stderr, "\n");
  fprintf(stderr, "Terminating program\n");

  va_end(args);

  exit(EXIT_FAILURE);
}

void mem_swap(void **mem1, void **mem2) {
  void *temp = *mem1;
  *mem1 = *mem2;
  *mem2 = temp;
}

Arena arena_init(U64 size) {
  Arena a = {
      .base_pos = malloc(size),
      .offset = 0,
      .capacity = size,
  };

  if (a.capacity > 0 && !a.base_pos) {
    memory_abort("Error allocating arena of size %" U64f " bytes", size);
  }

  return a;
}

U8 *arena_alloc(Arena *a, U64 size, U8 align) {
  U64 initial_offset = a->offset;

  // Align the first byte to the specified alignment
  if (a->offset % align) {
    a->offset += align - (a->offset % align);
  }

  U8 *start_pos = a->base_pos + a->offset;
  a->offset += size;

  if (a->offset > a->capacity) {
    memory_abort("Allocating %" U64f " more (%" U64f " total) bytes would exceed capacity %" U64f " of arena",
                 a->offset - initial_offset, a->offset, a->capacity);
  }

  return start_pos;
}

void arena_reset(Arena *a) {
  a->offset = 0;
}

void arena_zero(Arena *a) {
  memset(a->base_pos, 0, a->capacity);
  arena_reset(a);
}

void arena_pop(Arena *a, U64 size) {
  U64 to_pop = clamp_above(size, a->offset);  // Pop at most the offset
  a->offset -= to_pop;
}

void arena_free(Arena *a) {
  free(a->base_pos);
  a->base_pos = nullptr;
}
