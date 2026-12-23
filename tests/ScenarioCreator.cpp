#include "ScenarioCreator.hpp"
#include "Game.hpp"
#include "ObjectData.hpp"

using ObjectData::Explainable;

ScenarioCreator::ScenarioCreator() 
{
    std::vector<int> predefinedNumbers; 
    predefinedNumbers.resize(100, 0);
   t_numberGenerator = std::make_unique<NonRandomNumberGenerator>(predefinedNumbers);
   std::map<ObjectData::PlayerID, PlayerUI::Mode> playerUIModes = { {ObjectData::PlayerID::PLAYER_1, PlayerUI::Mode::NONE}, {ObjectData::PlayerID::PLAYER_2, PlayerUI::Mode::NONE}, {ObjectData::PlayerID::PLAYER_3, PlayerUI::Mode::NONE}, {ObjectData::PlayerID::PLAYER_4, PlayerUI::Mode::NONE}};
   t_game = std::make_unique<Game>(4, t_eventPoller, *t_numberGenerator, playerUIModes);
   t_game->m_suggestionHandlingMode = Game::SuggestionHandlingMode::STOP_ON_EMPTY_QUEUE;
}

ScenarioCreator::~ScenarioCreator()
{
    t_game->m_killGame();
}

std::list<Suggestor::Suggestion> ScenarioCreator::t_createSuggestionsForCompletingScales(int min, int max, ObjectData::PlayerID playerID){
     std::list<Suggestor::Suggestion> suggestions;
    std::vector<ObjectData::ScaleValue> svalues;
for(int i = min; i <= max; ++i){
    auto scaleValue = ObjectData::ScaleValue(ObjectData::ScaleValue::SCALE_1);
    svalues.push_back(scaleValue);
}
    int suggestionIndex = min;
    for(const auto& suggestion : svalues){
        suggestions.emplace_front(Suggestor::Suggestion::None());
        suggestions.front().scaleSelection.emplace(suggestion);
        suggestions.front().applicability =(Suggestor::Suggestion::ApplicabilityType::ONCE);
        suggestions.front().radicality =Suggestor::Suggestion::Radicality::PARTIAL_CHANGE_ONLY;
        suggestions.front().playerID = playerID;
        suggestions.front().scaleSelection->scaleID = static_cast<ObjectData::ScaleID>(suggestionIndex++);
    }
    return suggestions;
}

std::list<Suggestor::Suggestion> ScenarioCreator::t_createSuggestionsForCommittingScales(int min, int max, ObjectData::PlayerID playerID){
    std::list<Suggestor::Suggestion> suggestions;
    int suggestionIndex = min;
for(; suggestionIndex <= max; ++suggestionIndex){
    suggestions.emplace_front(Suggestor::Suggestion::None());
        suggestions.front().scaleSelection.emplace(ObjectData::ScaleValue::SCALE_COMMIT);
        suggestions.front().applicability = Suggestor::Suggestion::ApplicabilityType::ONCE;
        suggestions.front().radicality = Suggestor::Suggestion::Radicality::PARTIAL_CHANGE_ONLY;
        suggestions.front().playerID = playerID;
        suggestions.front().scaleSelection->scaleID = static_cast<ObjectData::ScaleID>(suggestionIndex);
}
    return suggestions;
}

