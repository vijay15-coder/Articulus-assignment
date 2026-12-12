#ifndef CIRCLE_RASTERIZER_H
#define CIRCLE_RASTERIZER_H

#include "../../Common/GridModel.h"

struct RasterizationResult
{
    bool hasResult;
    float innerRadius;
    float outerRadius;
    int selectedCount;
};

class CircleRasterizer
{
public:
    // Rasterize a circle onto the grid by selecting points whose radial
    // distance error |d - radius| is within half the grid spacing.
    // Also computes the inner (min distance) and outer (max distance) radii.
    static RasterizationResult rasterize(GridModel& grid, float cx, float cy, float radius);
};

#endif // CIRCLE_RASTERIZER_H
