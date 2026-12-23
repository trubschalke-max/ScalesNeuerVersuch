#ifndef SDLTYPES_H
#define SDLTYPES_H
#include "SDL2/SDL.h"
#include "myExceptions.hpp"

Uint32 SDL_GetWindowIDFromEvent(const SDL_Event& event);//Note that this function throws UnsupportedSDLEvent for unsupported event types. This may include any event type not related to a window, no matter if the SDL_Event is supported by the caller. This is a custom function and safe without SDL being initialized.


#pragma once
#include <type_traits>

template<typename T, std::enable_if_t<std::is_enum_v<T>, int> = 0>
constexpr T operator&(T a, T b)
{
    using U = std::underlying_type_t<T>;
    return static_cast<T>(
        static_cast<U>(a) & static_cast<U>(b)
    );
}

template<typename T, std::enable_if_t<std::is_enum_v<T>, int> = 0>
constexpr T operator|(T a, T b)
{
    using U = std::underlying_type_t<T>;
    return static_cast<T>(
        static_cast<U>(a) | static_cast<U>(b)
    );
}

template<typename T, std::enable_if_t<std::is_enum_v<T>, int> = 0>
constexpr T operator~(T a)
{
    using U = std::underlying_type_t<T>;
    a = static_cast<T>(
        ~static_cast<U>(a)
    );
    return a;
}

template<typename T, std::enable_if_t<std::is_enum_v<T>, int> = 0>
constexpr bool containsFlags(T a, T b)
{
    return (a & b) == b;
}

#endif