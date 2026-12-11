#include "mathutils.hpp"

namespace MathUtils
{
    float clamp(float value, float min, float max)
    {
        if (value < min)
            return min;
        else if (value > max)
            return max;

        return value;
    }

    int sign(float value)
    {
        return (value > 0.0f) - (value < 0.0f);
    }
}
