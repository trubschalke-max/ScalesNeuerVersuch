#ifndef GAMEDATA_HPP
#define GAMEDATA_HPP

#include <vector>
#include <memory>
#include "Round.hpp"
#include "ErrorCode.hpp"
#include "SuggestSupport/Suggestor.hpp"
#include "nlohmann/json_fwd.hpp"

struct GameData{
    struct HandledSuggestion{
        Suggestor::Suggestion suggestion;
        ErrorCode error;
        HandledSuggestion() = delete;
        HandledSuggestion(Suggestor::Suggestion s, ErrorCode e)
            : suggestion(std::move(s)), error(e) {}
    };
    unsigned short int numberOfPlayers;
    std::vector<std::unique_ptr<Round::RoundData>> roundHistory;
    ErrorCode error = ErrorCode::OK;
    bool lastRoundReached = false;
    std::vector<HandledSuggestion> suggestionHistory;
};

nlohmann::json to_json(const GameData::HandledSuggestion& handledSuggestion);
nlohmann::json to_json(const GameData& gameData);

#endif // GAMEDATA_HPP