#include "EventHandler.hpp"
#include "myExceptions.hpp"
#include "EventPoller.hpp"
#include <iostream>
#include "sdltypes.h"

typedef EventHandler::HandlingClass HC;

EventHandler::EventHandler(DrawingObject* whatToDraw, EventPoller* eventPoller): m_whatToDraw(whatToDraw), m_eventPoller(eventPoller){}
EventHandler::~EventHandler(){}

bool EventHandler::m_isQuit(const SDL_Event& event){
    if(event.type == SDL_QUIT || event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE)
        return true;
    return false;
}

ErrorCode EventHandler::m_enter(){
    ErrorCode error = ErrorCode::OK;
    if(!m_whatToDraw)
        return ErrorCode::NULL_DRAWING_IN_EVENT_HANDLER;
    ErrorHandling::checkForErrorStandardHierarchy(m_interpretDrawingError(m_whatToDraw->m_draw()), error);
    ErrorHandling::checkForErrorStandardHierarchy(m_interpretDrawingError(m_whatToDraw->m_renderPresent()), error);
    if(error == ErrorCode::IGNORE_THIS)
        return ErrorCode::OK;
    return error;
}

ErrorCode EventHandler::m_eventLoop(){
try{
    ErrorCode error = ErrorCode::OK; //I'm not yet sure what is the norm: NOTHING_HAPPENED OR OK. Probably OK due to the entering processes not being likely to return NOTHING_HAPPENED.
    ErrorHandling::checkForErrorStandardHierarchy(m_enter(), error);
    DrawingObject::DrawingEvent outerEvent;
    SDL_Event& event = outerEvent.event;
    bool quit = false;
    while(!quit){
        checkForError(m_eventPoller->m_pollEvent(outerEvent), error);
        if(error == ErrorCode::NOTHING_HAPPENED)
            continue;
        if(error != ErrorCode::OK)
            return error;
        if(m_isQuit(event)){
            throw SDLQuitException();
        }

        HandlingClass diagnosis = m_classify(event);

        switch(diagnosis){
            case IRRELEVANT: break;
            case HC_QUIT_SDL: throw SDLQuitException();
            case HC_QUIT_LOOP: quit = true; 
            break;

            default:{
                    HandlingResult result = HandlingResult::NO_RESULT_YET;
                result = m_handleRelevantEvent(outerEvent, diagnosis);
                ErrorHandling::checkForErrorStandardHierarchy(m_handleResult(result), error);
                if(containsFlags(result, HandlingResult::FAILURE)){
                    std::cerr<<"Something went wrong handling an event"<<std::endl;
                    throw std::runtime_error("Something went wrong handling an event");
                }
                
                if(containsFlags(result, HandlingResult::QUIT_FROM_SDL)){
                    throw SDLQuitException();
                }
                if(containsFlags(result, HandlingResult::QUIT_LOOP)){
                    quit = true;
                }
            }
            if(!quit){
                SDL_Delay(m_delayBetweenIterations); //This reduces energy consumption
            }
        }
    }
    return error;
}
catch(SDLQuitException){
    throw;
}
}
    
ErrorCode EventHandler::m_handleResult(EventHandler::HandlingResult result){
    ErrorCode error = ErrorCode::OK;
    if((int) result & (int) HandlingResult::REDRAW){
        if(!m_whatToDraw){
            return ErrorCode::NULL_DRAWING_IN_EVENT_HANDLER;
        }
        checkForError(m_interpretDrawingError(m_whatToDraw->m_draw()), error);
        checkForError(m_interpretDrawingError(m_whatToDraw->m_renderPresent()), error);
    }
    return error;
}

HC EventHandler::m_classify(const SDL_Event& event){
    //For testing. 
    if(event.type == SDL_DISPLAYEVENT || event.type == SDL_WINDOWEVENT || event.type == 4352 //The last one might be something about audio devices being added. Right now, I don't care.
    //    || event.type == SDL_MOUSEMOTION //comment this out when neot necessary
    )
        return IRRELEVANT;
    return UNSPECIFIED;
}

std::string EventHandler::m_classDescription(){return "BasicEventHandler";}

std::string toString(EventHandler::HandlingClass hc){
    switch(hc){
        case HC::UNSPECIFIED: return "UNSPECIFIED";
        case HC::IRRELEVANT: return "IRRELEVANT";
        case HC::HC_QUIT_SDL: return "HC_QUIT_SDL";
        case HC::HC_QUIT_LOOP: return "HC_QUIT_LOOP";
        case HC::KEYDOWN: return "KEYDOWN";
        case HC::LEFT_CLICK: return "LEFT_CLICK";
        case HC::RIGHT_CLICK: return "RIGHT_CLICK";
        case HC::MOUSE_MOTION: return "MOUSE_MOTION";
        default: std::string tmp = "HANDLING_CLASS_NUMBER: ";
        tmp.append(std::to_string((int) hc));
        return tmp.c_str();
    }
}
std::ostream& operator<<(std::ostream& os, const EventHandler::HandlingClass hc){return os<<toString(hc);}

ErrorCode EventHandler::m_interpretDrawingError(ErrorCode drawingError){
    switch(m_drawingMustSucceed){
        case DidntDrawToleranceMode::NO:
            return drawingError;
        case DidntDrawToleranceMode::YES:
            if(drawingError == ErrorCode::SHALL_NOT_DRAW || drawingError == ErrorCode::SDL_RENDERER_NULL){
                return ErrorCode::IGNORE_THIS;
            }
            return drawingError;
        default:
            throw std::runtime_error("Unexpected DidntDrawToleranceMode value");
    }
}