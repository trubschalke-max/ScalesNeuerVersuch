#ifndef ROUNDSUGGESTIONVALIDATOR_H
#define ROUNDSUGGESTIONVALIDATOR_H
#pragma once

#include "SuggestSupport/Suggestor.hpp"

class Round;

class RoundSuggestionValidator
{
private:
    Round* m_round;
public:
    ErrorCode m_validateScaleSelection(const Suggestor::Suggestion& suggestion);
    ErrorCode m_validateWordSelection(const Suggestor::Suggestion& suggestion);
    ErrorCode m_validateScaleData(const Suggestor::Suggestion& suggestion);
    ErrorCode m_validateExplainableSet(const Suggestor::Suggestion& suggestion);
    RoundSuggestionValidator(Round* round);
    ~RoundSuggestionValidator();

};

#endif