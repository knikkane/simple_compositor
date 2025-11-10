#ifndef SURFACE_H
#define SURFACE_H

typedef struct Surface{
    float x, y;
    float w, h;
    float r, g, b, a;  // Color (RGBA)
} Surface;

/**
 * Allocate a new Surface describing an axis-aligned rectangle in window space.
 */
Surface* surface_create(float x, float y, float w, float h, float r, float g, float b, float a);

/**
 * Release a Surface created with surface_create.
 */
void surface_destroy(Surface* s);

#endif // SURFACE_H
