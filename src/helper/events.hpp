#pragma once
#include <SDL3/SDL.h>
struct Events {
    SDL_Event displayEvent;
    SDL_Event submitEvent;
    SDL_Event cancelEvent;
};

#include <atltypes.h>

#define WM_SUBMIT (WM_USER + 100)