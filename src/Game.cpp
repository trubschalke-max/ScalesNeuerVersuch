#include "Game.hpp"
#include "SDL2/SDL.h"
#include "Window.hpp"
#include "Graphics.hpp"
#include <iostream>
#include<memory>
#include "ClassicUnhoverableButtonElement.hpp"
#include "ScaleElement.hpp"
#include "BasicGameObjectHandler.hpp"
#include "ExplainableSetElement.hpp"
#include <numeric>
#include "CompositeDrawing.hpp"
#include "GameObjectFactory.hpp"

using ObjectData::ScaleValue;
using ErrorHandling::checkForErrorStandardHierarchy;
using ObjectData::PlayerID;

Game::Game(int numberOfPlayers, EventPoller& eventPoller, NumberGenerator& numberGenerator, std::map<ObjectData::PlayerID, PlayerUI::Mode> playerUIModes): m_gameDataGiver(*this), m_eventPoller(eventPoller), m_numberGenerator(numberGenerator), m_randomWordRetriever(numberGenerator), m_playerUIModes(playerUIModes)
{
    if(playerUIModes.empty())
        for(int i = 0; i < numberOfPlayers; ++i)
            m_playerUIModes[static_cast<ObjectData::PlayerID>(i + 1)] = PlayerUI::Mode::DEFAULT;
    m_gameData.numberOfPlayers = numberOfPlayers;
    m_init();
}

Game::~Game()
{

}

std::string toString(Game::Continuation c){
    switch(c){
        case Game::Continuation::CONTINUE: return "CONTINUE";
        case Game::Continuation::FINISH_GAME: return "FINISH_GAME";
        case Game::Continuation::FINISH_ROUND: return "FINISH_ROUND";
    }
    return "UNKNOWN_CONTINUATION: "+std::to_string((int)c);
}

std::string toString(Game::SuggestionHandlingMode shm){
    switch(shm){
        case Game::SuggestionHandlingMode::POLL_ON_EMPTY_QUEUE: return "POLL_ON_EMPTY_QUEUE";
        case Game::SuggestionHandlingMode::RETRIEVE_ONLINE: return "RETRIEVE_ONLINE";
        case Game::SuggestionHandlingMode::STOP_ON_EMPTY_QUEUE: return "STOP_ON_EMPTY_QUEUE";
    }
    return "UNKNOWN_SUGGESTION_HANDLING_MODE: "+std::to_string((int)shm);
}

std::string toString(Game::SuggestionLoggingMode mode){
    switch(mode){
        case Game::SuggestionLoggingMode::NONE: return "NONE";
        case Game::SuggestionLoggingMode::INTO_HISTORY: return "INTO_HISTORY";
        case Game::SuggestionLoggingMode::LOG: return "LOG";
    }
    return "UNKNOWN_SUGGESTION_LOGGING_MODE: "+std::to_string((int)mode);
}

void Game::m_killSDL()
{
    m_theFont.reset(0);
    TTF_Quit();
    SDL_Quit();
}

void Game::m_init(){
    checkForError(m_initPlayers(), m_gameData.error);
    if(m_gameData.error != ErrorCode::OK){
        std::cout<<"Init players fail: "<<toString(m_gameData.error)<<std::endl;
    }
    checkForError(m_initEventHandler(), m_gameData.error);
    if(m_gameData.error != ErrorCode::OK){
        std::cout<<"Init event handler fail: "<<toString(m_gameData.error)<<std::endl;
    }
    checkForError(m_initPlayerUI(), m_gameData.error);
    if(m_gameData.error != ErrorCode::OK){
        std::cout<<"Init player UI fail: "<<toString(m_gameData.error)<<std::endl;
    }
    m_guessingDataCreator = std::make_unique<GuessingDataCreator>(&m_randomWordRetriever);
    //Create the standard recipes for the guessing data creator.
    checkForError(m_randomWordRetriever.m_open("WordPools/words.json"), m_gameData.error);//This is temporary, replace with actual logic 
}

