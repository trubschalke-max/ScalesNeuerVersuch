#include "Round.hpp"
#include "nlohmann/json.hpp"
#include "Game.hpp"
#include "SuggestSupport/Suggestor.hpp"

nlohmann::json to_json(const Round& round){
    // Fields: roundNumber, explainingPlayer, guessingPlayer, explainableSet, scaleSet, guessesAllowed, players
    nlohmann::json status;
    status["roundData"] = round.m_roundData ? to_json(*round.m_roundData) : nullptr;
    status["suggestion"] = nlohmann::json::array();
    for(const auto& suggestion : round.m_suggestionsLeftToHandle){
        status["suggestion"].push_back(to_json(suggestion));
    }
    status["explainablesCount"] = round.m_explainablesCount;
    status["scaleMaxValue"] = round.m_scaleMaxValue;
    status["scalesCount"] = round.m_scalesCount;

    return status;
}

nlohmann::json to_json(const Round::RoundData& roundData){    
    nlohmann::json status;
    status["roundNumber"] = roundData.roundNumber;
    for(ObjectData::PlayerID player : roundData.players)
        status["players"].push_back(player);
    status["explainingPlayer"] = roundData.explainingPlayer;
    status["guessingPlayer"] = roundData.guessingPlayer;
    status["guessesAllowed"] = roundData.guessesAllowed;
    if(roundData.explainableSet)
        status["explainableSet"] = to_json(*roundData.explainableSet);
    // Dump the status of the current round, including EVERY field.
    status["explainingPlayer"] = roundData.explainingPlayer;
    status["points"] = roundData.m_determinePoints();
    status["scaleSet"] = roundData.scaleSet ? to_json(*roundData.scaleSet) : nullptr;
    status["roundNumber"] = roundData.roundNumber;
    return status;
}

nlohmann::json to_json(const ExplainableSet& explainableSet){
    nlohmann::json status;
    for(const auto& explainable : explainableSet.m_explainables){
        status["explainables"].push_back(to_json(explainable));
    }
    for(const auto& correctValue : explainableSet.m_correctValues()){
        status["correctValues"].push_back(to_json(correctValue));
    }
    status["version"] = to_json(explainableSet.m_version);
    return status;
}

nlohmann::json to_json(const ErrorCode& ec){
    return nlohmann::json(toString(ec));
}

nlohmann::json to_json(const ObjectData::ScaleID& id){
    return nlohmann::json(toString(id));
}

nlohmann::json to_json(const ObjectData::GameObjectID& id){
    return nlohmann::json(toString(id));
}

nlohmann::json to_json(const ObjectData::VersionNumber& vn){
    return nlohmann::json(toString(vn));
}

nlohmann::json to_json(const ObjectData::Activeness& ac){
    return nlohmann::json(toString(ac));
}

nlohmann::json to_json(const ObjectData::WordState& ws){
    return nlohmann::json(toString(ws));
}

nlohmann::json to_json(const ObjectData::PlayerID& pid){
    return nlohmann::json(toString(pid));
}

nlohmann::json to_json(const ObjectData::ExplainableSetValue& esv){
    return nlohmann::json(toString(esv));
}

nlohmann::json to_json(const ObjectData::State state){
    return nlohmann::json(toString(state));
}

nlohmann::json to_json(PlayerUI::Mode mode){
    return nlohmann::json(toString(mode));
}

nlohmann::json to_json(const ObjectData::ScaleSelection& scaleSelection){
    nlohmann::json j;
    j["scaleValue"] = to_json(scaleSelection.scaleValue);
    j["scaleID"] = to_json(scaleSelection.scaleID);
    return j;
}

nlohmann::json to_json(ObjectData::ScaleValue val){
    return nlohmann::json(toString(val));
}

nlohmann::json to_json(const ObjectData::ScaleData& data){
    nlohmann::json j;
    j["scaleId"] = to_json(data.scaleID);
    j["above"] = data.above;
    j["below"] = data.below;
    j["selection"] = toString(data.selection);
    j["maxValue"] = toString(data.maxValue);
    j["minValue"] = toString(data.minValue);
    j["state"] = toString(data.state);

    return j;
}

nlohmann::json to_json(const ObjectData::Explainable& explainable){
    nlohmann::json j;
    j["state"] = to_json(explainable.state);
    j["activeness"] = explainable.word;
    return j;
}

