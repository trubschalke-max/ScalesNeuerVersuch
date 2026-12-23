#include "GameObject.hpp"
#include <iostream>

GameObject::GameObject(ObjectData::PlayerID playerID, int x, int y, Layer layer): m_playerID(playerID), m_x(x), m_y(y), m_layer(layer), m_suggestor(std::make_unique<Suggestor>(this)), m_displayingSupporter(std::make_unique<DisplayingSupporter>(this)){}
GameObject::~GameObject(){/*std::cout << "GameObject destroyed at (" << m_x << ", " << m_y << ")" << std::endl;*/}



ErrorCode GameObject::m_handleEvent(const SDL_Event& event){
    using HM = HandlingMode;
    ErrorCode error = ErrorCode::NOTHING_HAPPENED;
    if(!m_currentSuggestion.m_empty())
        throw std::logic_error("First take care of the current suggestion!");
    Relevance relevanceUsed = m_relevanceToUse(m_mode, m_relevanceOf(event));
    bool handled = false;
    // Make the ifs a switch
    switch(relevanceUsed){
    case RELEVANT:
        if(!containsFlags(m_mode, HM::SUGGEST))
            throw std::logic_error("SUGGEST mode not enabled but relevance is RELEVANT");
        m_currentSuggestion = m_suggestFor(event);
        if(m_currentSuggestion.certainlyKnownError != ErrorCode::OK){
            m_currentSuggestion = m_suggestFor(event);
            return ErrorCode::SOME_SUGGESTION_ERROR;
        }
        if(m_currentSuggestion.m_empty())
            return ErrorCode::NOTHING_HAPPENED;
        else if(containsFlags(m_mode, HM::DIRECT_SUGGESTION_HANDLING)){
            ErrorHandling::checkForErrorStandardHierarchy(m_putIntoEffect(m_currentSuggestion), error);
            //The suggestion can't reasonably be empty, because then the relevance should have been different. 
            ErrorHandling::checkForErrorStandardHierarchy(m_resetSuggestion(), error);
        }
        else 
            return ErrorCode::OK;
    case RELEVANT_FOR_DISPLAYING:
        ErrorHandling::checkForErrorStandardHierarchy(m_updateDisplaying(), error);
        ErrorHandling::checkForErrorStandardHierarchy(m_changeDisplayingDueTo(event), error);
        if(error == ErrorCode::OK)
            return ErrorCode::MERELY_VISUAL_IMPLICATIONS;
        else return ErrorCode::NOTHING_HAPPENED;
    case IRRELEVANT:
        return ErrorCode::NOTHING_HAPPENED;
    default:
        throw std::logic_error("Unhandled relevance in m_handleEvent: " + toString(relevanceUsed));
    }
}


GameObject::Relevance GameObject::m_relevanceOf(const SDL_Event& event){
    if(m_suggestor->m_isRelevantForSuggesting(event))
        return RELEVANT;
    if(m_displayingSupporter->m_isRelevantForDisplaying(event))
        return RELEVANT_FOR_DISPLAYING;
    return IRRELEVANT;
}

ErrorCode GameObject::m_changeDisplayingDueTo(const SDL_Event& event){
    return m_displayingSupporter->m_changeDisplayingDueTo(event);
}

Suggestor::Suggestion GameObject::m_suggestFor(const SDL_Event& event){
    auto suggestion = m_suggestor->m_suggestFor(event);
    if(!suggestion.m_empty())
        suggestion.playerID = m_playerID;
    return suggestion;
}

ErrorCode GameObject::m_putIntoEffect(const Suggestor::Suggestion& suggestion){
    if(suggestion.m_empty()){
        return ErrorCode::PUTTING_INTO_EFFECT_NOT_POSSIBLE;
    }
    throw std::logic_error("A default game object cannot put a nonempty suggestion into effect");
}

ErrorCode GameObject::m_resetSuggestion(){
    if(m_currentSuggestion.m_empty())
        return ErrorCode::NOTHING_HAPPENED;
    m_currentSuggestion = Suggestor::Suggestion::None();
    return ErrorCode::OK;
}

ErrorCode GameObject::m_updateDisplaying(){
    return m_displayingSupporter->m_updateDisplaying();
}

std::vector<int> GameObject::s_sdlEventTypesRelevantForGameObjects(){
    return {SDL_MOUSEBUTTONDOWN, SDL_MOUSEBUTTONUP, SDL_MOUSEMOTION, SDL_KEYDOWN, SDL_KEYUP};
}

ErrorCode GameObject::m_drawIfShallDrawAtAll(SDL_Renderer* renderer){
    if(!containsFlags(m_mode, HandlingMode::DRAW))
        return ErrorCode::SHALL_NOT_DRAW;
    if(renderer == nullptr)
        return ErrorCode::SDL_RENDERER_NULL;
    return m_draw(renderer);
}

GameObject::Relevance GameObject::m_relevanceToUse(HandlingMode mode, Relevance relevance){//This method translates the handling mode into the relevance to use for the current event. The SUGGEST flag takes precedence over the DISPLAY flag. But only the minimum value out of relevance and the mode-determined relevance is used. Imagine it as "the highest relevance needed by the mode, but not exceeding the relevance of the event"
    Relevance permittedRelevance = IRRELEVANT;
    using HM = HandlingMode;
    if(containsFlags(mode, HM::SUGGEST))
        permittedRelevance = RELEVANT;
    else if(containsFlags(mode, HM::DISPLAY))
        permittedRelevance = RELEVANT_FOR_DISPLAYING;
    return std::min(permittedRelevance, relevance);
}