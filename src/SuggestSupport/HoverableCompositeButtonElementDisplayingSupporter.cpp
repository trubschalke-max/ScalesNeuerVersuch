#include <algorithm>
#include "HoverableCompositeButtonElement.hpp"
#include "SuggestSupport/HoverableCompositeButtonElementDisplayingSupporter.hpp"

HoverableCompositeButtonElementDisplayingSupporter::HoverableCompositeButtonElementDisplayingSupporter(HoverableCompositeButtonElement* el): DisplayingSupporter(el), m_element(el)
{

}

HoverableCompositeButtonElementDisplayingSupporter::~HoverableCompositeButtonElementDisplayingSupporter()
{

}

bool CompSupp::m_isRelevantForDisplaying(const SDL_Event& event){//This assumes that the buttons do not intersect, and that any event handled by a suggestion machinery will not be included here.
    auto& buttons = m_element->m_buttons;
    if(std::find_if(buttons.begin(), buttons.end(), [&event](auto& el){
        return el->m_relevanceOf(event) == GameObject::RELEVANT;
    }) != buttons.end())
        return false;
    if(std::find_if(buttons.begin(), buttons.end(), [&event](auto& el){
        return el->m_relevanceOf(event) == GameObject::RELEVANT_FOR_DISPLAYING;
    }) != buttons.end())
        return true;
    return false;
}

ErrorCode CompSupp::m_changeDisplayingDueTo(const SDL_Event& event){
    ErrorCode error = ErrorCode::NOTHING_HAPPENED; 
    if(!m_element->m_showHoveredState()){
        return error;
    }
    for(auto& button: m_element->m_buttons){
        if(button->m_relevanceOf(event) == GameObject::RELEVANT_FOR_DISPLAYING){
            ErrorCode rawEC = button->m_changeDisplayingDueTo(event);
            if(rawEC == ErrorCode::NOT_ACTUALLY_CLICKED)
                rawEC = ErrorCode::NOTHING_HAPPENED;
            ErrorHandling::checkForErrorStandardHierarchy(rawEC, error);
        }    
    }
    return error;
}

ErrorCode CompSupp::m_updateDisplaying(){
    ErrorCode rawEC = ErrorCode::OK;
    if(m_needsFullRefresh()){
        if(m_element->m_versionOfData() == ObjectData::VersionNumber::ERROR_VERSION){
            return ErrorCode::INVALID_VERSION;
        }
        checkForError(m_element->m_createButtons(), rawEC);
    }
    else{
        checkForError(m_element->m_refreshButtonsActiveness(), rawEC);
    }
    if(rawEC != ErrorCode::OK)
        return rawEC;
    return ErrorCode::MERELY_VISUAL_IMPLICATIONS;
}

bool CompSupp::m_needsFullRefresh() const{
    return !match(m_element->m_versionOfData(), m_versionAtLastRefresh);
}


