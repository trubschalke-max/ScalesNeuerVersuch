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
#include "NumberGenerator.hpp"
#include "nlohmann/json_fwd.hpp"

#pragma once

struct NoSuggestionLeft{};

class Game //This class is the main game class. It manages the game state, players, rounds, and interactions with the event poller. It also provides access to the game data through the GameDataGiver class. From e.g. main.cpp, it needs to be initialized with the number of players and an EventPoller instance. The game can then be run through the m_fullRoundProcess() function, which will handle the game loop until the game is finished or a maximum number of rounds is reached. The game finally needs to be killed through the m_killGame() function, which will clean up resources and finalize the game state.
 //The game needs for some kind of logic checker class. 
{
public:
    enum Continuation{CONTINUE, FINISH_ROUND, FINISH_GAME};
    enum class SuggestionHandlingMode{POLL_ON_EMPTY_QUEUE, RETRIEVE_ONLINE, STOP_ON_EMPTY_QUEUE};
    enum class SuggestionLoggingMode{NONE, INTO_HISTORY, LOG};
private:
    std::optional<Suggestor::Suggestion> m_tmpSuggestion; //This holds the current suggestion being processed, if it comes from the suggestion queue. (It is used to temporarily store the suggestion, so it is not deleted too early)
    SuggestionHandlingMode m_suggestionHandlingMode = SuggestionHandlingMode::POLL_ON_EMPTY_QUEUE;
    SuggestionLoggingMode m_suggestionLoggingMode = SuggestionLoggingMode::NONE;
    std::map<ObjectData::PlayerID, PlayerUI::Mode> m_playerUIModes;
    GameDataGiver m_gameDataGiver;
    std::unique_ptr<GuessingDataCreator> m_guessingDataCreator;
    std::list<Suggestor::Suggestion> m_suggestionQueue;
    NumberGenerator& m_numberGenerator;
    RandomWordRetriever m_randomWordRetriever;
    EventPoller& m_eventPoller;

    std::unique_ptr<Graphics::Font> m_theFont;
    std::unique_ptr<Round> m_currentRound;
    std::vector<std::unique_ptr<Player>> m_playerList; //Storing the player objects. They might go into a playermanager class, but that's hypothetical.
    std::map<ObjectData::PlayerID, Player*> m_players; //I could also use the vector directly. But this is easier due to direct access by PlayerID (and not starting an array at 0)
    std::unique_ptr<BasicGameObjectHandler> m_eventHandler;
    GameData m_gameData;
    void m_logSuggestion(const Suggestor::Suggestion& suggestion, ErrorCode error);

    bool m_roundElementsMade = false;
    bool m_isGameFinished(){return false;} // I do not know how that may be implemented. Right now, it will always return false. I could imagine a fixed number of rounds or a win condition being used to determine this.
    void m_init(); //Initializes the game, excluding SDL, TTF, font. players, and event handler. An error code is stored in m_gameData.error if something goes wrong.
    ErrorCode m_initPlayers();
    ErrorCode m_initPlayer(int index);
    ErrorCode m_initPlayerUI(); //Initializes the player UI elements. (Until now, this is only the PlayerStateIndicatingElement)
    std::string m_figureOutPlayerName(ObjectData::PlayerID playerID); //This could theoretically involve opening a dialog to ask the player for their name, or even something crazier with online interactions.
    ErrorCode m_interpretValidationError(ErrorCode error); //The idea is to determine if the handling should equate to the one of IGNORE_THIS, OK, or some other error code.
    OptionalSuggestion m_fetchSuggestionFromQueue(); //This either fetches from the queue or from the event handler. If it's fetched from the queue, it will be removed from the queue.
    auto& m_RoundHistory(){return m_gameData.roundHistory;}
    ErrorCode m_handleValidSuggestion(const Suggestor::Suggestion& suggestion); //This will, for now, merely redirect the suggestion to the event handler, as all currently valid valid suggestions are associated to game objects.
    public:
    ErrorCode m_handleSuggestion(const Suggestor::Suggestion& suggestion); //Handles a suggestion, determining if it is valid and redirecting it accordingly.
    ErrorCode m_initSDL(); //Initializes SDL and TTF and sets up the font. 
    void m_killSDL(); //Cleans up SDL and TTF and releases the font.
    
    
    Game(int numberOfPlayers, EventPoller& eventPoller, NumberGenerator& numberGenerator, std::map<ObjectData::PlayerID, PlayerUI::Mode> playerUIModes = std::map<ObjectData::PlayerID, PlayerUI::Mode>());
    //This function will run the game until the maximum number of rounds is reached or the game is finished. It will return an error code if something goes wrong. If the game is finished, it will return ErrorCode::NOTHING_HAPPENED. If the maximum number of rounds is reached, it will return ErrorCode::OK. It includes the initialization of the round, the playing of the round, and the killing of the round. It will also handle suggestions and events during the round (by redirecting to m_playRound). The maximum number of rounds allowed can (by default) be set to -1 for no limit. The parameter maximumRoundsAllowed shall not be used for restricting the number of rounds in a game, but rather for testing purposes. 
    //Steps: 
    //1. Initialize the round using m_initRound.
    //3. Add round elements using m_addRoundElements.
    //2. Confirm round readiness using m_confirmRoundReadiness.
    //4. Play the round using m_playRound.
    //5. Kill the round using m_killRound.
    //6. Repeat until the maximum number of rounds is reached or the game is finished.
    ErrorCode m_fullRoundProcess(int maximumRoundsAllowed = -1); 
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
    ErrorCode m_addRoundElements(); //Adds the round elements for the current round.
    inline void m_setError(ErrorCode error){m_gameData.error = error;}

    const auto& m_Data(){return m_gameData;}
    const Round::RoundData& m_RoundData() const;
    std::vector<ObjectData::PlayerID> m_playerIDs();

    friend class GameDataGiver;
    friend class TestGameDataGiver;
    friend class ScenarioCreator;
    friend class ScenarioTester;
    friend nlohmann::json to_json(const Game& game); //Returns a json representation of the current game's status, including player points and committed scales.
};

nlohmann::json to_json(const Game& game); //Returns a json representation of the current game's status, including player points and committed scales.

std::string toString(Game::Continuation state);
std::string toString(Game::SuggestionHandlingMode mode);
std::string toString(Game::SuggestionLoggingMode mode);
nlohmann::json to_json(Game::Continuation state);
nlohmann::json to_json(Game::SuggestionHandlingMode mode);
nlohmann::json to_json(Game::SuggestionLoggingMode mode);


#endif