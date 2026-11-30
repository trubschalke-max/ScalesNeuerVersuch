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
    std::cout << "Suggestor destroyed for associated object: " << m_associatedObject << std::endl;

}

bool Suggestor::Suggestion::m_empty() const //Note that the target is not part of the check, because an empty suggestion, just with a target, makes little sense. The same goes for a playerid.
{return activeness.get() == nullptr && scaleData.get() == nullptr && explainables.get() == nullptr && scaleSelection.get() == nullptr && pointsIncrease == 0 && selectedWordValue.get() == nullptr && certainlyKnownError == ErrorCode::OK;}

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
    sug.activeness.reset(nullptr);
    sug.scaleData.reset(nullptr);
    sug.target = ObjectData::GameObjectID(m_associatedObject->m_ID());
    sug.explainables.reset(nullptr);
    sug.selectedWordValue.reset(nullptr);
    sug.certainlyKnownError = ErrorCode::OK;
    return sug;
}

Suggestor::Suggestion::Radicality Suggestor::m_determineRadicality(const SDL_Event& event){
    return m_standardRadicality;
}