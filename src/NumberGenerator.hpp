#ifndef NUMBERGENERATOR_H
#define NUMBERGENERATOR_H

#pragma once

#include <random>

class NumberGenerator
{
public:
    virtual int m_generateIntNumber(int min, int max) = 0; //Generates a random (unless it is all for testing) number in the range [min, max] (inclusive). If min is greater than max, the function will throw an exception.
    NumberGenerator();
    virtual ~NumberGenerator();

};

class RandomNumberGenerator : public NumberGenerator
{
private:
    std::random_device m_randomDevice;
    std::mt19937 m_randomEngine;
public:
    virtual ~RandomNumberGenerator();
    int m_generateIntNumber(int min, int max); //Generates a random number in the range [min, max] (inclusive). If min is greater than max, the function will throw an exception.
};

class NonRandomNumberGenerator : public NumberGenerator
{
private:
    std::vector<int> m_fixedNumbers;
    int m_currentIndex = 0; 
public:
    NonRandomNumberGenerator(const std::vector<int>& fixedNumbers);
    virtual ~NonRandomNumberGenerator();
    int m_generateIntNumber(int min, int max); //Always returns the next fixed number from the vector, cycling through the vector if necessary. If the vector is empty or the next number is out of the [min, max] range, the function will throw an exception.
};

#endif
