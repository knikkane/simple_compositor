#include "compositor.h"

#include <stdio.h>

#define MAX_SURFACES 64

static Surface* g_surfaces[MAX_SURFACES];
static size_t g_surface_count = 0;

void compositor_init(void) {
    g_surface_count = 0;
    for (size_t i = 0; i < MAX_SURFACES; ++i) {
        g_surfaces[i] = NULL;
    }
}

bool compositor_add_surface(Surface* surface) {
    if (!surface) {
        fprintf(stderr, "compositor_add_surface: surface is NULL\n");
        return false;
    }
    if (g_surface_count >= MAX_SURFACES) {
        fprintf(stderr, "compositor_add_surface: surface capacity reached (%zu)\n", (size_t)MAX_SURFACES);
        return false;
    }
    g_surfaces[g_surface_count++] = surface;
    return true;
}

void compositor_update(float dt) {
    // Example animation:
    for (size_t i = 0; i < g_surface_count; i++) {
        Surface* surface = g_surfaces[i];
        if (!surface) {
            continue;
        }
        surface->x += 10.0f * dt;   // move slowly to the right
        if (surface->x > 1280.0f) {
            surface->x = -surface->w; // wrap around for a simple loop
        }
    }
}

void compositor_get_surfaces(Surface*** out_list, size_t* out_count) {
    if (out_list) {
        *out_list = g_surfaces;
    }
    if (out_count) {
        *out_count = g_surface_count;
    }
}

void compositor_shutdown(void) {
    for (size_t i = 0; i < g_surface_count; ++i) {
        surface_destroy(g_surfaces[i]);
        g_surfaces[i] = NULL;
    }
    g_surface_count = 0;
}
