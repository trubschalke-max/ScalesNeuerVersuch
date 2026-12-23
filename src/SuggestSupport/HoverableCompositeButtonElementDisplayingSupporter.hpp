#ifndef HOVERABLECOMPOSITEBUTTONELEMENTDISPLAYINGSUPPORTER_H
#define HOVERABLECOMPOSITEBUTTONELEMENTDISPLAYINGSUPPORTER_H
#pragma once

#include "SuggestSupport/DisplayingSupporter.hpp"
#include "ObjectData.hpp"

class HoverableCompositeButtonElement;

class HoverableCompositeButtonElementDisplayingSupporter: public DisplayingSupporter
{
private:
    HoverableCompositeButtonElement* m_element;
protected:
public:
    HoverableCompositeButtonElementDisplayingSupporter(HoverableCompositeButtonElement* element);
    virtual ~HoverableCompositeButtonElementDisplayingSupporter();
    virtual ErrorCode m_changeDisplayingDueTo(const SDL_Event& event) override; //The expected results are either NOTHING_HAPPENED or MERELY_VISUAL_IMPLICATIONS.
    virtual bool m_isRelevantForDisplaying(const SDL_Event& event) override; 
    virtual ErrorCode m_updateDisplaying() override; //This redirects to the refreshing of buttons' activeness.
    virtual bool m_needsFullRefresh() const; //This function should return true if a full refresh of the displaying is needed, false otherwise. This especially accounts for different version numbers of the associated element data.
};

typedef HoverableCompositeButtonElementDisplayingSupporter CompSupp;

#endif