ErrorCode Game::m_fullRoundProcess(int maximumRoundsAllowed){
    try{
    ErrorCode error = ErrorCode::OK;
    for(int round = 0; maximumRoundsAllowed == -1 || round < maximumRoundsAllowed; ++round){
        if(!m_currentRound){
            checkForError(m_initRound(), m_gameData.error);
        }
        if(!m_roundElementsMade)
            checkForError(m_addRoundElements(), m_gameData.error);
        if(m_gameData.error != ErrorCode::OK){
            std::cout<<"Add round elements fail: "<<toString(m_gameData.error)<<std::endl;
            break;
        }
        checkForError(m_currentRound->m_confirmReadiness(), m_gameData.error);
        if(m_gameData.error != ErrorCode::OK){
            std::cout<<"Confirm readiness fail: "<<toString(m_gameData.error)<<std::endl;
            break;
        }
        checkForError(m_playRound(), m_gameData.error);
        if(m_gameData.error != ErrorCode::OK){
            std::cout<<"Play round fail: "<<toString(m_gameData.error)<<std::endl;
            break;
        }
        checkForError(m_killRound(), m_gameData.error);
        if(m_gameData.error != ErrorCode::OK){
            std::cout<<"Kill round fail: "<<toString(m_gameData.error)<<std::endl;
            break;
        }
    }
        return m_gameData.error;
    }
    catch(SDLQuitException& e){
        return e.m_error;
    }
}

ErrorCode Game::m_playRound(){
try{
    if(!m_currentRound){
        return ErrorCode::NO_CURRENT_ROUND;
    }
    ErrorCode error = ErrorCode::OK;
    Continuation finished = CONTINUE;
    if(!m_eventHandler)
        return ErrorCode::EVENT_HANDLER_NULL;
     while(finished == CONTINUE){
        std::optional<Suggestor::Suggestion> sugg = m_fetchSuggestionFromQueue();
        checkForErrorStandardHierarchy(m_gameData.error, error);
        if(!sugg){//No suggestion made. This should normally not happen.
            throw std::logic_error("No suggestion made by m_fetchSuggestionFromQueue()");
        }
        checkForError(m_handleSuggestion(*sugg), error);
        m_logSuggestion(*sugg, error);
        if(error == ErrorCode::IGNORE_THIS){
            error = ErrorCode::OK;
            continue;
        }
        if(error == ErrorCode::NOTHING_HAPPENED){
            error = ErrorCode::OK;
            continue;
        }
        if(error != ErrorCode::OK)
            throw std::runtime_error("Unhandled validation error: " + toString(error));

        if(m_currentRound->m_isRoundFinished()){
            finished = FINISH_ROUND;
        }
        if(m_isGameFinished()){
            finished = FINISH_GAME;
        }
    }
    if(finished == FINISH_GAME){
        m_gameData.lastRoundReached = true;
    }
    return ErrorCode::OK;
}
catch(NoSuggestionLeft& e){
    return ErrorCode::NO_SUGGESTION_LEFT;
}
catch(SDLQuitException& e){
    return e.m_error;
}
}

ErrorCode Game::m_initRound(){
    m_roundElementsMade = false;
    ErrorCode error = ErrorCode::OK;
    if(m_currentRound){
        return ErrorCode::OLD_ROUND_NOT_KILLED;
    }
    std::unique_ptr<ScaleSet::ScaleSetDataRecipe> scaleSetDataRecipe = std::make_unique<ScaleSet::ScaleSetDataRecipe>(std::move(m_generateNextScaleSetDataRecipe()));
    std::unique_ptr<ExplainableSet::ExplainableSetDataRecipe> explainableSetDataRecipe = std::make_unique<ExplainableSet::ExplainableSetDataRecipe>(std::move(m_generateNextExplainableSetDataRecipe()));
    m_guessingDataCreator->m_setStandardScaleSetDataRecipe(std::move(scaleSetDataRecipe));
    m_guessingDataCreator->m_setStandardExplainableSetDataRecipe(std::move(explainableSetDataRecipe));

    auto playerIDs = m_playerIDs();
    m_currentRound = std::make_unique<Round>(m_gameData.roundHistory.size() + 1, m_currentPlayerID(), playerIDs, 3, 24);
    for(auto& player: m_playerList){
        checkForError(player->m_prepareForNewRound(), error);
    }
    checkForError(m_currentRound->m_initGuessingData(m_guessingDataCreator.get()), error);
    checkForError(m_eventHandler->m_updateDisplaying(), error);
    return error;
}

