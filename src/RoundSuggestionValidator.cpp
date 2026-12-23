#include "RoundSuggestionValidator.hpp"
#include "Round.hpp"
#include "Scale.hpp"
#include <algorithm>

#define retrieveRoundData m_round->m_RoundData()

RoundSuggestionValidator::RoundSuggestionValidator(Round* round): m_round(round)
{

}

RoundSuggestionValidator::~RoundSuggestionValidator()
{

}

ErrorCode RoundSuggestionValidator::m_validateScaleData(const Suggestor::Suggestion& suggestion){
    auto scales = m_round->m_RoundData().m_getRawScales();
    if(!suggestion.scaleData){
        return ErrorCode::NO_SCALE_DATA;
    }
    const std::vector<ObjectData::ScaleID> invalidScaleIDs = {ObjectData::ScaleID::DUMMY_SCALE_ID, ObjectData::ScaleID::ANONYMOUS_SCALE_ID, ObjectData::ScaleID::NO_SCALE_ID}; //Maybe in the future, something anonymous will be permitted. But for now, I don't permit it.
    if(std::find(invalidScaleIDs.begin(), invalidScaleIDs.end(), suggestion.scaleData->scaleID) != invalidScaleIDs.end()){
        if(suggestion.scaleData->scaleID == ObjectData::ScaleID::NO_SCALE_ID)
            return ErrorCode::NO_SCALE_ID;
        return ErrorCode::INVALID_SCALE_SELECTION;
    }
    else if(suggestion.scaleData->scaleID == ObjectData::ScaleID::NO_SCALE_ID)
        return ErrorCode::NO_SCALE_ID;
    else if(!canBeConcreteInstance(suggestion.scaleData->scaleID))
        return ErrorCode::WEIRD_NEGATIVE_SCALE_ID;
    else if(std::find_if(scales.begin(), scales.end(), [&suggestion](const Scale* scale){return scale->m_Data().scaleID == suggestion.scaleData->scaleID;}) == scales.end()){
        return ErrorCode::UNKNOWN_SCALE_ID;
    }
    return ErrorCode::OK;
}

ErrorCode RoundSuggestionValidator::m_validateScaleSelection(const Suggestor::Suggestion& suggestion){
    auto& roundData = retrieveRoundData;
    auto scales = roundData.m_getRawScales();
    if(suggestion.playerID != roundData.explainingPlayer){
        return ErrorCode::INVALID_PLAYER_FOR_SCALE;
    }
    auto it = std::find_if(scales.begin(), scales.end(), [&suggestion](const Scale* scale){return scale->m_Data().scaleID == suggestion.scaleSelection->scaleID;});
    if(it == scales.end()){
        return ErrorCode::INVALID_SCALE_SELECTION;
    }
    return ErrorCode::OK;
}

ErrorCode RoundSuggestionValidator::m_validateWordSelection(const Suggestor::Suggestion& suggestion){
    auto& roundData = retrieveRoundData;
    if(suggestion.playerID != roundData.guessingPlayer){
        return ErrorCode::INVALID_PLAYER_FOR_SELECTED_WORD;
    }
    if(roundData.explainableSet->m_contains(*suggestion.selectedWordValue) == false){
        return ErrorCode::INVALID_SELECTED_WORD;
    }
    if(roundData.m_areAllScalesCommitted() == false){
        return ErrorCode::SCALES_NOT_COMMITTED;
    }
    return ErrorCode::OK;
}