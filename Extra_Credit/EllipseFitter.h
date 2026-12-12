#ifndef ELLIPSE_FITTER_H
#define ELLIPSE_FITTER_H

#include <string>
#include <vector>
#include "../../Common/GeometryUtils.h"

struct EllipseFitResult
{
    bool valid;
    float cx;
    float cy;
    float semiMajor;
    float semiMinor;
    float angleRad;
    std::string errorMessage;
};

class EllipseFitter
{
public:
 
    static EllipseFitResult fit(const std::vector<GeometryUtils::Point2D>& points);
};

#endif // ELLIPSE_FITTER_H
