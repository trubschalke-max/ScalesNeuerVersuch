#include "ScenarioCreator.hpp"
#include <gtest/gtest.h>
#include "TestGameDataGiver.hpp"
#include "Player.hpp"
#include "nlohmann/json.hpp"
#include <list>
#include <map>

#define ASSERT_OK(x) error = x; ASSERT_EQ(x, ErrorCode::OK)<<toString(error);
#define ASSERT_NOTOK(x) ASSERT_NE(x, ErrorCode::OK)

template<typename T>
bool EitherOf(T value, T variant1, T variant2){
    return value == variant1 || value == variant2;
}

ErrorCode error;

std::map<std::string, std::list<Suggestor::Suggestion>> premadeSuggestions;

class ScenarioTester: public ::testing::Test
{
public:
    Game* t_game;
    std::optional<TestGameDataGiver> 
    t_testGameDataGiver;
    ScenarioCreator* t_scenarioCreator;
    ScenarioTester() = default;
    virtual ~ScenarioTester() = default;
    void TearDown() override;
    void SetUp() override;
};

void ScenarioTester::SetUp(){
    t_scenarioCreator = new ScenarioCreator();
    t_testGameDataGiver.emplace(*t_scenarioCreator->t_game);
    t_game = t_scenarioCreator->t_game.get();
    ASSERT_NOTOK(t_game->m_confirmRoundReadiness());
    ASSERT_EQ(error = t_game->m_initRound(), ErrorCode::OK)<<toString(error);
    ASSERT_OK(t_game->m_addRoundElements());
    ASSERT_OK(t_game->m_confirmRoundReadiness());
    ASSERT_NE(t_game->m_RoundData().explainableSet, nullptr);
    ASSERT_NE(t_game->m_RoundData().explainableSet->m_Explainables().size(), 0);
    if(premadeSuggestions.empty()){ 
        //Add the items separately, copilot!
        premadeSuggestions["COMMITS"] = std::move(t_scenarioCreator->t_createSuggestionsForCommittingScales(1,3));
        premadeSuggestions["SCALE_SELECTIONS"] = std::move(t_scenarioCreator->t_createSuggestionsForCompletingScales(1,3));
        premadeSuggestions["GUESSING2"] = std::move(t_scenarioCreator->t_createSuggestionsForGuessing(2, true));
        premadeSuggestions["GUESSING4"] = std::move(t_scenarioCreator->t_createSuggestionsForGuessing(4, true));
        premadeSuggestions["GUESSINGinfty"] = std::move(t_scenarioCreator->t_createSuggestionsForGuessing(t_testGameDataGiver->currentRound()->m_RoundData().explainableSet->m_Explainables().size() + 1, true));
        premadeSuggestions["GUESSINGDUMB"] = std::move(t_scenarioCreator->t_createSuggestionsForGuessing(0, true));
        //Make every fucking suggestion a ANY_GAME_OBJECT_ID suggestion.
        for(auto& [key, suggestionList] : premadeSuggestions){
            for(auto& suggestion : suggestionList){
                suggestion.target = ObjectData::GameObjectID::ANY_GAME_OBJECT_ID;
            }
        }
    }
    t_game->m_suggestionLoggingMode = Game::SuggestionLoggingMode::INTO_HISTORY;
}

void ScenarioTester::TearDown(){
    delete t_scenarioCreator;
    t_scenarioCreator = nullptr;
    t_testGameDataGiver.reset();
}

TEST_F(ScenarioTester, BASIC_GAMESETUP){
    ASSERT_NE(t_scenarioCreator, nullptr);
    ASSERT_NE(t_scenarioCreator->t_game, nullptr);
    ASSERT_NE(t_testGameDataGiver->currentRound(), nullptr);
    ASSERT_NE(t_scenarioCreator->t_game->m_RoundData().explainableSet, nullptr);
    ASSERT_EQ(error = t_game->m_Data().error, ErrorCode::OK)<<toString(error);
    ASSERT_EQ(t_testGameDataGiver->suggestionQueue().size(), 0);
    ASSERT_EQ(error = t_testGameDataGiver->gameData().error, ErrorCode::OK)<<toString(error);
    ASSERT_EQ(t_testGameDataGiver->playerList().size(), t_testGameDataGiver->players().size());
    ASSERT_EQ(t_testGameDataGiver->players().size(), t_testGameDataGiver->gameData().numberOfPlayers);
    ASSERT_EQ(t_testGameDataGiver->gameData().lastRoundReached, false);
}

