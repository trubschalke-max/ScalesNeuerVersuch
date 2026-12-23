#include "Drawing.hpp"
#include "GameObject.hpp"
#include "ErrorCode.hpp"
#include<algorithm>
#include <string>
#include <iostream>
#include <vector>
#include "sdltypes.h"

typedef Drawing::EventAcceptance EvAc;

Drawing::Drawing(SDL_Renderer* renderer):m_renderer(renderer){}
Drawing::~Drawing(){}

ErrorCode Drawing::m_add(GameObject* newObject){
    auto it = std::find(m_queue.begin(), m_queue.end(), newObject);
    if(it != m_queue.end()){
        return ErrorCode::DUPLICATE_LIST_INSERTION;
    }
    it = std::find_if(m_queue.begin(), m_queue.end(), [newObject](GameObject* current){return current->m_Layer()>newObject->m_Layer();});
    m_queue.insert(it, newObject);
    return ErrorCode::OK; 
}

ErrorCode Drawing::m_draw(){
    ErrorCode whatToReturn = ErrorCode::OK;
    if(!m_renderer){
        if(!containsFlags(m_mode, DrawingObject::ShallNotDrawToleranceMode::TOLERATE_RENDERER_NULL))
            return ErrorCode::SDL_RENDERER_NULL;
        else return ErrorCode::OK;
    }
    for(GameObject* objectToDraw: m_queue){
        checkForError(objectToDraw->m_draw(m_renderer), whatToReturn);
        if(m_mode == DrawingObject::ShallNotDrawToleranceMode::TOLERATE_SHALL_NOT_DRAW && whatToReturn == ErrorCode::SHALL_NOT_DRAW)
            ErrorHandling::checkForErrorStandardHierarchy(ErrorCode::OK, whatToReturn);
    }
    return whatToReturn;
}

ErrorCode Drawing::m_handleEvent(const DrawingEvent& outerEvent, ErrorList whatCanIIgnore){
    if(m_isAssociatedWithEvent(outerEvent) == false)
        return ErrorCode::DRAWING_NOT_ASSOCIATED_WITH_EVENT;
    const SDL_Event& event = outerEvent.event;
    if(m_acceptsEvents == EvAc::NONE){
        return ErrorCode::DRAWING_MUST_NOT_HANDLE_EVENTS;
    }
    ErrorCode error = ErrorCode::NOTHING_HAPPENED;
    for(GameObject* object: m_queue){//Iterate through the queue in reverse in order to hit the latest drawn object! 
        ErrorCode rawEC = object->m_handleEvent(event);
        //Return on first error and, if that's the specification, on the first event
        if(rawEC == ErrorCode::NOT_ACTUALLY_CLICKED)
            rawEC = ErrorCode::NOTHING_HAPPENED;
        ErrorHandling::checkForErrorStandardHierarchy(rawEC, error);
        if(m_acceptsEvents == EvAc::ONE && rawEC == ErrorCode::OK || std::find(whatCanIIgnore.begin(), whatCanIIgnore.end(), rawEC) == whatCanIIgnore.end()){ //Return on first error and possibly on the first successful event handling. If nothing happened, we iterate further.
            return error;
        }
    }
    return error;
}

ErrorCode Drawing::m_renderPresent(){
    if(!m_renderer){
        if(!containsFlags(m_mode, DrawingObject::ShallNotDrawToleranceMode::TOLERATE_RENDERER_NULL))
            return ErrorCode::SDL_RENDERER_NULL;
        else return ErrorCode::OK;
    }
    SDL_RenderPresent(m_renderer);
    return ErrorCode::OK;
}

OptionalSuggestion Drawing::m_retrieveSuggestion(){
    for(GameObject* object: m_queue){
        const Suggestor::Suggestion& suggestion = object->m_CurrentSuggestion();
        if(!suggestion.m_empty()){
            return OptionalSuggestion(suggestion);
        }
    }
    return std::nullopt;
}