ErrorCode Game::m_killRound(){
    ErrorCode error = ErrorCode::OK;
    if(!m_currentRound){
        return ErrorCode::NO_CURRENT_ROUND;
    }
    std::unique_ptr<Round::RoundData> dumpData;
    checkForError(m_currentRound->m_shutdown(&m_players, dumpData), error); 
    m_gameData.roundHistory.push_back(std::move(dumpData));
    while(!m_currentRound->m_suggestionsLeftToHandle.empty()){
        m_suggestionQueue.push_back(std::move(m_currentRound->m_suggestionsLeftToHandle.back()));
        m_currentRound->m_suggestionsLeftToHandle.pop_back();
    }
    m_currentRound.reset();
    m_eventHandler->m_updateDisplaying();
    //The round's suggestions will be migrated to the game's suggestion queue

    return ErrorCode::OK;
}


ErrorCode Game::m_initEventHandler(){
    if(m_eventHandler){
        return ErrorCode::EVENT_HANDLER_ALREADY_INITIALIZED;
    }
    CompositeDrawing* drawing = new CompositeDrawing();
    for(auto& player: m_playerList){
        drawing->m_add(player->m_Drawing(), (int) player->m_Data().playerID);
    }
    m_eventHandler = std::make_unique<BasicGameObjectHandler>(drawing, &m_eventPoller);
    return ErrorCode::OK;
}

ErrorCode Game::m_initPlayers(){
    if(!m_playerList.empty()){
        return ErrorCode::PLAYERS_ALREADY_INITIALIZED;
    }
    ErrorCode error = ErrorCode::OK;
    for(int i = 1; i <= m_gameData.numberOfPlayers; ++i){//Create one player at a time
        checkForError(m_initPlayer(i), error);
    }
    return error;
}

ErrorCode Game::m_initPlayer(int index){//Note that a player (at least for now) does not get any permanent game objects. Game objects come with the rounds.
    if(index <= 0 || index > m_gameData.numberOfPlayers){
        return ErrorCode::INVALID_PLAYER_INDEX;
    }
    auto player = std::make_unique<Player>(static_cast<PlayerID> (index), m_figureOutPlayerName(static_cast<ObjectData::PlayerID>(index)), m_playerUIModes[static_cast<ObjectData::PlayerID>(index)]); 
    m_players[player->m_Data().playerID] = player.get();
    m_playerList.push_back(std::move(player));
    return ErrorCode::OK;
}

std::string Game::m_figureOutPlayerName(ObjectData::PlayerID playerID){
    std::string base = "Player ";
    base += std::to_string(static_cast<int>(playerID));
    return base;
}

std::vector<ObjectData::PlayerID> Game::m_playerIDs(){
    std::vector<ObjectData::PlayerID> ids;
    for(auto& player: m_playerList){
        ids.push_back(player->m_Data().playerID);
    }
    return ids;
}

ErrorCode Game::m_interpretValidationError(ErrorCode error){
    switch(error){
        case ErrorCode::IGNORE_THIS: //how would this even happen?
            throw std::logic_error("Encountered IGNORE_THIS error code unexpectedly.");
        case ErrorCode::ALREADY_COMMITTED:
        case ErrorCode::INVALID_PLAYER_FOR_SCALE:
        case ErrorCode::INVALID_PLAYER_FOR_SELECTED_WORD:
        case ErrorCode::SCALES_NOT_COMMITTED:
        case ErrorCode::INVALID_SCALE_SELECTION:
        case ErrorCode::UNKNOWN_SCALE_ID:
            return ErrorCode::IGNORE_THIS;
        case ErrorCode::OK:
            return ErrorCode::OK;
        case ErrorCode::WEIRD_SCALE_DATA:
        case ErrorCode::BUTTON_ELEMENT_PRESENT:
        case ErrorCode::INVALID_SELECTED_WORD:
        case ErrorCode::INVALID_PLAYER_ID:
            return error;
        default:
            return error;
    }
}

