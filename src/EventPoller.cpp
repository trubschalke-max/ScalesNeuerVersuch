#include "EventPoller.hpp"
#include <stdexcept>

EventPoller::EventPoller(PollingMode pollingMode)
{
    m_pollingMode = pollingMode;
}

EventPoller::~EventPoller()
{

}

ErrorCode EventPoller::m_pollEvent(DrawingObject::DrawingEvent& event){
    if(containsFlag(m_pollingMode, PollingMode::CUSTOM_QUEUE)){
        if(!m_eventQueue.empty()){
            event = m_eventQueue.front();
            m_eventQueue.erase(m_eventQueue.begin());
            return ErrorCode::OK;
        }
        if(m_pollingMode == PollingMode::CUSTOM_QUEUE){//queue is empty
            return ErrorCode::EMPTY_EVENT_QUEUE;
        }
    }
    if(containsFlag(m_pollingMode, PollingMode::SDL_POLLING)){
        if(SDL_PollEvent(&event.event)){
            event.drawingID = DrawingObject::DrawingID::DEFINED_BY_WINDOW_ID;
            return ErrorCode::OK;
        }
        else return ErrorCode::NOTHING_HAPPENED;
    }
    throw std::runtime_error("No way of polling events available");
}

inline EventPoller::PollingMode operator|(EventPoller::PollingMode lhs, EventPoller::PollingMode rhs)
{
    return static_cast<EventPoller::PollingMode>(static_cast<int>(lhs) | static_cast<int>(rhs));
}
inline bool operator&(EventPoller::PollingMode lhs, EventPoller::PollingMode rhs)
{
    return static_cast<int>(lhs) & static_cast<int>(rhs);
}
inline bool containsFlag(EventPoller::PollingMode value, EventPoller::PollingMode flag)
{
    return static_cast<int>(value & flag) != 0;
}