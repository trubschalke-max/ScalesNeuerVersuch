#include "DrawingObject.hpp"
#include "sdltypes.h"

DrawingObject::DrawingObject()
{

}

DrawingObject::~DrawingObject()
{

}

bool DrawingObject::m_isAssociatedWithEvent(const DrawingEvent& event) const
{
    if(m_drawingID == DrawingID::ALL_DRAWINGS)
        return true;
    if(m_drawingID == DrawingID::DEFINED_BY_WINDOW_ID)
        throw std::runtime_error("DrawingObject has DEFINED_BY_WINDOW_ID drawingID; cannot determine association without window ID (or associated window).");
    return m_drawingID == event.drawingID;
}