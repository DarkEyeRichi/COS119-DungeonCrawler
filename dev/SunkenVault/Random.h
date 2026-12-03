#pragma once

// Random number helper. Combat uses it so that two fights against the
// same enemy do not play out exactly the same way.
namespace Random
{
    // Returns a whole number from minValue to maxValue, including both ends.
    int range(int minValue, int maxValue);
}
