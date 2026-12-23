#include "NumberGenerator.hpp"

NumberGenerator::NumberGenerator()
{

}

NumberGenerator::~NumberGenerator()
{

}

RandomNumberGenerator::~RandomNumberGenerator()
{

}

int RandomNumberGenerator::m_generateIntNumber(int min, int max)
{
    if (min > max) {
        throw std::invalid_argument("min cannot be greater than max");
    }
    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(m_randomEngine);
}

NonRandomNumberGenerator::NonRandomNumberGenerator(const std::vector<int>& fixedNumbers)
    : m_fixedNumbers(fixedNumbers)
{
}

NonRandomNumberGenerator::~NonRandomNumberGenerator()
{
}

int NonRandomNumberGenerator::m_generateIntNumber(int min, int max)
{
    if (m_fixedNumbers.empty()) {
        throw std::runtime_error("No fixed numbers available");
    }
    int number = m_fixedNumbers[m_currentIndex];
    m_currentIndex = (m_currentIndex + 1) % m_fixedNumbers.size();
    if (number < min || number > max) {
        throw std::out_of_range("Fixed number is out of the specified range");
    }
    return number;
}
