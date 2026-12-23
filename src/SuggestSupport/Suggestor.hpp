#ifndef SUGGESTOR_H
#define SUGGESTOR_H

#pragma once
#include "ObjectData.hpp"
#include <memory>
#include <optional>
#include <functional>
#include "ErrorCode.hpp"
#include <vector>
#include "nlohmann/json_fwd.hpp"

class GameObject;
class ButtonElement;

class Suggestor
{
public://Note: Any suggestion should be safe to be applied by multiple game objects. If one solitary change is meant to be made, subsequent putting into effect shall be able to return NOTHING_HAPPENED and not do any damage.
        //Second note: In order to generate a safe suggestion, consider ApplicabilityType, PlayerID, Radicality. When inventing new kinds of suggestion items, keep track of the empty() method and ensure it accurately reflects whether the suggestion is effectively empty. Or maybe use some kind of dependency ingestion I don't know yet.
    struct Suggestion{
        enum ApplicabilityType{ONCE = 1, MULTIPLE = -1, ERROR = -2};
        enum Radicality{NOTHING_AT_ALL, PARTIAL_CHANGE_ONLY, FULL_CHANGE};
        ApplicabilityType applicability = ApplicabilityType::ONCE;
        ObjectData::PlayerID playerID = ObjectData::PlayerID::PLAYER_NONE;
        std::optional<ObjectData::Activeness> activeness; //This shall replace std::optionals. Unfortunately, my cpp standard is not as high.
        std::optional<ObjectData::ScaleData> scaleData; //This shall only be used for full radicality, from now on. 
        std::optional<std::vector<ObjectData::Explainable>> explainables;
        std::optional<ObjectData::ScaleSelection> scaleSelection; //This shall only be used for selection only radicality, from now on. 
        std::optional<ObjectData::ExplainableSetValue> selectedWordValue;
        bool m_empty() const;
        static Suggestion None(){ return Suggestion{};}
        ErrorCode certainlyKnownError = ErrorCode::OK; 
        ErrorCode m_validate() const; //Validates the suggestion. Returns an appropriate error code if the suggestion is invalid. It returns certainlyKnownError if that is neither set nor part of ErrorHandling::standardErrorHierarchy().
        Radicality radicality = Radicality::NOTHING_AT_ALL; 
        ObjectData::GameObjectID target = ObjectData::GameObjectID::ANY_GAME_OBJECT_ID; //This can be used together with full radicality to indicate the specific game object affected by the suggestion. But in particular, it allows for safe identification without relying on raw pointers; and it is important for an activeness suggestion.
        int pointsIncrease = 0;
    };
private: 
    GameObject* const m_associatedObject;
protected:
    GameObject* const m_AssociatedObject(){return m_associatedObject;}
    virtual Suggestion m_suggestForRelevantEvent(const SDL_Event& event); //The default behavior will be to return an empty suggestion.
    Suggestor::Suggestion::Radicality m_standardRadicality = Suggestor::Suggestion::Radicality::PARTIAL_CHANGE_ONLY;
    virtual Suggestion::Radicality m_determineRadicality(const SDL_Event& event); //The default behavior will be only to return m_standardRadicality.

public:
    Suggestor(GameObject* obj);
    virtual ~Suggestor();
    Suggestion m_suggestFor(const SDL_Event& event); //This checks for relevance and redirects to m_suggestForRelevantEvent().
    virtual bool m_isRelevantForSuggesting(const SDL_Event& event); //The default behavior will be to always return false.
};

using OptionalSuggestion = std::optional<std::reference_wrapper<const Suggestor::Suggestion>>;

std::string toString (const Suggestor::Suggestion::ApplicabilityType& applicability);
std::string toString (const Suggestor::Suggestion::Radicality& radicality);
nlohmann::json to_json(const Suggestor::Suggestion::ApplicabilityType& applicability);
nlohmann::json to_json(const Suggestor::Suggestion::Radicality& radicality);
nlohmann::json to_json(const Suggestor::Suggestion& suggestion);
std::string toString (const Suggestor::Suggestion& suggestion);

#endif