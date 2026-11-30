#ifndef SDLTYPES_H
#define SDLTYPES_H
#include "SDL2/SDL.h"
#include "myExceptions.hpp"

Uint32 SDL_GetWindowIDFromEvent(const SDL_Event& event);//Note that this function throws UnsupportedSDLEvent for unsupported event types. This may include any event type not related to a window, no matter if the SDL_Event is supported by the caller. This is a custom function and safe without SDL being initialized.

#endif