#include "render.h"

const float VERTICES[] = {
    -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, /* Vertex 0 */
    0.5f,  -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, /* Vertex 1 */
    0.0f,  0.5f,  0.0f, 0.0f, 0.0f, 1.0f, /* Vertex 2 */
};

/**
 * renders the World
 */
void initRenderState(RenderState *const render_state, SDL_Window *window)
{
        render_state->window = window;

        /* Initialize Vertex Buffer and Vertex Array */
        glGenVertexArrays(1, &render_state->vertex_array);
        glGenBuffers(1, &render_state->vertex_buffer);

        glBindVertexArray(render_state->vertex_array);

        glBindBuffer(GL_ARRAY_BUFFER, render_state->vertex_buffer);
        glBufferData(GL_ARRAY_BUFFER, sizeof(VERTICES), VERTICES,
                     GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                              (void *)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                              (void *)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        render_state->shader =
            newShader("shader/vert_default.glsl", "shader/frag_default.glsl");
}

void render(RenderState *const render_state)
{
        glClearColor(0.0, 0.5, 0.0, 0.7);
        glClear(GL_COLOR_BUFFER_BIT);

        // actual renderpass
        useShader(&render_state->shader);
        glBindVertexArray(render_state->vertex_array);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        SDL_GL_SwapWindow(render_state->window);
}
