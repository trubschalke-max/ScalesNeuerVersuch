#ifndef EVENTPOLLER_H
#define EVENTPOLLER_H
#pragma once

#include "DrawingObject.hpp"
#include "ErrorCode.hpp"
#include <vector>

class EventPoller //The idea is that this will poll events from the system and provide them to the drawings; and/or manage event handling in some other way, like getting them from a premade queue.
{
public:
    enum class PollingMode{SDL_POLLING = 1, CUSTOM_QUEUE = 2, DEFAULT = SDL_POLLING};
private:
    PollingMode m_pollingMode = PollingMode::DEFAULT;
    std::vector<DrawingObject::DrawingEvent> m_eventQueue;
public:
    EventPoller(PollingMode pollingMode = PollingMode::DEFAULT);
    ~EventPoller();
    void m_clearQueue(){ m_eventQueue.clear(); }
    void m_addEvent(const DrawingObject::DrawingEvent& event){ m_eventQueue.push_back(event); }
    void m_addEvent(SDL_Event event, DrawingObject::DrawingID id){ m_eventQueue.push_back(DrawingObject::DrawingEvent{event, id}); }
    virtual ErrorCode m_pollEvent(DrawingObject::DrawingEvent& event);
};

inline EventPoller::PollingMode operator|(EventPoller::PollingMode lhs, EventPoller::PollingMode rhs);
inline bool operator&(EventPoller::PollingMode lhs, EventPoller::PollingMode rhs);
inline bool containsFlag(EventPoller::PollingMode value, EventPoller::PollingMode flag);
#endif