nlohmann::json to_json(const GameData::HandledSuggestion& handledSuggestion){
    nlohmann::json j;
    j["suggestion"] = to_json(handledSuggestion.suggestion);
    j["error"] = to_json(handledSuggestion.error);
    return j;
}

nlohmann::json to_json(const GameData& gameData){
    nlohmann::json j;
    j["roundHistory"] = nlohmann::json::array();
    for(const auto& round : gameData.roundHistory){
        j["roundHistory"].push_back(to_json(*round));
    }
    j["suggestionHistory"] = nlohmann::json::array();
    for(const auto& suggestion : gameData.suggestionHistory){
        j["suggestionHistory"].push_back(to_json(suggestion));
    }
    j["error"] = to_json(gameData.error);
    j["lastRoundReached"] = gameData.lastRoundReached;
    j["numberOfPlayers"] = gameData.numberOfPlayers;

    return j;
}

nlohmann::json to_json(const Game& game){
    nlohmann::json j;
    j["suggestionHandlingMode"] = to_json(game.m_suggestionHandlingMode);
    j["suggestionLoggingMode"] = to_json(game.m_suggestionLoggingMode);

    j["round"] = to_json(*game.m_currentRound);
    j["playerIDs"] = nlohmann::json::array();
    for(const auto& [playerID, player] : game.m_players){
        j["playerIDs"].push_back(playerID);
    }
    j["playerUImodes"] = nlohmann::json::object();
    for(const auto& [playerID, mode] : game.m_playerUIModes){
        j["playerUImodes"][toString(playerID)] = to_json(mode);
    }
    j["gameData"] = to_json(game.m_gameData);
    //In the future, include the suggestion queue

    return j;
}

nlohmann::json to_json(Game::SuggestionHandlingMode shm){
    return nlohmann::json(toString(shm));
}

nlohmann::json to_json(Game::SuggestionLoggingMode mode){
    return nlohmann::json(toString(mode));
}

nlohmann::json to_json(const ScaleSet::ScaleType& type){
    return nlohmann::json(toString(type));
}

nlohmann::json to_json(const ScaleSet::Topic& topic){
    return nlohmann::json(toString(topic));
}

nlohmann::json to_json(const ScaleSet& scaleSet){
    nlohmann::json j;
    j["scales"] = nlohmann::json::array();
    for(const auto& scale : scaleSet.m_getRawScales()){
        j["scales"].push_back(to_json(*scale));
    }

    return j;
}

nlohmann::json to_json(const Scale& scale){
    nlohmann::json j;
    j["data"] = to_json(scale.m_Data());
    j["version"] = to_json(scale.m_version);
    return j;
}

nlohmann::json to_json(const Suggestor::Suggestion::ApplicabilityType& applicability){
    return nlohmann::json(toString(applicability));
}

nlohmann::json to_json(const Suggestor::Suggestion::Radicality& radicality){
    return nlohmann::json(toString(radicality));
}

nlohmann::json to_json(const Suggestor::Suggestion& suggestion){
    nlohmann::json j;
    j["applicability"] = to_json(suggestion.applicability);
    j["playerID"] = to_json(suggestion.playerID);
    j["radicality"] = to_json(suggestion.radicality);
    j["target"] = to_json(suggestion.target);
    j["pointsIncrease"] = suggestion.pointsIncrease;
    if(suggestion.activeness){
        j["activeness"] = to_json(*suggestion.activeness);
    }
    if(suggestion.scaleData){
        j["scaleData"] = to_json(*suggestion.scaleData);
    }
    if(suggestion.explainables){
        j["explainables"] = nlohmann::json::array();
        for(const auto& explainable : *suggestion.explainables){
            j["explainables"].push_back(to_json(explainable));
        }
    }
    if(suggestion.scaleSelection){
        j["scaleSelection"] = suggestion.scaleSelection ? to_json(*suggestion.scaleSelection) : nlohmann::json(nullptr);
    }
    if(suggestion.selectedWordValue){
        j["selectedWordValue"] = to_json(*suggestion.selectedWordValue);
    }
    j["certainlyKnownError"] = to_json(suggestion.certainlyKnownError);
    //Add more fields as necessary
    return j;
}

std::string toString (const Suggestor::Suggestion& suggestion){
    std::stringstream ss;
    nlohmann::json j = to_json(suggestion);
    ss << std::setw(4) << j;
    return ss.str();
}