ErrorCode Game::m_confirmRoundReadiness(){
    if(!m_currentRound){
        return ErrorCode::NO_CURRENT_ROUND;
    }
    ErrorCode error = m_currentRound->m_confirmReadiness();
    checkForError(error, m_gameData.error);
    return error;
}

ErrorCode Game::m_handleValidSuggestion(const Suggestor::Suggestion& suggestion){//Quick fix: Have all game objects update their displaying. This is somewhat ugly given that many did so earlier, but it should at least work.
    if(!m_currentRound){
        return ErrorCode::NO_CURRENT_ROUND;
    }
    ErrorCode error = m_eventHandler->m_handleValidSuggestion(suggestion);
    if(error == ErrorCode::NOTHING_HAPPENED){
        return error;
    }
    if(error == ErrorCode::MERELY_VISUAL_IMPLICATIONS){
        error = ErrorCode::OK;
    }
    checkForErrorStandardHierarchy(error, m_gameData.error);
    checkForErrorStandardHierarchy(m_currentRound->m_reactToSuggestion(suggestion, error), m_gameData.error); 
    ErrorCode updateError = m_eventHandler->m_updateDisplaying();
    return error;
}

OptionalSuggestion Game::m_fetchSuggestionFromQueue(){
    //Reset the current suggestion before entering the event loop.
    if(!m_suggestionQueue.empty()){
        m_tmpSuggestion = std::move(m_suggestionQueue.back());
        m_suggestionQueue.pop_back();
        return m_tmpSuggestion;
    }
    //The round's suggestions need to be checked for too. Right now, suggestions don't have  priority. Maybe they should.
    if(m_currentRound){
        auto& roundSuggestions = m_currentRound->m_suggestionsLeftToHandle;
        if(!roundSuggestions.empty()){
            OptionalSuggestion sugg = roundSuggestions.back();
            roundSuggestions.pop_back();
            return sugg;
        }
    }

    switch(m_suggestionHandlingMode){
        case SuggestionHandlingMode::STOP_ON_EMPTY_QUEUE:
            throw NoSuggestionLeft{};
        case SuggestionHandlingMode::POLL_ON_EMPTY_QUEUE:
            // In POLL_ON_EMPTY_QUEUE mode, we continue with the function
            break;
    }

    ErrorCode resetError = m_eventHandler->m_resetSuggestion();
    if(resetError != ErrorCode::OK && resetError != ErrorCode::NOTHING_HAPPENED){// I'm not sure if, other than for the first iteration, NOTHING_HAPPENED should occur though.
        checkForErrorStandardHierarchy(resetError, m_gameData.error);
    }
    checkForErrorStandardHierarchy(m_eventHandler->m_eventLoop(), m_gameData.error);
    return m_eventHandler->m_retrieveSuggestion();
}

ErrorCode Game::m_initPlayerUI(){
    for(auto& player : m_playerList){
        if(player){
            GameObjectFactory::Recipe recipe;
            recipe.handlingMode = GameObject::HandlingMode::DISPLAY_AND_APPLY;
            recipe.longevity = GameObject::Longevity::PERMANENT;
            recipe.gameDataGiver = &m_gameDataGiver;
            recipe.player = player.get();
            recipe.type = GameObjectFactory::GameObjectType::PLAYER_STATE_INDICATING_ELEMENT;
            player->m_addRecipe(&recipe);
        }
    }
    return ErrorCode::OK;
}

