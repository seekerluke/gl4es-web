#include "GL/gl.h"
#include "gl4esinit.h"

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

static SDL_Window *window = NULL;
static SDL_GLContext ctx = NULL;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
  // Initialise SDL3 and create a window and context before anything else

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  window = SDL_CreateWindow("gl4es-web", 640, 480, SDL_WINDOW_OPENGL);
  if (!window) {
    SDL_Log("Couldn't create window: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  ctx = SDL_GL_CreateContext(window);
  if (!ctx) {
    SDL_Log("Couldn't create GL context: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  // On some platforms you need to call this function from gl4esinit.h before
  // any GL calls. This is true for Emscripten.
  initialize_gl4es();

  // Set up rendering state with OpenGL 1 calls.
  // You must use gl4es headers specifically. Every GL call is a macro, not a
  // function. Using SDL_opengl.h will lead to undefined symbols.
  glClearColor(0.1, 0.1, 0.1, 1);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, 640, 480, 0, 1, -1);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
  // This event isn't needed on Emscripten.
  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
  // Clear the screen.
  glClear(GL_COLOR_BUFFER_BIT);

  // Start a new vertex batch, draw the classic RGB triangle.
  glBegin(GL_TRIANGLES);
  glColor3f(1, 0, 0);
  glVertex3f(0, 0, 0);
  glColor3f(0, 1, 0);
  glVertex3f(0, 480, 0);
  glColor3f(0, 0, 1);
  glVertex3f(640, 0, 0);
  glEnd();

  // You must call glFlush when using gl4es on Emscripten and possibly other
  // targets. Swapping the buffers doesn't automatically call glFlush like in
  // regular desktop GL.
  glFlush();

  // Swap buffers to show the rendered contents on the screen.
  SDL_GL_SwapWindow(window);
  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
  SDL_GL_DestroyContext(ctx);
}
