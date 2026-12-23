#ifndef SCALESET_H
#define SCALESET_H
#pragma once

#include <map>
#include "Scale.hpp"
#include <memory>
#include "nlohmann/json_fwd.hpp"

class RandomWordRetriever;

struct WordPair;

class ScaleSet //From now on, this class will manage a collection of Scale objects based on the provided ScaleSetDataRecipe. The round will hold one ScaleSet.
{
public:
    enum ScaleType //Maybe, I have to extend this by further information, like mutability or topics.
    {
        RANDOM_PAIR, OPPOSITE
    };
    enum class Topic
    {
        GENERAL = 0, OPPOSITES = 1
    };
    static Topic toTopic(ScaleType type);
    static bool isPairType(ScaleType type); // Returns true if the associated word pool contains pairs of words
    struct ScaleRecipe{
        ScaleType type;
        ObjectData::ScaleValue maxValue;
        ObjectData::ScaleValue minValue;
        //Mutability data?
    };
    struct ScaleSetDataRecipe{
        //Consider above-below string pairs for scales. They may be lexical opposites of each other, or not.
        std::vector<ScaleRecipe> scales;
        ScaleSetDataRecipe() = default; // Default constructor
        ScaleSetDataRecipe(std::map<ScaleType, int>, ObjectData::ScaleValue maxValue = ObjectData::ScaleValue::SCALE_CANONICAL_END, ObjectData::ScaleValue minValue = ObjectData::ScaleValue::SCALE_CANONICAL_START);
    };
    struct WordPairForScale
    {
        std::string above;
        std::string below;
        WordPairForScale(const WordPair& wp);
    };
private:
    std::vector<std::unique_ptr<Scale>> m_scales;
    std::vector<Scale*> m_rawScales;

public:
    ScaleSet(std::vector<std::unique_ptr<Scale>>&& scales);
    ~ScaleSet();
    const std::vector<Scale*>& m_getRawScales() const { return m_rawScales; }
    friend nlohmann::json to_json(const ScaleSet& scaleSet);
};

std::string toString(ScaleSet::Topic topic);//The standard string representation for ScaleSet topics. Normally, this will return a string like "SCALETopicGeneral" or "SCALETopicOpposites".
std::string toString(ScaleSet::ScaleType type);
nlohmann::json to_json(const ScaleSet::ScaleType& type);
nlohmann::json to_json(const ScaleSet::Topic& topic);
nlohmann::json to_json(const ScaleSet& scaleSet);

#endif