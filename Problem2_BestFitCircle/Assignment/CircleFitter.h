#ifndef CIRCLE_FITTER_H
#define CIRCLE_FITTER_H

#include <string>
#include <vector>
#include "../../Common/GeometryUtils.h"

struct CircleFitResult
{
    bool valid;
    float cx;
    float cy;
    float radius;
    std::string errorMessage;
};

class CircleFitter
{
public:
    // Fit a circle to the given 2D points using algebraic least-squares
    // (x^2 + y^2 + A*x + B*y + C = 0) solved via Gaussian elimination
    // with partial pivoting.
    static CircleFitResult fit(const std::vector<GeometryUtils::Point2D>& points);
};

#endif // CIRCLE_FITTER_H
