#ifndef GAME_OBJECT
#define GAME_OBJECT

#include<SDL2/SDL.h>
#include "ErrorCode.hpp"
#include "SuggestSupport/Suggestor.hpp"
#include "SuggestSupport/DisplayingSupporter.hpp"
#include "sdltypes.h"

class GameObject{
public:
    enum Layer{DEFAULT_LAYER = 0};
    //DI
    enum class HandlingMode{DO_NOTHING, DISPLAY_ONLY = 1, DISPLAY = DISPLAY_ONLY, SUGGEST = 2, APPLY = 8, DISPLAY_AND_APPLY = DISPLAY | APPLY, DIRECT_SUGGESTION_HANDLING = 16, DRAW = 32};
    enum Relevance{IRRELEVANT, RELEVANT_FOR_DISPLAYING = (int) HandlingMode::DISPLAY, RELEVANT = (int)HandlingMode::SUGGEST};
    enum{POSITION_UNDEFINED = -2000};
    enum Longevity{PERMANENT, ONE_ROUND_LONG};
private: 
    Relevance m_relevanceToUse(HandlingMode mode, Relevance relevance);
protected: 
    ObjectData::GameObjectID m_id = ObjectData::GameObjectID::DUMMY_GAME_OBJECT_ID;
    Longevity m_longevity = ONE_ROUND_LONG;
    int m_x = POSITION_UNDEFINED;
    int m_y = POSITION_UNDEFINED;
    Layer m_layer;
    std::unique_ptr<Suggestor> m_suggestor;
    std::unique_ptr<DisplayingSupporter> m_displayingSupporter;
    HandlingMode m_mode = HandlingMode::DO_NOTHING;
    Suggestor::Suggestion m_currentSuggestion;
    ObjectData::PlayerID m_playerID = ObjectData::PlayerID::PLAYER_NONE;
public:
    GameObject(ObjectData::PlayerID playerID, int x, int y, Layer layer = DEFAULT_LAYER);
    GameObject(GameObject&&) = default;
    virtual ~GameObject();
    virtual ErrorCode m_draw(SDL_Renderer* renderer) = 0; //This may be unsafe to call from outside. Use m_drawIfShallDrawAtAll() instead.
    ErrorCode m_drawIfShallDrawAtAll(SDL_Renderer* renderer); //This will only call m_draw() if the DRAW flag of m_mode is set. If the DRAW flag is not set, it will return SHALL_NOT_DRAW. If m_draw() fails, it will return the corresponding error code. If renderer is nullptr, it will return SDL_RENDERER_NULL.
    virtual bool m_isHitBy(int x, int y) = 0;
    ErrorCode m_handleEvent(const SDL_Event& e); //This redirects to m_changeDisplayingDueTo() or m_suggestFor(), possibly combined with m_putIntoEffect(), based on m_relevanceOf(). On direct handling, the suggestion made will be reset. In the future, I might save it in some kind of logging system.
    int m_X(){return m_x;}
    int m_Y(){return m_y;}
    int m_Layer(){return m_layer;}
    Suggestor::Suggestion m_suggestFor(const SDL_Event& event); //This redirects to the suggestor's m_suggestFor(), and puts the playerID into the suggestion.
    ErrorCode m_changeDisplayingDueTo(const SDL_Event& event); //The expected results are either NOTHING_HAPPENED or MERELY_VISUAL_IMPLICATIONS.
    Relevance m_relevanceOf(const SDL_Event& event);
    virtual ErrorCode m_putIntoEffect(const Suggestor::Suggestion& suggestion); //The default behavior is to throw an exception because this should not have been called in the default case. It is expected from any implementation that display upgrades are being triggered by this function.
    virtual ErrorCode m_resetSuggestion();
    const Suggestor::Suggestion& m_CurrentSuggestion(){return m_currentSuggestion;}
    virtual void m_setPosition(int x, int y){m_x = x; m_y = y;} //When created by the factory, the initial position is not yet clear. Thus, a setter is needed. The virtuality comes from the fact that certain objects consist of many subobjects.
    virtual bool m_isRelevant(const Suggestor::Suggestion& suggestion){return false;}//A, say, explainablesetelement should not deal with a scales related suggestion.
    static std::vector<int> s_sdlEventTypesRelevantForGameObjects();
    void m_setHandlingMode(HandlingMode mode){m_mode = mode;}
    auto m_HandlingMode(){return m_mode;}
    ErrorCode m_updateDisplaying(); //This redirects to the displaying supporter's m_updateDisplaying().
    Longevity m_Longevity(){return m_longevity;}
    void m_setLongevity(Longevity longevity){m_longevity = longevity;}
    void m_setID(ObjectData::GameObjectID id){m_id = id;}
    ObjectData::GameObjectID m_ID(){return m_id;}
    void m_setDrawAtAll(bool drawAtAll){if(drawAtAll) m_mode = m_mode | HandlingMode::DRAW; else m_mode = m_mode & (~HandlingMode::DRAW);}

    friend class Player;

};

inline std::string toString(GameObject::HandlingMode mode){
    std::string result;
    // Do the same with the templates from sdlytypes.h, Copilot!
    if(containsFlags(mode, GameObject::HandlingMode::DISPLAY_ONLY)) result += "DISPLAY_ONLY|";
    if(containsFlags(mode, GameObject::HandlingMode::SUGGEST)) result += "SUGGEST|";
    if(containsFlags(mode, GameObject::HandlingMode::DIRECT_SUGGESTION_HANDLING)) result += "DIRECT_SUGGESTION_HANDLING|";
    if(containsFlags(mode, GameObject::HandlingMode::APPLY)) result += "APPLY|";
    if(containsFlags(mode, GameObject::HandlingMode::DISPLAY_AND_APPLY)) result += "DISPLAY_AND_APPLY|";
    if(result.empty()) result = "UNKNOWN: " + std::to_string(static_cast<int>(mode));
    else result.pop_back(); // Remove the trailing '|'
    return result;
}

inline std::string toString(GameObject::Relevance relevance){
    switch(relevance){
        case GameObject::RELEVANT: return "RELEVANT";
        case GameObject::RELEVANT_FOR_DISPLAYING: return "RELEVANT_FOR_DISPLAYING";
        case GameObject::IRRELEVANT: return "IRRELEVANT";
        default: return "UNKNOWN: " + std::to_string(static_cast<int>(relevance));
    }
}

inline bool operator>=(GameObject::Relevance lhs, GameObject::Relevance rhs){
    return static_cast<int>(lhs) >= static_cast<int>(rhs);
}
inline bool operator<(GameObject::Relevance lhs, GameObject::Relevance rhs){return static_cast<int>(lhs) < static_cast<int>(rhs);}

#endif