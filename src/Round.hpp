#ifndef ROUND_H
#define ROUND_H
#pragma once

#include "ExplainableSet.hpp"
#include "Scale.hpp"
#include "ObjectData.hpp"
#include <memory>
#include <vector>
#include <iostream>
#include "GameObjectFactory.hpp"
#include <list>
#include "ScaleSet.hpp"
#include "RoundSuggestionValidator.hpp"
#include "nlohmann/json_fwd.hpp"

class Player;
class GuessingDataCreator;

class Json;

class Round
{
    using Explainable = ObjectData::Explainable;
    using PlayerID = ObjectData::PlayerID;
    using ScaleData = ObjectData::ScaleData;
    using ScaleValue = ObjectData::ScaleValue;
    using WordState = ObjectData::WordState;
    using Recipe = GameObjectFactory::Recipe;
    using GameObjectType = ObjectData::GameObjectType;
public:
    typedef std::map<PlayerID, std::vector<Recipe>> RecipeListing;
    struct RoundData{//Fields: roundNumber, explainingPlayer, guessingPlayer, explainableSet, scaleSet, guessesAllowed, players
        enum PlayerIndex{EXPLAINING_PLAYER = 0, FIRST_GUESSING_PLAYER = 1, INVALID_PLAYER_INDEX = -1};
        enum Number{INVALID_ROUND_NUMBER = -1};
        short int roundNumber = INVALID_ROUND_NUMBER;
        PlayerID explainingPlayer = PlayerID::DUMMY_PLAYER;
        PlayerID guessingPlayer = PlayerID::DUMMY_PLAYER;
        std::unique_ptr<ExplainableSet> explainableSet = nullptr; //Neatly, when these go into history, all the selected explainables and scale values are preserved.
        std::unique_ptr<ScaleSet> scaleSet;
        int guessesAllowed = 12; //This is a magic number right now. I don't really have a proper rationale for it yet.
        int m_numberOfGuessesMade() const; //This function returns the number of guesses made so far.
        bool m_isCorrectlyGuessed() const; //This function returns true if the correct value has been guessed, false otherwise.
        RoundData(RoundData&&) = default;
        RoundData() = default;
        std::vector<PlayerID> players;
        std::map<PlayerID, int> m_determinePoints(bool guesserHasGuessedAlready = true) const; //This function returns the points each player earned.
        bool m_areAllScalesCommitted() const;
        PlayerIndex m_indexOfPlayer(PlayerID player) const; //This function returns the index of the given player in the round, or INVALID_PLAYER_INDEX if the player is not part of the round.
        const std::vector<Scale*>& m_getRawScales() const { return scaleSet->m_getRawScales(); }
    };
private:
    RoundSuggestionValidator m_suggestionValidator;
    std::unique_ptr<RoundData> m_roundData;
    std::list<Suggestor::Suggestion> m_suggestionsLeftToHandle; //This is a queue. Suggestions will be handled in the order they are received.
    unsigned short int m_scalesCount; //Depending on how I will make the rules, this might be wildly oversimplified. It is only relevant until the scales are actually created.
    unsigned short int m_explainablesCount; //Depending on how I will make the rules, this might be wildly oversimplified. It is only relevant until the explainable set is actually created.
    unsigned short int m_scaleMaxValue; //The size of each scale, relevant until the scales are actually created. Note that scale.maxValue - scale.minValue should equal m_scaleMaxValue-1.
    unsigned short int m_generateCorrectExplainableValue();
    PlayerID m_firstGuessingPlayer() const;
    bool m_shallUpdateGuessingPlayer() const;
    ErrorCode m_updateGuessingPlayer();
    PlayerID m_firstPlayerAfter(PlayerID player, PlayerID excludingPlayer = PlayerID::PLAYER_NONE) const;
    ErrorCode m_createRoundElementRecipes(RecipeListing& recipes);
    ErrorCode m_createRoundElementRecipesForPlayer(PlayerID player, std::vector<Recipe>& recipes);//Creates the round element recipes specifically for the given player. ScaleElements go before ExplainableSetElements.
    ErrorCode m_addScaleElementRecipeForPlayer(PlayerID player, Scale* scale, std::vector<Recipe>& recipes);
    ErrorCode m_addExplainableSetElementRecipeForPlayer(PlayerID player, ExplainableSet* explainableSet, std::vector<Recipe>& recipes);
    ErrorCode m_sanityCheck(); //Performs a basic sanity check on the round's data.
    ErrorCode m_reactToWordSelection(const Suggestor::Suggestion& suggestion); //This function will react specifically to word selection suggestions, updating the round's state accordingly.
    ErrorCode m_reactToScaleModification(const Suggestor::Suggestion& suggestion); //This function will react specifically to scale modification suggestions. With the rules currently intended, nothing will happen.

public:
    Round(int nr, PlayerID explainingPlayer, const std::vector<PlayerID>& players, unsigned short int scalesCount, unsigned short int explainablesCount, unsigned short int scaleMaxValue = (int) ScaleValue::SCALE_CANONICAL_END); //The scaleSize parameter 
    ~Round();
    const RoundData& m_RoundData() { return *m_roundData; } 
    ErrorCode m_initGuessingData(GuessingDataCreator* guessingDataCreator); // This creates the explainable set and scales for the round. It does NOT create the players' game objects.
    ErrorCode m_validate(const Suggestor::Suggestion&); //If the suggestion is valid, returns ErrorCode::OK, if it means nothing, it returns ErrorCode::IGNORE_THIS, otherwise returns an appropriate error code. This goes by redirecting to the specific validation functions for scale selection, word selection, scale data, and explainable set.
    bool m_isRoundFinished(); // I guess that this will return true on the correct explainable being selected. Right now, it will always return false.
    ErrorCode m_confirmReadiness(); //This function confirms the readiness of all scales and explainable sets associated with the round - in theory. In practice, I will merely set the readiness flags of the scales to true.
    ErrorCode m_reactToSuggestion(const Suggestor::Suggestion& suggestion, ErrorCode handlingResult = ErrorCode::OK); //This function will react to a suggestion, updating the round's state accordingly. The acceptable handlingResult values are ErrorCode::OK and ErrorCode::NOTHING_HAPPENED. I don't know if, in the future, there might be MERELY_VISUAL_IMPLICATIONS as well.
    ErrorCode m_shutdown(std::map<ObjectData::PlayerID, Player*>* m_players, std::unique_ptr<RoundData>& dumpData); //This function will clean up the current round, moving its data into the round history and resetting the current round pointer. It needs the actual players to properly reset the round. The dumpData parameter is used to store the round's data before resetting the member variable.

    friend nlohmann::json to_json(const Round& round); //Returns a string representation of the current round's status, including player points and committed scales.

    friend class Game; //The game needs to std::move RoundData into the round history.

};

nlohmann::json to_json(const Round::RoundData& round);
nlohmann::json to_json(const Round& round);

#endif