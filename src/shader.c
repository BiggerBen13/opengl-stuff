#include "shader.h"

#include "glad/glad.h"
#include <errno.h>

/**
 * this returns a heap allocated string which should be freed by the user when
 * no longer needed
 */
const char *readFileToString(const char *const path)
{
        FILE *file = NULL;
        long file_length = 0;
        char *file_string = NULL;

        file = fopen(path, "r");

        if (file == NULL) {
                SDL_Log("Couldn't open file: %s", strerror(errno));
                goto exit;
        }

        /* Jumps to the end of the file, tells the cursor position and goes back
         * to the beginning */
        if (fseek(file, 0, SEEK_END) < 0) {
                SDL_Log("Couldn't not seek to end: %s", strerror(errno));
                goto exit;
        }
        file_length = ftell(file);
        if (file_length < 0) {
                SDL_Log("Couldn't get cursor position: %s", strerror(errno));
                goto exit;
        }
        if (fseek(file, 0, SEEK_SET) < 0) {
                SDL_Log("Couldn't resest cursor position: %s", strerror(errno));
        }
        /* allocates a buffer on the heap to fit the file */
        file_string = malloc(file_length);
        if (file_string == NULL) {
                SDL_Log("Couldn't allocate memory: %s", strerror(errno));
                goto exit;
        }

        fread(file_string, 1, file_length, file);
        SDL_Log("Read file %s with content: %s", path, file_string);
exit:
        if (file != NULL)
                fclose(file);
        return file_string;
}

Shader newShader(const char *const vertex_path, const char *const fragment_path)
{
        Shader shader = {0};
        unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
        unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);

        const char *const vertex_shader_src = readFileToString(vertex_path);
        const char *const fragment_shader_src = readFileToString(fragment_path);

        glShaderSource(vertex_shader, 1, &vertex_shader_src, NULL);
        glShaderSource(fragment_shader, 1, &fragment_shader_src, NULL);

        glCompileShader(vertex_shader);
        glCompileShader(fragment_shader);

        checkCompileErrors(vertex_shader);
        checkCompileErrors(fragment_shader);

        shader.id = glCreateProgram();

        glAttachShader(shader.id, vertex_shader);
        glAttachShader(shader.id, fragment_shader);

        glLinkProgram(shader.id);

        checkLinkErrors(shader.id);

        glDeleteShader(vertex_shader);
        glDeleteShader(fragment_shader);

        free((void *)vertex_shader_src);
        free((void *)fragment_shader_src);

        return shader;
}

void checkCompileErrors(const unsigned int shader)
{
        char info_log[4096];
        int success;

        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
                glGetShaderInfoLog(shader, 1024, NULL, info_log);
                SDL_Log("Shader compilation failed: %s", info_log);
        }
}

void checkLinkErrors(const unsigned int program)
{
        char info_log[4096];
        int success;

        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if (!success) {
                glGetProgramInfoLog(program, 1024, NULL, info_log);
                SDL_Log("Program linking failed: %s", info_log);
        }
}

void deleteShader(Shader shader) { glDeleteProgram(shader.id); }

void useShader(const Shader *const shader) { glUseProgram(shader->id); }
