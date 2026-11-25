#include "GuessingDataCreator.hpp"
#include "RandomWordRetriever.hpp"
#include <iostream>
#include <algorithm>

using ScaleType = ScaleSet::ScaleType;

GuessingDataCreator::GuessingDataCreator(RandomWordRetriever* r)
    : m_randomWordRetriever(r)
{
    
}

GuessingDataCreator::~GuessingDataCreator()
{

}

ScaleSet::WordPairForScale GuessingDataCreator::m_acquireWordPair(ScaleSet::ScaleType type){//This assumes that m_randomWordRetriever is properly set, has loaded and can provide a word pair for the given scale type.
    WordPair wordPair;
    ErrorCode error;
    if(!m_randomWordRetriever)
        throw std::runtime_error("RandomWordRetriever is not set");
    std::string topicString = toString(ScaleSet::toTopic(type));
    bool isPair = ScaleSet::isPairType(type);
    if(!isPair){
        error = m_randomWordRetriever->m_retrieve(topicString, wordPair.first);
        if(error != ErrorCode::OK)
            throw std::runtime_error("Failed to retrieve word for non-pair scale type");
        error = m_randomWordRetriever->m_retrieve(topicString, wordPair.second);
        if(error != ErrorCode::OK)
            throw std::runtime_error("Failed to retrieve word for non-pair scale type");
        return ScaleSet::WordPairForScale{wordPair};
    }
    else {
        error = m_randomWordRetriever->m_retrievePair(topicString, wordPair);
        if(error != ErrorCode::OK){
            std::cout << "Error at m_retrievePair for topic: " << topicString << std::endl;
            throw std::runtime_error("Failed to retrieve word pair");
        }
        return ScaleSet::WordPairForScale{wordPair};
    }       
}


std::unique_ptr<Scale> GuessingDataCreator::m_createScale(const ScaleSet::ScaleRecipe& recipe)
{
    if(!m_randomWordRetriever)
        throw std::runtime_error("RandomWordRetriever is not set");
    //Load the word pool for the scale's topic.
    std::string topicString = toString(ScaleSet::toTopic(recipe.type));
    ErrorCode error = ErrorCode::OK;
    checkForError(m_randomWordRetriever->m_loadWordPool(topicString), error);
    if(error != ErrorCode::OK)
        throw std::runtime_error("Failed to load word pool for scale's topic");
        
    ScaleSet::WordPairForScale wordPairForScale = m_acquireWordPair(recipe.type);
    ObjectData::ScaleData scaleData{wordPairForScale.above, wordPairForScale.below};
    scaleData.maxValue = recipe.maxValue;
    scaleData.minValue = recipe.minValue;
    return std::make_unique<Scale>(scaleData);
}

std::unique_ptr<ScaleSet> GuessingDataCreator::m_createScaleSet(const ScaleSet::ScaleSetDataRecipe* recipe){
    if(!recipe)
        recipe = m_standardScaleSetDataRecipe.get();
    std::vector<std::unique_ptr<Scale>> scales;
    for(const auto& scaleRecipe : recipe->scales){
        scales.push_back(m_createScale(scaleRecipe));
    }
    return std::make_unique<ScaleSet>(std::move(scales));
}

std::unique_ptr<ExplainableSet> GuessingDataCreator::m_createExplainableSet(const ExplainableSet::ExplainableSetDataRecipe* recipe){
    if(!recipe)
        recipe = m_standardExplainableSetDataRecipe.get();
    if(!m_randomWordRetriever)
        throw std::runtime_error("RandomWordRetriever is not set");
        
    std::vector<std::string> words;
    //Retrieve the words for the explainable set.
    std::string topicString = toString(recipe->topic);
    ErrorCode error = ErrorCode::OK;
    checkForError(m_randomWordRetriever->m_loadWordPool(topicString), error);
    if(error != ErrorCode::OK)
        throw std::runtime_error("Failed to load word pool");
        
    std::map<std::string, int> wordCountMap;
    wordCountMap[topicString] = recipe->wordCount;
    error = m_randomWordRetriever->m_retrieve(wordCountMap, words);
    if(error != ErrorCode::OK)
        throw std::runtime_error("Failed to retrieve words for explainable set");
    return std::make_unique<ExplainableSet>(words, m_createCorrectValuesVector(recipe));
}

std::vector<int> GuessingDataCreator::m_createCorrectValuesIntVector(const ExplainableSet::ExplainableSetDataRecipe* recipe){
//This creates a list of unique correct values, making use of recipe->correctCount, with the range determined by recipe->wordCount. 
//Strategy: Iteratively select unique correct indices. A new index is, virtually, randomly chosen from every element not yet selected as correct. 
//For that, we're making use of the equation (i-th non-correct value) = i + number of already correct indices that are lower or equal.
    std::vector<int> correctValues;
    if(!recipe)
        throw std::invalid_argument("Recipe cannot be null");
    if(recipe->correctCount >= recipe->wordCount)
        throw std::invalid_argument("Correct count cannot be greater than or equal to word count");
    if(recipe->correctCount <= 0)
        throw std::invalid_argument("Correct count must be greater than zero");
    //Randomly select correct values based on the recipe.
    auto& randomGenerator = m_randomWordRetriever->m_RandomEngine();

    for(int i = 0; i < recipe->correctCount; ++i){
        std::uniform_int_distribution<int> distribution(0, recipe->wordCount - 1 - i);
        int index = distribution(randomGenerator);
        // Ensure the index is unique among already correct indices
        auto it = std::lower_bound(correctValues.begin(), correctValues.end(), index);
        correctValues.insert(it, index + std::distance(correctValues.begin(), it)); //This adjusts the index by the number of already correct indices that are lower.
    }
    return correctValues;
}

std::vector<ObjectData::ExplainableSetValue> GuessingDataCreator::m_createCorrectValuesVector(const ExplainableSet::ExplainableSetDataRecipe* recipe){
    std::vector<int> correctValues = m_createCorrectValuesIntVector(recipe);
    std::vector<ObjectData::ExplainableSetValue> result(correctValues.size());
    std::transform(correctValues.begin(), correctValues.end(), result.begin(), [](int value){ return static_cast<ObjectData::ExplainableSetValue>(value); });
    return result;
}

