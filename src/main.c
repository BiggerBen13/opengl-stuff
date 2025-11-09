#include <assert.h>
#include <stdbool.h>

#include "glad/glad.h"
#include <SDL3/SDL.h>

#include "render.h"

struct State {
        SDL_Window *window;
        SDL_GLContext context;
        RenderState render_state;
        bool should_quit;
};

bool initState(struct State *const state);
void ResizeWindow(struct State *const state,
                  const SDL_WindowEvent *const window_event);
void processEvent(struct State *const state, const SDL_Event *const event);
void update(struct State *const state);
void quit(struct State const *state);

int main(int argc, char *argv[argc + 1])
{
        int return_code = 0;
        struct State state = {0};
        if (!initState(&state)) {
                return_code = 1;
                goto exit;
        }

        while (!state.should_quit) {
                render(&state.render_state);
                update(&state);
        }
exit:
        quit(&state);
        return return_code;
}

/**
 * Returns `false` if initialization fails
 */
bool initState(struct State *const state)
{
        int window_width = 720;
        int window_height = 480;
        bool init_success = true;
        state->should_quit = false;

        SDL_Init(SDL_INIT_VIDEO);

        if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                                 SDL_GL_CONTEXT_PROFILE_CORE)) {
                SDL_Log("Failed to set profile to core: %s", SDL_GetError());
                init_success = false;
                goto exit;
        }

        state->window = SDL_CreateWindow(
            "WINDOW", 720, 480,
            SDL_WINDOW_OPENGL | SDL_WINDOW_TRANSPARENT | SDL_WINDOW_RESIZABLE);

        if (state->window == NULL) {
                SDL_Log("SDL_Window creation failed: %s", SDL_GetError());
                init_success = false;
                goto exit;
        }

        state->context = SDL_GL_CreateContext(state->window);

        if (state->context == NULL) {
                SDL_Log("SDL_Context creation failed: %s", SDL_GetError());
                init_success = false;
                goto exit;
        }

        if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
                SDL_Log("Failed to initialize GLAD!");
                init_success = false;
                goto exit;
        }

        SDL_GetWindowSize(state->window, &window_width, &window_height);

        glViewport(0, 0, window_width, window_height);

        initRenderState(&state->render_state, state->window);

exit:
        return init_success;
}

/**
 * resizes the window
 */
void ResizeWindow(struct State *const state,
                  const SDL_WindowEvent *const window_event)
{
        assert(window_event->type == SDL_EVENT_WINDOW_RESIZED);
        glViewport(0, 0, window_event->data1, window_event->data2);
}

/**
 * runs world updates
 */
void update(struct State *const state)
{
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
                processEvent(state, &event);
        }
}

/**
 * processes SDLEvents
 */
inline void processEvent(struct State *const state,
                         const SDL_Event *const event)
{
        switch (event->type) {
        case SDL_EVENT_QUIT:
                state->should_quit = true;
                break;
        case SDL_EVENT_WINDOW_RESIZED:
                ResizeWindow(state, &event->window);
                break;
        }
}

/**
 * do cleanup and quit
 */
void quit(struct State const *state)
{
        SDL_GL_DestroyContext(state->context);
        SDL_DestroyWindow(state->window);
        SDL_Quit();
}
