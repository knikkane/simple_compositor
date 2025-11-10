#ifndef COMPOSITOR_H
#define COMPOSITOR_H

#include <stdbool.h>
#include <stddef.h>
#include "surface.h"

/**
 * Initialise the compositor module. Call once during startup.
 */
void compositor_init(void);

/**
 * Add a new surface to the compositor. Ownership of the surface is transferred
 * to the compositor; it will be released on shutdown.
 *
 * Returns true on success, false if the surface list is full or the pointer is invalid.
 */
bool compositor_add_surface(Surface* surface);

/**
 * Advance simple animations and state for every surface.
 *
 * @param dt Elapsed time in seconds since the previous frame.
 */
void compositor_update(float dt);

/**
 * Return the current list of surfaces for rendering.
 * The lifetime of the returned pointers is managed by the compositor.
 */
void compositor_get_surfaces(Surface*** out_list, size_t* out_count);

/**
 * Release all compositor-owned resources.
 */
void compositor_shutdown(void);

#endif /* COMPOSITOR_H */
