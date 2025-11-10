#include "renderer.h"
#include "compositor.h"
#include "surface.h"
#include "window.h"
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

static bool create_demo_scene(void);

int main(void) {
    // Create window 
    void* window = create_main_window(1280, 720);
    if (!window) {
        fprintf(stderr, "Failed to create window\n");
        return 1;
    }

    // Init modules
    if (!renderer_init(window)) {
        fprintf(stderr, "Failed to initialise renderer\n");
        destroy_main_window(window);
        return 1;
    }
    compositor_init();

    // Create example surfaces 
    if (!create_demo_scene()) {
        fprintf(stderr, "Failed to initialise demo surfaces\n");
        compositor_shutdown();
        renderer_shutdown();
        destroy_main_window(window);
        return 1;
    }
    puts("Simple compositor demo running. Close the window or press ESC to exit.");

    double last = glfwGetTime();

    // Main loop
    while (!should_close_window(window)) {

        // poll keyboard/mouse events
        poll_window_events();

        double now = glfwGetTime();
        float dt = now - last;
        last = now;

        // Update surface positions, animations, etc.
        compositor_update(dt);

        // Get surfaces for rendering
        Surface** list = NULL;
        size_t count = 0;
        compositor_get_surfaces(&list, &count);

        // Render
        renderer_begin_frame();
        for (size_t i = 0; i < count; i++)
            renderer_draw_surface(list[i]);
        // Present the current back buffer
        renderer_end_frame();
    }

    compositor_shutdown();
    renderer_shutdown();
    destroy_main_window(window);

    return 0;
}

static bool create_demo_scene(void)
{
    Surface* surfaces[] = {
        surface_create(80, 80, 260, 220, 0.2f, 0.2f, 0.8f, 0.6f),  // Back layer (translucent blue)
        surface_create(110, 120, 200, 150, 0.9f, 0.2f, 0.2f, 0.9f), // Mid layer (red)
        surface_create(160, 160, 120, 90, 1.0f, 1.0f, 1.0f, 0.8f),  // Highlight (light overlay)
        surface_create(320, 230, 150, 200, 0.0f, 1.0f, 0.0f, 1.0f)  // Independent surface (green)
    };

    for (size_t i = 0; i < sizeof(surfaces) / sizeof(surfaces[0]); ++i) {
        Surface* surface = surfaces[i];
        if (!surface) {
            return false;
        }
        if (!compositor_add_surface(surface)) {
            surface_destroy(surface);
            return false;
        }
    }
    return true;
}