ErrorCode Drawing::m_remove(GameObject* objectToRemove){
    if(!objectToRemove)
        return ErrorCode::NULLPOINTER_EXCEPTION;
    auto it = std::find(m_queue.begin(), m_queue.end(), objectToRemove);
    if(it == m_queue.end()){
        return ErrorCode::OBJECT_NOT_IN_QUEUE;
    }
    m_queue.erase(it);
    return ErrorCode::OK;
}

ErrorCode Drawing::m_resetSuggestion(){
    ErrorCode error = ErrorCode::OK;
    for(GameObject* object: m_queue){
        ErrorHandling::checkForErrorStandardHierarchy(object->m_resetSuggestion(), error);
    }
    return error;
}

ErrorCode Drawing::m_handleValidSuggestion(const Suggestor::Suggestion& suggestion){
    bool redraw = false;
    ErrorCode error = ErrorCode::NOTHING_HAPPENED;
    int okCounter = 0;
    for(GameObject* object: m_queue){
        ErrorCode rawEC = ErrorCode::NOTHING_HAPPENED;
        if(containsFlags(object->m_HandlingMode(), GameObject::HandlingMode::APPLY)){
            if(object->m_isRelevant(suggestion))
                rawEC = object->m_putIntoEffect(suggestion);
            if(rawEC == ErrorCode::OK)
                redraw = true;
        }
        if(containsFlags(object->m_HandlingMode(), GameObject::HandlingMode::DISPLAY)){
            ErrorCode updateEC = object->m_updateDisplaying();
            if(updateEC == ErrorCode::OK) //This can happen, if I make some mistake somewhere. But it shouldn't.
                updateEC = ErrorCode::MERELY_VISUAL_IMPLICATIONS;
            rawEC = rawEC == ErrorCode::NOTHING_HAPPENED ? updateEC : rawEC;
            if(rawEC == ErrorCode::MERELY_VISUAL_IMPLICATIONS){
                redraw = true;
                rawEC = ErrorCode::NOTHING_HAPPENED;
            }
            if(rawEC == ErrorCode::OK){
                okCounter++;
                std::cout<< "Object handled successfully. OkCounter: " << okCounter << std::endl;
            }
            ErrorHandling::checkForErrorStandardHierarchy(rawEC, error);
        }
    }
    
    if(error != ErrorCode::NOTHING_HAPPENED && error != ErrorCode::OK)
        return error;
    if(suggestion.applicability != Suggestor::Suggestion::ApplicabilityType::MULTIPLE && suggestion.applicability != Suggestor::Suggestion::ApplicabilityType::ERROR && okCounter > (int) suggestion.applicability){
        throw std::runtime_error("Multiple handlings of suggestion detected");
        error = ErrorCode::MULTIPLE_HANDLINGS_OF_SUGGESTION;
        return error;
    }
    if(okCounter == 0)
        error = ErrorCode::NOTHING_HAPPENED; //This should not happen.
    if(redraw || okCounter > 0){
        ErrorCode drawError = ErrorCode::OK;
        ErrorHandling::checkForErrorStandardHierarchy(m_draw(), drawError);
        ErrorHandling::checkForErrorStandardHierarchy(m_renderPresent(), drawError);
        if(drawError != ErrorCode::OK)
            return drawError;
    }
    return error;
}

ErrorCode Drawing::m_updateDisplayingEverywhere(){
    ErrorCode error = ErrorCode::OK;
    for(GameObject* object: m_queue){
        ErrorHandling::checkForErrorStandardHierarchy(object->m_updateDisplaying(), error);
    }
    return error;
}

bool Drawing::m_isAssociatedWithEvent(const DrawingEvent& event) const{
    if(m_drawingID == DrawingID::DEFINED_BY_WINDOW_ID)
        return event.drawingID == DrawingID::DEFINED_BY_WINDOW_ID && SDL_GetWindowIDFromEvent(event.event) == SDL_GetWindowID(SDL_RenderGetWindow(m_renderer));
    return DrawingObject::m_isAssociatedWithEvent(event);
}