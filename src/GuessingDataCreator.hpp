#ifndef GUESSINGDATACREATOR_H
#define GUESSINGDATACREATOR_H
#pragma once

#include "ScaleSet.hpp"
#include "ExplainableSet.hpp"
class RandomWordRetriever;

class GuessingDataCreator
{
private:
    std::unique_ptr<ScaleSet::ScaleSetDataRecipe> m_standardScaleSetDataRecipe;
    std::unique_ptr<ExplainableSet::ExplainableSetDataRecipe> m_standardExplainableSetDataRecipe;
    RandomWordRetriever* m_randomWordRetriever; //This is a pointer to a RandomWordRetriever instance, which is used to acquire word pairs for scales. It is assumed that this pointer is valid and points to an initialized RandomWordRetriever object.
    std::vector<int> m_createCorrectValuesIntVector(const ExplainableSet::ExplainableSetDataRecipe* recipe); //This creates a vector of correct values based on the explainable set data recipe. The recipe must not be null, otherwise an exception will be thrown. The output of this function will be in ascending order.

public:
    GuessingDataCreator(RandomWordRetriever* randomWordRetriever);
    ~GuessingDataCreator();
    std::unique_ptr<ExplainableSet> m_createExplainableSet(const ExplainableSet::ExplainableSetDataRecipe* = nullptr); //This uses the explainable set data recipe to create an explainable set. If the recipe is not provided, the standard explainable set data recipe will be used.
    std::unique_ptr<ScaleSet> m_createScaleSet(const ScaleSet::ScaleSetDataRecipe* = nullptr); //This uses the scale set data recipe to create a scale set. If the recipe is not provided, the standard scale set data recipe will be used.
    std::unique_ptr<Scale> m_createScale(const ScaleSet::ScaleRecipe& recipe); //This uses the scale recipe to create a scale.
    ScaleSet::WordPairForScale m_acquireWordPair(ScaleSet::ScaleType type); //This will acquire a word pair for the given scale type. It will use the scale set data recipe to determine the appropriate word pair.
    void m_setRandomWordRetriever(RandomWordRetriever* randomWordRetriever){m_randomWordRetriever = randomWordRetriever;} //This sets the RandomWordRetriever instance to be used for acquiring word pairs. It is assumed that this pointer is valid and points to an initialized RandomWordRetriever object.
    void m_setStandardScaleSetDataRecipe(std::unique_ptr<ScaleSet::ScaleSetDataRecipe> recipe){m_standardScaleSetDataRecipe = std::move(recipe);} //This sets the standard scale set data recipe to be used for creating scale sets.
    void m_setStandardExplainableSetDataRecipe(std::unique_ptr<ExplainableSet::ExplainableSetDataRecipe> recipe){m_standardExplainableSetDataRecipe = std::move(recipe);} //This sets the standard explainable set data recipe to be used for creating explainable sets.
    std::vector<ObjectData::ExplainableSetValue> m_createCorrectValuesVector(const ExplainableSet::ExplainableSetDataRecipe* recipe); //This creates a vector of correct values based on the explainable set data recipe. The recipe must not be null, otherwise an exception will be thrown. The output of this function will be in ascending order.
    RandomWordRetriever* m_RandomWordRetriever() const { return m_randomWordRetriever; } //Returns the current RandomWordRetriever instance being used.

};


#endif