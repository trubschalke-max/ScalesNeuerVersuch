#include "sdltypes.h"

Uint32 SDL_GetWindowIDFromEvent(const SDL_Event& event){
    switch(event.type){
        case SDL_WINDOWEVENT:
            return event.window.windowID;
        case SDL_KEYDOWN:
        case SDL_KEYUP:
            return event.key.windowID;
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP:
            return event.button.windowID;
        case SDL_MOUSEMOTION:
            return event.motion.windowID;
        default:
            throw UnsupportedSDLEvent(event); // Invalid or unsupported event type
    }
}
