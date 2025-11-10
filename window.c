#include <stdbool.h>
#include <stddef.h>
#include <GLFW/glfw3.h>
#include "window.h"

static bool g_glfw_initialised = false;
static size_t g_window_count = 0;

void* create_main_window(int width, int height)
{
    if (!g_glfw_initialised) {
        if (!glfwInit()) {
            return NULL;
        }
        g_glfw_initialised = true;
    }

    // Request OpenGL 3.3 Core, enough for a simple compositor-style pipeline
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* win = glfwCreateWindow(width, height, "Simple Compositor", NULL, NULL);
    if (!win) {
        if (g_window_count == 0) {
            glfwTerminate();
            g_glfw_initialised = false;
        }
        return NULL;
    }

    glfwMakeContextCurrent(win);
    g_window_count++;
    return win;
}

bool should_close_window(void* window)
{
    if (!window) {
        return true;
    }
    return glfwWindowShouldClose((GLFWwindow*)window) != 0;
}

void poll_window_events(void)
{
    glfwPollEvents();
}

void swap_window_buffers(void* window)
{
    if (!window) {
        return;
    }
    glfwSwapBuffers((GLFWwindow*)window);
}

void destroy_main_window(void* window)
{
    if (window) {
        glfwDestroyWindow((GLFWwindow*)window);
        if (g_window_count > 0) {
            g_window_count--;
        }
    }

    if (g_glfw_initialised && g_window_count == 0) {
        glfwTerminate();
        g_glfw_initialised = false;
    }
}
