#include <gtest/gtest.h>

/*
    std::vector<ObjectData::ScaleValue> suggestions;
    for(int i = 0; i < 3; ++i){
        auto scaleValue = ObjectData::ScaleValue(ObjectData::ScaleValue::SCALE_1);
        suggestions.push_back(scaleValue);
    }
    int suggestionIndex = 0;
    for(const auto& suggestion : suggestions){
        m_suggestionQueue.push_front(std::make_unique<Suggestor::Suggestion>(Suggestor::Suggestion::None()));
        m_suggestionQueue.front()->scaleSelection = std::make_unique<ObjectData::ScaleValue>(suggestion);
        m_suggestionQueue.front()->applicability = Suggestor::Suggestion::ApplicabilityType::ONCE;
        m_suggestionQueue.front()->radicality = Suggestor::Suggestion::Radicality::PARTIAL_CHANGE_ONLY;
        m_suggestionQueue.front()->playerID = PlayerID::PLAYER_1;
        m_suggestionQueue.front()->target = static_cast<ObjectData::GameObjectID>(m_players.size() + suggestionIndex++); //This should hopefully work. It is, of course, a very temporary solution. I don't know how to determine the target IDs of the scale elements.
                m_suggestionQueue.push_front(std::make_unique<Suggestor::Suggestion>(Suggestor::Suggestion::None()));
        m_suggestionQueue.front()->scaleSelection = std::make_unique<ObjectData::ScaleValue>(ObjectData::ScaleValue::SCALE_COMMIT);
        m_suggestionQueue.front()->applicability = Suggestor::Suggestion::ApplicabilityType::ONCE;
        m_suggestionQueue.front()->radicality = Suggestor::Suggestion::Radicality::PARTIAL_CHANGE_ONLY;
        m_suggestionQueue.front()->playerID = PlayerID::PLAYER_1;
        m_suggestionQueue.front()->target = static_cast<ObjectData::GameObjectID>(m_players.size() + suggestionIndex++); //This should hopefully work. It is, of course, a very temporary solution. I don't know how to determine the target IDs of the scale elements.
    }
    m_suggestionQueue.push_front(std::make_unique<Suggestor::Suggestion>(Suggestor::Suggestion::None()));
    m_suggestionQueue.front()->applicability = Suggestor::Suggestion::ApplicabilityType::ONCE;
    m_suggestionQueue.front()->radicality = Suggestor::Suggestion::Radicality::PARTIAL_CHANGE_ONLY;
    m_suggestionQueue.front()->playerID = PlayerID::PLAYER_2;
    m_suggestionQueue.front()->selectedWordValue = std::make_unique<ObjectData::ExplainableSetValue>(ObjectData::ExplainableSetValue::EXSET_13);
     m_suggestionQueue.push_front(std::make_unique<Suggestor::Suggestion>(Suggestor::Suggestion::None()));
    m_suggestionQueue.front()->applicability = Suggestor::Suggestion::ApplicabilityType::ONCE;
    m_suggestionQueue.front()->radicality = Suggestor::Suggestion::Radicality::PARTIAL_CHANGE_ONLY;
    m_suggestionQueue.front()->playerID = PlayerID::PLAYER_2;
    m_suggestionQueue.front()->selectedWordValue = std::make_unique<ObjectData::ExplainableSetValue>(ObjectData::ExplainableSetValue::EXSET_14);
*/