#include "EventPoller.hpp"
#include <stdexcept>
#include "sdltypes.h"

EventPoller::EventPoller(PollingMode pollingMode)
{
    m_pollingMode = pollingMode;
}

EventPoller::~EventPoller()
{

}

ErrorCode EventPoller::m_pollEvent(DrawingObject::DrawingEvent& event){
    if(containsFlags(m_pollingMode, PollingMode::CUSTOM_QUEUE)){
        if(!m_eventQueue.empty()){
            event = m_eventQueue.front();
            m_eventQueue.erase(m_eventQueue.begin());
            return ErrorCode::OK;
        }
        if(m_pollingMode == PollingMode::CUSTOM_QUEUE){//No other flags set, i.e. no other mode available.
            return ErrorCode::EMPTY_EVENT_QUEUE;
        }
    }
    if(containsFlags(m_pollingMode, PollingMode::SDL_POLLING)){
        bool eventOccurred;
        do{
            eventOccurred = SDL_PollEvent(&event.event);
        }
        while(!eventOccurred);
        event.drawingID = DrawingObject::DrawingID::DEFINED_BY_WINDOW_ID;
        return ErrorCode::OK;
    }
    throw std::runtime_error("No way of polling events available");
}