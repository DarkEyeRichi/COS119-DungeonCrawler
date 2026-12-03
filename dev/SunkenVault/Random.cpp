#include "Random.h"

#include <random>

int Random::range(int minValue, int maxValue)
{
    // static means the generator is created only once, the first time this
    // function runs, and is reused on every call after that.
    // std::random_device gives it a different seed each time the program
    // starts, so the numbers are not the same from one run to the next.
    static std::mt19937 generator(std::random_device{}());

    std::uniform_int_distribution<int> distribution(minValue, maxValue);
    return distribution(generator);
}
