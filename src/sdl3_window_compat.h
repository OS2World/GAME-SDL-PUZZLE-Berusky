/* sdl3_window_compat.h - open a centred window (public domain).
 * Plain SDL_CreateWindow() has no position, which on OS/2 can leave the title bar
 * off the screen; the position has to go through window properties. */
#ifndef SDL3_WINDOW_COMPAT_H
#define SDL3_WINDOW_COMPAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <SDL3/SDL.h>

static SDL_INLINE SDL_Window *CompatCreateWindow(const char *title, int w, int h, int fullscreen, SDL_WindowFlags flags)
{
    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_Window *window;

    SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, title);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, SDL_WINDOWPOS_CENTERED);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, SDL_WINDOWPOS_CENTERED);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, w);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, h);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER,
                          (Sint64)(flags | (fullscreen ? SDL_WINDOW_FULLSCREEN : 0)));
    window = SDL_CreateWindowWithProperties(props);
    SDL_DestroyProperties(props);
    return window;
}
#endif
