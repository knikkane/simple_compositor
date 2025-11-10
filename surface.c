#include <stdio.h>
#include <stdlib.h>
#include "surface.h"

Surface* surface_create(float x, float y, float w, float h, float r, float g, float b, float a)
{
    Surface* s = malloc(sizeof(Surface));
    if (!s) {
        fprintf(stderr, "surface_create: out of memory\n");
        return NULL;
    }
    s->x = x;
    s->y = y;
    s->w = w;
    s->h = h;
    s->r = r;
    s->g = g;
    s->b = b;
    s->a = a;
    return s;
}

void surface_destroy(Surface* s)
{
    if (!s) return;
    free(s);
}
