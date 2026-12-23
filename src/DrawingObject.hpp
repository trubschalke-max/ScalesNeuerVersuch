#ifndef DRAWINGOBJECT_H
#define DRAWINGOBJECT_H
#pragma once

#include "ErrorCode.hpp"
#include "SDL2/SDL.h"
#include <vector>
#include "SuggestSupport/Suggestor.hpp"
#include "sdltypes.h"

class DrawingObject{
public: 
    enum class EventAcceptance{NONE, ONE, MANY};
    enum class ShallNotDrawToleranceMode{TOLERATE_SHALL_NOT_DRAW = 1, TOLERATE_RENDERER_NULL = 2, TOLERATE_NOTHING = 0, TOLERATE_SHALL_NOT_DRAW_AND_RENDERER_NULL = 3}; //Specifies how the drawing object should handle situations where it shall not draw.
    enum DrawingID{
        DRAWING_ID_UNDEFINED = -1, ALL_DRAWINGS = -2, DEFINED_BY_WINDOW_ID = -3
    };
    struct DrawingEvent{
        SDL_Event event;
        DrawingID drawingID = DrawingID::DEFINED_BY_WINDOW_ID;
    };

protected:
    ShallNotDrawToleranceMode m_mode = ShallNotDrawToleranceMode::TOLERATE_SHALL_NOT_DRAW | ShallNotDrawToleranceMode::TOLERATE_RENDERER_NULL;
    DrawingID m_drawingID = DrawingID::DEFINED_BY_WINDOW_ID;

public:
    DrawingObject();
    virtual ~DrawingObject();

    virtual ErrorCode m_draw() = 0;
    virtual ErrorCode m_handleEvent(const DrawingEvent& event, ErrorList whatCanIIgnore = ErrorHandling::standardErrorHierarchy()) = 0; //The default behavior is to return NOTHING_HAPPENED; or if events are accepted, to backwardsly iterate through the queue and stop when the first object has not returned NOTHING_HAPPENED.
    virtual ErrorCode m_renderPresent() = 0; //This should call SDL_RenderPresent on the associated renderer(s).
    virtual void m_setAcceptsEvents(EventAcceptance ea) = 0; //In the composite drawing, all contained objects should have their event acceptance set accordingly.
    virtual OptionalSuggestion m_retrieveSuggestion() = 0;
    virtual ErrorCode m_resetSuggestion() = 0; //The main values are OK if there was one; and NOTHING_HAPPENED if there was none.
    virtual ErrorCode m_handleValidSuggestion(const Suggestor::Suggestion& suggestion) = 0; //Redirects the suggestion to the drawings, in case it's a compositedrawing.
    virtual ErrorCode m_updateDisplayingEverywhere() = 0; //This will update the displaying of all contained drawings or game objects.
    virtual bool m_isAssociatedWithEvent(const DrawingEvent& event) const; //The default behavior is checking if the drawing object is associated with the given event based on its drawingID (unless it is DEFINED_BY_WINDOW_ID). In that case, an exception is made and the association is determined by the window ID. CompositeDrawings should override this to check their contained objects as well. Drawings should override this to check the window ID case first.

};

#endif