#include "render.h"

/**
 * renders the World
 */

void initRenderState(RenderState *const render_state, SDL_Window *window)
{
	render_state->window = window;
}

void render(RenderState *const state)
{
	glClearColor(0.0, 0.5, 0.0, 0.7);
	glClear(GL_COLOR_BUFFER_BIT);
	SDL_GL_SwapWindow(state->window);
}
