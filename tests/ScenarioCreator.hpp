#ifndef ScenarioCreator_H
#define ScenarioCreator_H

#pragma once

#include "Game.hpp"
#include "NumberGenerator.hpp"
#include <list>
#include "EventPoller.hpp"

class Game;

class ScenarioCreator
{
public:
    EventPoller t_eventPoller;
    std::unique_ptr<NumberGenerator> t_numberGenerator;
    std::unique_ptr<Game> t_game;
public:
    ScenarioCreator();
    virtual ~ScenarioCreator();
    std::list<Suggestor::Suggestion> t_createSuggestionsForCompletingScales(int min = 1, int max = 3, ObjectData::PlayerID playerID = ObjectData::PlayerID::PLAYER_1);
    std::list<Suggestor::Suggestion> t_createSuggestionsForCommittingScales(int min = 1, int max = 3, ObjectData::PlayerID playerID = ObjectData::PlayerID::PLAYER_1);
    std::list<Suggestor::Suggestion> t_createSuggestionsForGuessing(int countOfWrong, bool guessRightThen, ObjectData::PlayerID explainingPlayer = ObjectData::PlayerID::PLAYER_1);
    std::list<Suggestor::Suggestion> t_createSuggestionsForFullRadicalityScale(ObjectData::ScaleData scaleData); //Gives a suggestion for full radicality based on the provided scale data and another one for an explainable set.
    std::list<Suggestor::Suggestion> t_createSuggestionsForFullRadicalityExplainableSet(int wrongGuesses, int rightGuesses, int howManyWords, int howManyCorrectWords); //This will be a one item list. If multiple right guesses have been made, the behavior would be interesting to observe (it should not happen).
};

#endif