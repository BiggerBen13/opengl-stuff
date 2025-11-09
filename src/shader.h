#ifndef _SHADER_H
#define _SHADER_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <SDL3/SDL.h>

typedef struct Shader {
        uint32_t id;
} Shader;

Shader newShader(const char *const vertex_path,
                 const char *const fragment_path);
void useShader(const Shader *const shader);

void checkCompileErrors(const unsigned int shader);
void checkLinkErrors(const unsigned int shader);

#endif /* _SHADER_H */
