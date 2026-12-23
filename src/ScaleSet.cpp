#include "ScaleSet.hpp"
#include "RandomWordRetriever.hpp"

ScaleSet::ScaleSet(std::vector<std::unique_ptr<Scale>>&& scales)
    : m_scales(std::move(scales))
{
    for (const auto& scale : m_scales) {
        m_rawScales.push_back(scale.get());
    }
}

ScaleSet::WordPairForScale::WordPairForScale(const WordPair& wp)
    : above(wp.first), below(wp.second)
{
}

ScaleSet::~ScaleSet()
{

}

ScaleSet::ScaleSetDataRecipe::ScaleSetDataRecipe(std::map<ScaleType, int> scaleCounts, ObjectData::ScaleValue maxValue, ObjectData::ScaleValue minValue)
{
    for (const auto& pair : scaleCounts) {
        auto type = pair.first;
        auto count = pair.second;
        for (int i = 0; i < count; ++i) {
            scales.push_back(ScaleRecipe{type, maxValue, minValue});
        }
    }
}

ScaleSet::Topic ScaleSet::toTopic(ScaleType type)
{
    switch(type) {
        case OPPOSITE: return Topic::OPPOSITES;
        case RANDOM_PAIR: return Topic::GENERAL;
        default: throw std::invalid_argument("Unsupported scale type");
    }
}

bool ScaleSet::isPairType(ScaleType type)
{
    switch(type) {
        case OPPOSITE: return true;
        case RANDOM_PAIR: return false;
        default: throw std::invalid_argument("Unsupported scale type");
    }
}

std::string toString(ScaleSet::Topic topic){
    switch(topic) {
        case ScaleSet::Topic::GENERAL: return "SCALETopicGeneral";
        case ScaleSet::Topic::OPPOSITES: return "SCALETopicOpposites";
        default: throw std::invalid_argument("Unsupported topic");
    }
}

std::string toString(ScaleSet::ScaleType type){
    switch(type) {
        case ScaleSet::ScaleType::RANDOM_PAIR: return "SCALETypeRandomPair";
        case ScaleSet::ScaleType::OPPOSITE: return "SCALETypeOpposite";
        default: throw std::invalid_argument("Unsupported scale type");
    }
}