TEST_F(ScenarioTester, WRONG_SUGGESTIONS){
    t_testGameDataGiver->suggestionQueue().splice(t_testGameDataGiver->suggestionQueue().end(), premadeSuggestions["COMMITS"]);
    auto& queue = t_testGameDataGiver->suggestionQueue();
    queue.splice(queue.end(), premadeSuggestions["GUESSING2"]);
    while(!queue.empty()){
        error = t_game->m_handleSuggestion(queue.front());
        ASSERT_PRED3(EitherOf<ErrorCode>, error, ErrorCode::IGNORE_THIS, ErrorCode::NOTHING_HAPPENED)<<toString(error);
        queue.pop_front();
    }
    queue.splice(queue.end(), premadeSuggestions["SCALE_SELECTIONS"]);
    while(!queue.empty()){
        ASSERT_EQ(error = t_game->m_handleSuggestion(queue.front()), ErrorCode::OK)<<toString(error);
        queue.pop_front();
    }
    queue.splice(queue.end(), premadeSuggestions["GUESSINGDUMB"]);
    while(!queue.empty()){
        ASSERT_PRED3(EitherOf<ErrorCode>, error = t_game->m_handleSuggestion(queue.front()), ErrorCode::IGNORE_THIS, ErrorCode::NOTHING_HAPPENED)<<toString(error);
        queue.pop_front();
    }
}

TEST_F(ScenarioTester, FULL_RADICALITY_SCALE_EXSET){//Checks for some reasonable and some outrageous possible full radicality suggestions. I do not expect full radicality suggestions to be completely safe, but the reasonable ones should work and some cases would be interesting. 
    auto& queue = t_testGameDataGiver->suggestionQueue();
    std::vector<std::array<int, 4>> argumentListsForExplainableSet;
    argumentListsForExplainableSet.push_back({12, 2, 20, 3}); // Example arguments: wrongGuesses, correctGuesses, howManyWords, howManyCorrectWords
    argumentListsForExplainableSet.push_back({1, 0, 3, 1}); 
    argumentListsForExplainableSet.push_back({0, 0, 2, 0}); 
    for(auto& args : argumentListsForExplainableSet){
        queue.splice(queue.end(), t_scenarioCreator->t_createSuggestionsForFullRadicalityExplainableSet(args[0], args[1], args[2], args[3]));
    }

    while(!queue.empty()){
        ASSERT_EQ(error = t_game->m_handleSuggestion(queue.front()), ErrorCode::OK)<<toString(error);
        queue.pop_front();
    }

    //Check for cases where nothing happens (with the scale)
    queue.splice(queue.end(), t_scenarioCreator->t_createSuggestionsForFullRadicalityScale(t_game->m_RoundData().m_getRawScales()[0]->m_Data()));
    queue.splice(queue.end(), t_scenarioCreator->t_createSuggestionsForFullRadicalityScale(t_game->m_RoundData().m_getRawScales()[1]->m_Data()));

    while(!queue.empty()){
        ASSERT_EQ(error = t_game->m_handleSuggestion(queue.front()), ErrorCode::NOTHING_HAPPENED)<<toString(error);
        queue.pop_front();
    }

    //Check for cases where the strings differ (one or two. Check for all)
    auto scales = t_game->m_RoundData().m_getRawScales();
    std::vector<ObjectData::ScaleData> modifiedScaleData;
    for(auto& scale : scales){
        modifiedScaleData.push_back(scale->m_Data());
        switch(&scale - &scales[0]){
            case 0:
                modifiedScaleData.back().below = modifiedScaleData.back().below + "Test1";
                break;
            case 1:
                modifiedScaleData.back().below = modifiedScaleData.back().below + "Test2";
                modifiedScaleData.back().above = modifiedScaleData.back().above + "Test2";
                break;
        }
        queue.splice(queue.end(), t_scenarioCreator->t_createSuggestionsForFullRadicalityScale(modifiedScaleData.back()));
    }

    while(!queue.empty()){//The first and second suggestion should be OK, the last one should be NOTHING_HAPPENED (because the third data coincides with the original scale)
        ASSERT_EQ(error = t_game->m_handleSuggestion(queue.front()), queue.size() == 1 ? ErrorCode::NOTHING_HAPPENED : ErrorCode::OK)<<toString(error)<<", queuesize: "<<queue.size();
        queue.pop_front();
    }

    modifiedScaleData.clear();

    //Add some weird scale data. They should return IGNORE_THIS.
    modifiedScaleData.push_back(ObjectData::ScaleData{"WeirdBelow", "WeirdAbove"});
    modifiedScaleData.push_back(ObjectData::ScaleData{"WeirdBelow", "WeirdAbove"});
    modifiedScaleData.back().scaleID = ObjectData::ScaleID::SCALEID_10; //This is some specific scale ID for testing purposes
    modifiedScaleData.push_back(ObjectData::ScaleData{"WeirdBelow", "WeirdAbove"});
    modifiedScaleData.back().scaleID = ObjectData::ScaleID::ANONYMOUS_SCALE_ID;
    for(auto& data : modifiedScaleData){
        queue.splice(queue.end(), t_scenarioCreator->t_createSuggestionsForFullRadicalityScale(data));
    }
    while(!queue.empty()){
        ASSERT_EQ(error = t_game->m_handleSuggestion(queue.front()), ErrorCode::IGNORE_THIS)<<toString(error)<<", queuesize: "<<queue.size();
        queue.pop_front();
    }
}

