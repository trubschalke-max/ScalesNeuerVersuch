#include "SuggestSupport/Suggestor.hpp"
#include "GameObject.hpp"
#include <iostream>

ErrorCode Suggestor::Suggestion::m_validate() const{
    int count = 0;
    if(certainlyKnownError != ErrorCode::OK){
        return certainlyKnownError;
    }
    if(m_empty()){
        return ErrorCode::EMPTY_SUGGESTION;
    }
    if(activeness){
        count++;
        if(!isValid(target)){
            return ErrorCode::EMPTY_BUTTON_ELEMENT_INSIDE_THE_SUGGESTION;
        }
    }
    if(scaleData){
        count++;
    }
    if(explainables){
        count++;
    }
    if(selectedWordValue){
        count++;
    }
    if(pointsIncrease){
        count++;
    }
    if(count > 1){
        return ErrorCode::MULTIPLE_SUGGESTION_ITEMS_AT_ONCE;
    }
    return ErrorCode::OK;
}

Suggestor::Suggestor(GameObject* obj): m_associatedObject(obj)
{
}

Suggestor::~Suggestor()
{
}

bool Suggestor::Suggestion::m_empty() const //Note that the target is not part of the check, because an empty suggestion, just with a target, makes little sense. The same goes for a playerid.
{return !activeness.has_value() && !scaleData.has_value() && !explainables.has_value() && !scaleSelection.has_value() && pointsIncrease == 0 && !selectedWordValue.has_value() && certainlyKnownError == ErrorCode::OK;}

Suggestor::Suggestion Suggestor::m_suggestFor(const SDL_Event& event){
    if(!m_isRelevantForSuggesting(event)){
        throw std::runtime_error("Suggesting an irrelevant event");
    }
    Suggestion sug = m_suggestForRelevantEvent(event);
    if(!sug.m_empty())
      sug.radicality = m_determineRadicality(event);
    return sug;
}

bool Suggestor::m_isRelevantForSuggesting(const SDL_Event& event){
    return false;
}

Suggestor::Suggestion Suggestor::m_suggestForRelevantEvent(const SDL_Event& event){
    Suggestion sug;
    sug.activeness.reset();
    sug.scaleData.reset();
    sug.target = ObjectData::GameObjectID(m_associatedObject->m_ID());
    sug.explainables.reset();
    sug.selectedWordValue.reset();
    sug.certainlyKnownError = ErrorCode::OK;
    return sug;
}

Suggestor::Suggestion::Radicality Suggestor::m_determineRadicality(const SDL_Event& event){
    return m_standardRadicality;
}

std::string toString (const Suggestor::Suggestion::ApplicabilityType& applicability){
    switch(applicability){
        case Suggestor::Suggestion::ApplicabilityType::ONCE:
            return "ONCE";
        case Suggestor::Suggestion::ApplicabilityType::MULTIPLE:
            return "MULTIPLE";
        case Suggestor::Suggestion::ApplicabilityType::ERROR:
            return "ERROR";
        default:
            return "unknown applicability: " + std::to_string(static_cast<int>(applicability));
    }
}

std::string toString (const Suggestor::Suggestion::Radicality& radicality){
    switch(radicality){
        case Suggestor::Suggestion::Radicality::NOTHING_AT_ALL:
            return "NOTHING_AT_ALL";
        case Suggestor::Suggestion::Radicality::PARTIAL_CHANGE_ONLY:
            return "PARTIAL_CHANGE_ONLY";
        case Suggestor::Suggestion::Radicality::FULL_CHANGE:
            return "FULL_CHANGE";
        default:
            return "unknown radicality: " + std::to_string(static_cast<int>(radicality));
    }
}
