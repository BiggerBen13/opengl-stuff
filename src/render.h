#ifndef _RENDER_H
#define _RENDER_H

#include <SDL3/SDL.h>

#include "glad/glad.h"

#include "shader.h"

typedef struct RenderState {
        SDL_Window *window;
        unsigned int vertex_buffer;
        unsigned int vertex_array;
        Shader shader;
} RenderState;

void initRenderState(RenderState *const render_state, SDL_Window *window);

void deinitRenderState(RenderState *const render_state);

void render(RenderState *const render_state);

#endif /* _RENDER_H */