TEST_F(ScenarioTester, THREE_NORMAL_ROUNDS){
    auto& queue = t_testGameDataGiver->suggestionQueue();
    queue.splice(queue.begin(), premadeSuggestions["SCALE_SELECTIONS"]);
    queue.splice(queue.begin(), premadeSuggestions["COMMITS"]);
    queue.splice(queue.begin(), premadeSuggestions["GUESSINGDUMB"]);
    //Check if this has any effect. It shouldnt have. If it has, PLAYER_3 will have some points.
    queue.splice(queue.begin(), premadeSuggestions["GUESSING4"]);
    
    queue.splice(queue.begin(), t_scenarioCreator->t_createSuggestionsForCompletingScales(4, 6, ObjectData::PlayerID::PLAYER_2));
    queue.splice(queue.begin(), t_scenarioCreator->t_createSuggestionsForCommittingScales(4, 6, ObjectData::PlayerID::PLAYER_2));
    queue.splice(queue.begin(), t_scenarioCreator->t_createSuggestionsForGuessing(6, true, ObjectData::PlayerID::PLAYER_2));
    //Increase scaleIDs and alter the playerID for the suggestions in GUESSING
    queue.splice(queue.end(), premadeSuggestions["GUESSINGDUMB"]);
    ASSERT_EQ(t_game->m_fullRoundProcess(10), ErrorCode::NO_SUGGESTION_LEFT);
    //std::cout << std::setw(4) << to_json(*t_game) << std::endl;
    auto player1 = t_testGameDataGiver->players().at(ObjectData::PlayerID::PLAYER_1);
    auto player2 = t_testGameDataGiver->players().at(ObjectData::PlayerID::PLAYER_2);
    auto player3 = t_testGameDataGiver->players().at(ObjectData::PlayerID::PLAYER_3);
    auto player4 = t_testGameDataGiver->players().at(ObjectData::PlayerID::PLAYER_4);
    ASSERT_EQ(player1->m_Data().points, 0);
    ASSERT_EQ(player2->m_Data().points, -2);
    ASSERT_EQ(player3->m_Data().points, 0);
    ASSERT_EQ(player4->m_Data().points, 2);
   queue.splice(queue.begin(), t_scenarioCreator->t_createSuggestionsForCompletingScales(7, 9, ObjectData::PlayerID::PLAYER_3));
    queue.splice(queue.begin(), t_scenarioCreator->t_createSuggestionsForCommittingScales(7, 9, ObjectData::PlayerID::PLAYER_3));
    queue.splice(queue.begin(), t_scenarioCreator->t_createSuggestionsForGuessing(15, true, ObjectData::PlayerID::PLAYER_3));
    t_game->m_setError(ErrorCode::OK);
    ASSERT_EQ(t_game->m_fullRoundProcess(10), ErrorCode::NO_SUGGESTION_LEFT);

    //std::cout << std::setw(4) << to_json(*t_game) << std::endl;
    ASSERT_EQ(player1->m_Data().points, 4);
    ASSERT_EQ(player2->m_Data().points, 2);
    ASSERT_EQ(player3->m_Data().points, 5);
    ASSERT_EQ(player4->m_Data().points, 6);

}