std::list<Suggestor::Suggestion> ScenarioCreator::t_createSuggestionsForGuessing(int countOfWrong, bool guessRightThen, ObjectData::PlayerID explainingPlayer){//This assumes that not every value in the explainable set is correct
    ObjectData::ExplainableSetValue correctWordValue = t_game->m_RoundData().explainableSet->m_correctValue();
    std::vector<ObjectData::ExplainableSetValue> valuesToAdd;
    for(int i = 0; i < countOfWrong; ++i){
        if(i == correctWordValue){
            valuesToAdd.push_back(static_cast<ObjectData::ExplainableSetValue>(countOfWrong));
        }
        else{
            valuesToAdd.push_back(static_cast<ObjectData::ExplainableSetValue>(i % t_game->m_RoundData().explainableSet->m_Explainables().size()));
        }
    }
    if(guessRightThen){
        valuesToAdd.push_back(correctWordValue);
    }
    std::vector<ObjectData::PlayerID> guessingPlayers;
    ObjectData::PlayerID guessingPlayer = (explainingPlayer == ObjectData::PlayerID::DUMMY_PLAYER) ? t_game->m_RoundData().guessingPlayer : static_cast<ObjectData::PlayerID>((static_cast<int>(explainingPlayer)) % (t_game->m_Data().numberOfPlayers) + 1);

    ObjectData::PlayerID currentGuessingPlayer = guessingPlayer;
    for(int i = 0; i < valuesToAdd.size(); ++i){
        guessingPlayers.push_back(currentGuessingPlayer);
        // Go to the next guessing player, skipping the explaining player if necessary
        currentGuessingPlayer = static_cast<ObjectData::PlayerID>((static_cast<int>(currentGuessingPlayer)) % (t_game->m_Data().numberOfPlayers) + 1);
       if(currentGuessingPlayer == explainingPlayer){
            currentGuessingPlayer = static_cast<ObjectData::PlayerID>((static_cast<int>(currentGuessingPlayer)) % (t_game->m_Data().numberOfPlayers) + 1);
        }
    }

    std::list<Suggestor::Suggestion> suggestions;
    for(size_t i = 0; i < valuesToAdd.size(); ++i){
        auto value = valuesToAdd[i];
        suggestions.emplace_front(Suggestor::Suggestion::None());
        suggestions.front().selectedWordValue.emplace(value);
        suggestions.front().applicability = Suggestor::Suggestion::ApplicabilityType::ONCE;
        suggestions.front().radicality = Suggestor::Suggestion::Radicality::PARTIAL_CHANGE_ONLY;
        suggestions.front().playerID = guessingPlayers[i];
        suggestions.front().target = ObjectData::GameObjectID::ANY_GAME_OBJECT_ID;
    }
    if(guessRightThen){
        suggestions.emplace_front(Suggestor::Suggestion::None());
        suggestions.front().selectedWordValue.emplace(correctWordValue);
        suggestions.front().applicability = Suggestor::Suggestion::ApplicabilityType::ONCE;
        suggestions.front().radicality = Suggestor::Suggestion::Radicality::PARTIAL_CHANGE_ONLY;
        suggestions.front().playerID = guessingPlayers.back();
        suggestions.front().target = ObjectData::GameObjectID::ANY_GAME_OBJECT_ID;
    }
    return suggestions;
}

std::list<Suggestor::Suggestion> ScenarioCreator::t_createSuggestionsForFullRadicalityScale(ObjectData::ScaleData scaleData){
    std::list<Suggestor::Suggestion> suggestions;
    suggestions.push_front(Suggestor::Suggestion::None());
    suggestions.front().scaleData.emplace(scaleData);
    suggestions.front().applicability = Suggestor::Suggestion::ApplicabilityType::ONCE;
    suggestions.front().radicality = Suggestor::Suggestion::Radicality::FULL_CHANGE;
    suggestions.front().playerID = ObjectData::PlayerID::PLAYER_1;
    return suggestions;
}

std::list<Suggestor::Suggestion> ScenarioCreator::t_createSuggestionsForFullRadicalityExplainableSet(int wrongGuesses, int correctGuesses, int howManyWords, int howManyCorrectWords){
    if(howManyCorrectWords >= howManyWords || howManyCorrectWords < 0){
        throw std::invalid_argument("Invalid number of correct words");
    }
    std::list<Suggestor::Suggestion> suggestions;
    suggestions.push_front(Suggestor::Suggestion::None());
    suggestions.front().applicability = Suggestor::Suggestion::ApplicabilityType::ONCE;
    suggestions.front().radicality = Suggestor::Suggestion::Radicality::FULL_CHANGE;
    suggestions.front().playerID = ObjectData::PlayerID::PLAYER_1;
    std::vector<std::string> words;
    std::vector<ObjectData::ExplainableSetValue> correctValues;
    for(int i = 0; i < std::min(howManyCorrectWords, howManyWords); ++i){
        words.push_back("correctWord" + std::to_string(i));
        correctValues.push_back((ObjectData::ExplainableSetValue)(i));
    }
    for(int i = howManyCorrectWords; i < howManyWords; ++i){
        words.push_back("extraWord" + std::to_string(i));
    }
    ExplainableSet exset(words, correctValues);
    suggestions.front().explainables.emplace(exset.m_Explainables());
    for(auto correctValue : correctValues){
        // Set the state of the explainable corresponding to the correct value, correctGuesses times
        for(auto& explainable : *suggestions.front().explainables){
            if(containsFlags(explainable.state, ObjectData::WordState::CORRECT) && correctGuesses > 0){
                explainable.state = ObjectData::WordState::CORRECTLY_TRIED;
                --correctGuesses;
                if(correctGuesses <= 0) break;
            }
        }
        //Set the state of the explainable corresponding to the correct value, wrongGuesses times
        for(auto& explainable : *suggestions.front().explainables){
            if(!containsFlags(explainable.state, ObjectData::WordState::CORRECT)){
                explainable.state = ObjectData::WordState::WRONG_AND_TRIED;
                --wrongGuesses;
                if(wrongGuesses <= 0) break;
            }
        }
    }
    return suggestions;
}

