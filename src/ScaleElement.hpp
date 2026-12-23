#ifndef SCALEELEMENT_H
#define SCALEELEMENT_H

#pragma once

#include "Scale.hpp"
#include "HoverableButtonElement.hpp"
#include "HoverableCompositeButtonElement.hpp"
#include "SuggestSupport/HoverableButtonElementDisplayingSupporter.hpp"
#include <vector>

#define FURTHER_SCALE_BUTTONS_COUNT 2

class ScaleElement: public HoverableCompositeButtonElement //Currently, there is an assumption being relied on that SCALE_COMMIT (and SCALE_UNDO) are outside the range of standard scale values.
{
private:
    Scale* m_associatedScale;
    ErrorCode m_createButtons() override;
    int m_buttonIndexFor(ObjectData::ScaleValue val);
    ObjectData::Activeness m_figureOutActiveness(ObjectData::ScaleValue whatFor);
    ErrorCode m_handleScaleValueSuggestion(ObjectData::ScaleValue selectedValue); //This is a private function which assumes validity, and directs to Scale::m_select(), Scale::m_commit() or Scale::m_undo() if SCALE_COMMIT or SCALE_UNDO is selected. (Which do, in general, NOT equate to SCALE_STANDARD_COMMIT or SCALE_STANDARD_UNDO.) It does not refresh the buttons' activeness.
    bool m_isForExplainingPlayer;

    ErrorCode m_handleScaleDataSuggestion(const ObjectData::ScaleData& newData); //This is a private function which assumes validity, and replaces the entire scale with the new data. It does not refresh the buttons' activeness, but the displaying supporter should be notified to perform a full refresh.
protected:
    bool m_showHoveredState() override;

public:
    ScaleElement(ObjectData::PlayerID playerID, int x, int y, Scale* scale, Layer layer = Layer::DEFAULT_LAYER, HandlingMode handlingMode = HandlingMode::DISPLAY | HandlingMode::DRAW);
    virtual ~ScaleElement();

    
    ObjectData::ScaleValue m_valueAt(int x, int y); //This function recognizes the commit button and the undo button. If the value does not belong to a button, DUMMY_VALUE is being returned.
    int m_Width(){return 200;} //Some value for later revisiting
    int m_HeightPerElement(){return 30;} //Some value for later revisiting
    ErrorCode m_refreshButtonsActiveness() override;
    virtual ErrorCode m_putIntoEffect(const Suggestor::Suggestion& suggestion);
    bool m_isRelevant(const Suggestor::Suggestion& suggestion) override;
    ObjectData::VersionNumber m_versionOfData() const override; //Returns the version number of the associated scale's data.

    friend class ScaleElementDisplayingSupporter;
    friend class ScaleElementSuggestor;

    static ColorSet s_standardColors();
};

std::string toString (ObjectData::ScaleValue s);

class InvalidSelection: public std::exception{
public:
    ObjectData::ScaleValue s;
    InvalidSelection(ObjectData::ScaleValue ps): s(ps){}
    const char* what(){std::string str = "Invalid selection: " + toString(s); return str.c_str();}
};

#endif