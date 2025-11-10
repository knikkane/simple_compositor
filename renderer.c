#include "renderer.h"
#include "window.h"
#include "surface.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

static void* s_window_handle = NULL;
static GLuint s_shader_program = 0;
static GLuint s_vao = 0;
static GLuint s_vbo = 0;
static GLint s_uniform_position = -1;
static GLint s_uniform_size = -1;
static GLint s_uniform_color = -1;
static int s_window_width = 1280;
static int s_window_height = 720;

static char* read_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) return NULL;
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    char* buffer = malloc(size + 1);
    if (!buffer) { fclose(file); return NULL; }
    fread(buffer, 1, size, file);
    buffer[size] = '\0';
    fclose(file);
    return buffer;
}

static GLuint compile_shader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info_log[512];
        glGetShaderInfoLog(shader, 512, NULL, info_log);
        fprintf(stderr, "Shader error: %s\n", info_log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

static GLuint create_shader_program(const char* vertex_src, const char* fragment_src) {
    GLuint vs = compile_shader(GL_VERTEX_SHADER, vertex_src);
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, fragment_src);
    if (!vs || !fs) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        return 0;
    }
    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char info_log[512];
        glGetProgramInfoLog(program, 512, NULL, info_log);
        fprintf(stderr, "Link error: %s\n", info_log);
        glDeleteProgram(program);
        glDeleteShader(vs);
        glDeleteShader(fs);
        return 0;
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}

bool renderer_init(void* window) {
    if (!window) {
        fprintf(stderr, "renderer_init: window handle is NULL\n");
        return false;
    }

    s_window_handle = window;
    glewExperimental = GL_TRUE;
    GLenum glew_err = glewInit();
    if (glew_err != GLEW_OK) {
        fprintf(stderr, "GLEW init error: %s\n", (const char*)glewGetErrorString(glew_err));
        s_window_handle = NULL;
        return false;
    }
    
    GLFWwindow* win = (GLFWwindow*)window;
    glfwGetWindowSize(win, &s_window_width, &s_window_height);
    glViewport(0, 0, s_window_width, s_window_height);
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    char* vs_src = read_file("vertex.glsl");
    char* fs_src = read_file("fragment.glsl");
    if (!vs_src || !fs_src) {
        fprintf(stderr, "Failed to load shaders\n");
        if (vs_src) free(vs_src);
        if (fs_src) free(fs_src);
        renderer_shutdown();
        s_window_handle = NULL;
        return false;
    }
    
    s_shader_program = create_shader_program(vs_src, fs_src);
    free(vs_src);
    free(fs_src);
    
    if (!s_shader_program) {
        fprintf(stderr, "Failed to create shader program\n");
        renderer_shutdown();
        s_window_handle = NULL;
        return false;
    }

    s_uniform_position = glGetUniformLocation(s_shader_program, "uPosition");
    s_uniform_size = glGetUniformLocation(s_shader_program, "uSize");
    s_uniform_color = glGetUniformLocation(s_shader_program, "uColor");
    if (s_uniform_position < 0 || s_uniform_size < 0 || s_uniform_color < 0) {
        fprintf(stderr, "Failed to locate shader uniforms\n");
        renderer_shutdown();
        s_window_handle = NULL;
        return false;
    }
    
    // Simple quad: just positions (no texture coords)
    float quad[] = {
        0.0f, 0.0f,  // bottom-left
        1.0f, 0.0f,  // bottom-right
        1.0f, 1.0f,  // top-right
        0.0f, 0.0f,  // bottom-left
        1.0f, 1.0f,  // top-right
        0.0f, 1.0f   // top-left
    };
    
    glGenVertexArrays(1, &s_vao);
    glGenBuffers(1, &s_vbo);
    
    glBindVertexArray(s_vao);
    glBindBuffer(GL_ARRAY_BUFFER, s_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    return true;
}

void renderer_shutdown(void) {
    if (s_shader_program) {
        glDeleteProgram(s_shader_program);
        s_shader_program = 0;
    }
    if (s_vbo) {
        glDeleteBuffers(1, &s_vbo);
        s_vbo = 0;
    }
    if (s_vao) {
        glDeleteVertexArrays(1, &s_vao);
        s_vao = 0;
    }
    s_uniform_position = s_uniform_size = s_uniform_color = -1;
    s_window_handle = NULL;
    s_window_width = 0;
    s_window_height = 0;
}

void renderer_begin_frame(void) {
    if (!s_shader_program) {
        return;
    }
    glClear(GL_COLOR_BUFFER_BIT);
}

void renderer_draw_surface(const Surface* s) {
    if (!s || !s_shader_program) return;
    
    glUseProgram(s_shader_program);
    
    // Convert window coords to NDC
    float ndc_x = (s->x / s_window_width) * 2.0f - 1.0f;
    float ndc_y = 1.0f - ((s->y + s->h) / s_window_height) * 2.0f;
    float ndc_w = (s->w / s_window_width) * 2.0f;
    float ndc_h = (s->h / s_window_height) * 2.0f;
    
    if (s_uniform_position >= 0) {
        glUniform2f(s_uniform_position, ndc_x, ndc_y);
    }
    if (s_uniform_size >= 0) {
        glUniform2f(s_uniform_size, ndc_w, ndc_h);
    }
    if (s_uniform_color >= 0) {
        glUniform4f(s_uniform_color, s->r, s->g, s->b, s->a);
    }
    
    glBindVertexArray(s_vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

void renderer_end_frame(void) {
    if (s_window_handle) {
        swap_window_buffers(s_window_handle);
    }
}
