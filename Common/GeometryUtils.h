#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

#include <cmath>

namespace GeometryUtils
{
    struct Point2D
    {
        float x;
        float y;
    };

    inline float distanceSq(float x1, float y1, float x2, float y2)
    {
        float dx = x2 - x1;
        float dy = y2 - y1;
        return dx * dx + dy * dy;
    }

    inline float distance(float x1, float y1, float x2, float y2)
    {
        return std::sqrt(distanceSq(x1, y1, x2, y2));
    }
}

#endif // GEOMETRY_UTILS_H
