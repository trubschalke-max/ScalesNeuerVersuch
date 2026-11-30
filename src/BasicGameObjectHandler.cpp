#include "BasicGameObjectHandler.hpp"
#include <iostream>
#include "GameObject.hpp"
#include <algorithm>

BasicGameObjectHandler::BasicGameObjectHandler(DrawingObject* whatToDraw, EventPoller* eventPoller): EventHandler(whatToDraw, eventPoller)
{
    if(!whatToDraw){
        throw std::runtime_error("null drawing for game object event handler!");
    }
    if(!whatToDraw){
        throw std::runtime_error("empty drawing for game object event handler!");
    }
}

BasicGameObjectHandler::~BasicGameObjectHandler()
{

}

EventHandler::HandlingResult BasicGameObjectHandler::m_handleRelevantEvent(const DrawingObject::DrawingEvent& event, EventHandler::HandlingClass diagnosis){//Diagnosis doesn't matter here
    ErrorCode error = m_whatToDraw->m_handleEvent(event);
    switch(error){
        case ErrorCode::OK:
            return HandlingResult::QUIT_AND_REDRAW;
        case ErrorCode::MERELY_VISUAL_IMPLICATIONS:
            return HandlingResult::REDRAW;
        case ErrorCode::NOTHING_HAPPENED: 
            return HandlingResult::GO_ON;
        default: std::cout<<"Handling result failure due to error code"<<error<<std::endl;
        return HandlingResult::FAILURE;
    }
}

ErrorCode BasicGameObjectHandler::m_enter(){
    m_whatToDraw->m_setAcceptsEvents(Drawing::EventAcceptance::ONE);
    return BasicEventHandler::m_enter();
}

EventHandler::HandlingClass BasicGameObjectHandler::m_classify(const SDL_Event& event){
    auto relevantEventTypes = GameObject::s_sdlEventTypesRelevantForGameObjects();
    if(std::find(relevantEventTypes.begin(), relevantEventTypes.end(), event.type) != relevantEventTypes.end())
        return UNSPECIFIED;
    return IRRELEVANT;
}

const Suggestor::Suggestion*BasicGameObjectHandler::m_retrieveSuggestion(){
    return m_whatToDraw->m_retrieveSuggestion();
}

ErrorCode BasicGameObjectHandler::m_resetSuggestion(){
    return m_whatToDraw->m_resetSuggestion();
}

ErrorCode BasicGameObjectHandler::m_handleValidSuggestion(const Suggestor::Suggestion& suggestion){
    return m_whatToDraw->m_handleValidSuggestion(suggestion);
}

ErrorCode BasicGameObjectHandler::m_updateDisplaying(){
    return m_whatToDraw->m_updateDisplayingEverywhere();
}