#ifndef RENDERER_H
#define RENDERER_H

#include <stdbool.h>
#include "surface.h"

/**
 * Basic preparation of the OpenGL renderer for drawing. Returns false if initialisation fails.
 */
bool renderer_init(void* window_handle);

/**
 * Free renderer-owned GPU resources.
 */
void renderer_shutdown(void);

void renderer_begin_frame(void);
void renderer_draw_surface(const Surface* surface);
void renderer_end_frame(void);

#endif /* RENDERER_H */
