#ifndef GAME_H
#define GAME_H

#include "Window.hpp"
#include "Graphics.hpp"
#include <memory>
#include "ExplainableSet.hpp"
#include "ErrorCode.hpp"
#include "Scale.hpp"
#include "Round.hpp"
#include "Player.hpp"
#include "BasicGameObjectHandler.hpp"
#include "GameData.hpp"
#include "GameDataGiver.hpp"
#include "GuessingDataCreator.hpp"
#include "RandomWordRetriever.hpp"
#include "EventPoller.hpp"

#pragma once

class Game //The game needs for some kind of logic checker class.
{
public:
    enum Continuation{CONTINUE, FINISH_ROUND, FINISH_GAME};
private:
    GameDataGiver m_gameDataGiver;
    std::unique_ptr<GuessingDataCreator> m_guessingDataCreator;
    std::list<std::unique_ptr<Suggestor::Suggestion>> m_suggestionQueue;
    std::unique_ptr<Suggestor::Suggestion> m_tmpSuggestion = nullptr;
    RandomWordRetriever m_randomWordRetriever;
    EventPoller& m_eventPoller;

//std::unique_ptr<Window> m_mainWindow;
    std::unique_ptr<Graphics::Font> m_theFont;
    std::unique_ptr<Round> m_currentRound;
    std::vector<std::unique_ptr<Player>> m_playerList; //Storing the player objects. They might go into a playermanager class, but that's hypothetical.
    std::map<ObjectData::PlayerID, Player*> m_players; //I could also use the vector directly. But this is easier due to direct access by PlayerID (and not starting an array at 0)
    std::unique_ptr<BasicGameObjectHandler> m_eventHandler;
    GameData m_gameData;
    bool m_isGameFinished(){return false;} // I do not know how that may be implemented. Right now, it will always return false. I could imagine a fixed number of rounds or a win condition being used to determine this.
    void m_init(); //Initializes the game, excluding SDL, TTF, font. players, and event handler. An error code is stored in m_gameData.error if something goes wrong.
    ErrorCode m_initPlayers();
    ErrorCode m_initPlayer(int index);
    ErrorCode m_initPlayerUI(); //Initializes the player UI elements. (Until now, this is only the PlayerStateIndicatingElement)
    std::string m_figureOutPlayerName(ObjectData::PlayerID playerID); //This could theoretically involve opening a dialog to ask the player for their name, or even something crazier with online interactions.
    ErrorCode m_interpretValidationError(ErrorCode error); //The idea is to determine if the handling should equate to the one of IGNORE_THIS, OK, or some other error code.
    ErrorCode m_handleValidSuggestion(const Suggestor::Suggestion& suggestion); //This will, for now, merely redirect the suggestion to the event handler, as all currently valid valid suggestions are associated to game objects.
    const Suggestor::Suggestion* m_currentSuggestion(); //This either fetches from the queue or from the event handler.

    auto& m_RoundHistory(){return m_gameData.roundHistory;}
public:
    ErrorCode m_initSDL(); //Initializes SDL and TTF and sets up the font. 
    void m_killSDL(); //Cleans up SDL and TTF and releases the font.


    ErrorCode m_simpleTest();
    Game(int numberOfPlayers, EventPoller& eventPoller);
    virtual ~Game();
    ErrorCode m_initEventHandler();
    ErrorCode m_initRound(); //Only possible if there is no current round. Initializes a new round.
    ErrorCode m_playRound();//This executes an already initialized round.
    ErrorCode m_killRound(); //Kills the current round and moves its data into the round history. Only possible if there is a current round.
    ObjectData::PlayerID m_currentPlayerID(){return (ObjectData::PlayerID)(m_RoundHistory().size() % m_gameData.numberOfPlayers + 1);} //This refers to the current explaining player.
    ErrorCode m_killGame(){std::cout<<"Game killed"<<std::endl; return ErrorCode::OK;} //In a complete implementation, this would handle cleanup and finalization of the game. 
    ErrorCode m_confirmRoundReadiness(); //Confirms the readiness of the current round.
    ScaleSet::ScaleSetDataRecipe m_generateNextScaleSetDataRecipe(); //This generates a scale set data recipe for the upcoming round. In the future, this might be more complex and involve some kind of game state analysis or player performance tracking.
    ExplainableSet::ExplainableSetDataRecipe m_generateNextExplainableSetDataRecipe(); //This generates an explainable set data recipe for the upcoming round.
    ExplainableSet::Topic m_nextExplainableSetTopic(); //Returns the topic for the next explainable set.

    const auto& m_Data(){return m_gameData;}
    const Round::RoundData& m_RoundData() const;
    std::vector<ObjectData::PlayerID> m_playerIDs();

    friend class GameDataGiver;
};

#endif