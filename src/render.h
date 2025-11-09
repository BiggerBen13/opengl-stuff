#ifndef _READER_H
#define _READER_H

#include <SDL3/SDL.h>

#include "glad/glad.h"

typedef struct RenderState {
	SDL_Window *window;
} RenderState;

void initRenderState(RenderState *const render_state, SDL_Window *window);

void render(RenderState *const render_state);

#endif /* _READER_H */
