#ifndef TESTGAMEDATAGIVER_H
#define TESTGAMEDATAGIVER_H
#pragma once

#include "Game.hpp"

class TestGameDataGiver
{
private:
    Game& m_game;
public:
    TestGameDataGiver(Game& game);
    ~TestGameDataGiver();

    GameDataGiver& gameDataGiver(){return m_game.m_gameDataGiver;}
    GuessingDataCreator* guessingDataCreator(){return m_game.m_guessingDataCreator.get();}
    std::list<Suggestor::Suggestion>& suggestionQueue(){return m_game.m_suggestionQueue;} //I need to manipulate this for testing.
    NumberGenerator& numberGenerator(){return m_game.m_numberGenerator;}
    RandomWordRetriever& randomWordRetriever(){return m_game.m_randomWordRetriever;}
    EventPoller& eventPoller(){return m_game.m_eventPoller;}
    Graphics::Font* theFont(){return m_game.m_theFont.get();}
    Round* currentRound(){return m_game.m_currentRound.get();}
    const std::vector<std::unique_ptr<Player>>& playerList(){return m_game.m_playerList;}
    const std::map<ObjectData::PlayerID, Player*>& players(){return m_game.m_players;}
    BasicGameObjectHandler* eventHandler(){return m_game.m_eventHandler.get();}
    GameData& gameData(){return m_game.m_gameData;}

};

#endif