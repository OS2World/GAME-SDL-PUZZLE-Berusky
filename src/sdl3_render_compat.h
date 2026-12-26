/* sdl3_render_compat.h - SDL2 style (integer rectangle) renderer calls on SDL3 (public domain). */
#ifndef SDL3_RENDER_COMPAT_H
#define SDL3_RENDER_COMPAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <SDL3/SDL.h>

static SDL_INLINE const SDL_FRect *CompatFRect(const SDL_Rect *r, SDL_FRect *f)
{
    if (!r)
        return NULL;
    f->x = (float)r->x; f->y = (float)r->y; f->w = (float)r->w; f->h = (float)r->h;
    return f;
}

static SDL_INLINE bool CompatRenderCopy(SDL_Renderer *renderer, SDL_Texture *texture,
                                        const SDL_Rect *src, const SDL_Rect *dst)
{
    SDL_FRect s, d;
    return SDL_RenderTexture(renderer, texture, CompatFRect(src, &s), CompatFRect(dst, &d));
}

static SDL_INLINE bool CompatRenderCopyEx(SDL_Renderer *renderer, SDL_Texture *texture,
                                          const SDL_Rect *src, const SDL_Rect *dst, double angle,
                                          const SDL_Point *center, SDL_FlipMode flip)
{
    SDL_FRect s, d;
    SDL_FPoint c;
    if (center) { c.x = (float)center->x; c.y = (float)center->y; }
    return SDL_RenderTextureRotated(renderer, texture, CompatFRect(src, &s), CompatFRect(dst, &d),
                                    angle, center ? &c : NULL, flip);
}

static SDL_INLINE bool CompatRenderFillRect(SDL_Renderer *renderer, const SDL_Rect *r)
{
    SDL_FRect f;
    return SDL_RenderFillRect(renderer, CompatFRect(r, &f));
}

static SDL_INLINE bool CompatRenderRect(SDL_Renderer *renderer, const SDL_Rect *r)
{
    SDL_FRect f;
    return SDL_RenderRect(renderer, CompatFRect(r, &f));
}

/* SDL2 scaled textures with "nearest" unless told otherwise; SDL3 defaults to linear. */
static SDL_INLINE SDL_Renderer *CompatCreateRenderer(SDL_Window *window)
{
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);
    if (renderer)
        SDL_SetDefaultTextureScaleMode(renderer, SDL_SCALEMODE_NEAREST);
    return renderer;
}
#endif
