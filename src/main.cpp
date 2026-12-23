//#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"
#include "Window.hpp"
#include "Graphics.hpp"
#include "ClassicUnhoverableButtonElement.hpp"
#include "Game.hpp"

int main(int argv, char** args)
{//Note to myself: A lot of invalid suggestions shall be treated like IGNORE_THIS.
//Second note to myself: When initializing the round, pass the game objects to the players (and create them)
    ErrorCode error = ErrorCode::OK;
    EventPoller eventPoller;
    RandomNumberGenerator randomNumberGenerator;
    Game game(4, eventPoller, randomNumberGenerator);
    checkForError(game.m_initSDL(), error);
    checkForError(game.m_fullRoundProcess(-1), error); //Rectify this quickly. I want to call the general loop.
    game.m_killGame();
    game.m_killSDL();
    return (int) error;
}