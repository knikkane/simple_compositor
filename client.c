// simple client ...

#include <GL/gl.h>  // or your OpenGL header
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
// Function declaration
char* readFile(const char* filename);

int main() {
    const char* vertex_src = readFile("vertex.glsl");
    const char* fragment_src = readFile("fragment.glsl");

    // ... rest of your OpenGL code ...

    free(vertex_src);
    free(fragment_src);

    return 0;
}
// Function to read the shader source
char* readFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Cannot open %s\n", filename);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    char* buffer = malloc(size + 1);
    if (!buffer) {
        fclose(file);
        fprintf(stderr, "Error: Memory allocation failed\n");
        return NULL;
    }

    fread(buffer, 1, size, file);
    buffer[size] = '\0';

    fclose(file);
    return buffer;
}