const Round::RoundData& Game::m_RoundData() const{
    if(!m_currentRound)
        throw std::runtime_error("No current round available!");
    return m_currentRound->m_RoundData();
}

ScaleSet::ScaleSetDataRecipe Game::m_generateNextScaleSetDataRecipe(){
    ScaleSet::ScaleSetDataRecipe recipe;
    std::map<ScaleSet::ScaleType, int> typeCounts;
    typeCounts[ScaleSet::ScaleType::OPPOSITE] = 2;
    typeCounts[ScaleSet::ScaleType::RANDOM_PAIR] = 1;
    recipe = ScaleSet::ScaleSetDataRecipe(typeCounts);
    return recipe;
}

ExplainableSet::ExplainableSetDataRecipe Game::m_generateNextExplainableSetDataRecipe(){
    ExplainableSet::ExplainableSetDataRecipe recipe;
    recipe.topic = m_nextExplainableSetTopic();
    recipe.wordCount = 24;
    recipe.correctCount = 1;
    return recipe;
}

ExplainableSet::Topic Game::m_nextExplainableSetTopic(){//Right now, this always returns PEOPLE. In the future, this could involve more complex logic to determine the next topic. Or at the beginning of the game, it could be based on player preferences. 
    return ExplainableSet::Topic::PEOPLE;
}

ErrorCode Game::m_initSDL(){
    ErrorCode error = ErrorCode::OK;
    int initCode = SDL_Init(SDL_INIT_EVERYTHING);
    if(initCode!=0){
        std::cout<<"Init fail: "<<SDL_GetError()<<std::endl;
    }
    initCode = TTF_Init();
    if(initCode!=0){
        std::cout<<"TTF_Init fail: "<<SDL_GetError()<<std::endl;
    }    
    checkForError(initCode, error);
    const std::string windowName = "Test";
    const std::string fontFilename = {"build/Fonts/FT88-Regular.ttf"};
    m_theFont = std::make_unique<Graphics::Font>(fontFilename);
    Graphics::theFont = m_theFont.get();
    return error;
}

ErrorCode Game::m_addRoundElements(){
    ErrorCode error = ErrorCode::OK;
    std::map<PlayerID, std::vector<GameObjectFactory::Recipe>> recipeContainer;
    checkForError(m_currentRound->m_createRoundElementRecipes(recipeContainer), m_gameData.error);
    for(auto& pair : recipeContainer){
        for(auto& recipe : pair.second){
            auto player = m_players.at(pair.first);
            checkForError(player->m_addRecipe(&recipe), m_gameData.error);
            //Confirm readiness of scales and explainable sets associated with the recipe.
        }
    }
    if(error == ErrorCode::OK)
        m_roundElementsMade = true;
    return error;
}

ErrorCode Game::m_handleSuggestion(const Suggestor::Suggestion& suggestion){
    ErrorCode validationRaw = m_currentRound->m_validate(suggestion);
    ErrorCode validation = m_interpretValidationError(validationRaw);
    if(validation == ErrorCode::OK){
        return m_handleValidSuggestion(suggestion);
    } else if(validation == ErrorCode::IGNORE_THIS){
        return ErrorCode::IGNORE_THIS;
    } else {
        throw std::runtime_error("Unhandled validation error: " + toString(validation));
    }
}

void Game::m_logSuggestion(const Suggestor::Suggestion& suggestion, ErrorCode error){
    switch(m_suggestionLoggingMode){
        case SuggestionLoggingMode::NONE:
            break;
        case SuggestionLoggingMode::INTO_HISTORY:
            // Add the suggestion to the history (assuming m_gameData has a history container)
            m_gameData.suggestionHistory.emplace_back(suggestion, error);
            break;
        case SuggestionLoggingMode::LOG:
            std::cout << "Suggestion: " << toString(suggestion) << ", Error: " << toString(error) << std::endl;
            break;
        default:
            throw std::runtime_error("Unhandled suggestion logging mode: " + std::to_string(static_cast<int>(m_suggestionLoggingMode)));
        }
}