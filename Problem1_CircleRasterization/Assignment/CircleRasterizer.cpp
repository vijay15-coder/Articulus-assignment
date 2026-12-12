#include "CircleRasterizer.h"
#include <algorithm>
#include <cmath>
#include <limits>

RasterizationResult CircleRasterizer::rasterize(GridModel& grid, float cx, float cy, float radius)
{
    RasterizationResult result = { false, 0.0f, 0.0f, 0 };
    grid.resetSelection();

    if (radius <= 0.0f)
    {
        return result;
    }

    float maxSpacing = std::max(grid.getSpacingX(), grid.getSpacingY());
    float tolerance = 0.5f * maxSpacing;

    float minDist = std::numeric_limits<float>::max();
    float maxDist = 0.0f;

    const std::vector<GridPoint>& points = grid.getPoints();
    for (int i = 0; i < static_cast<int>(points.size()); ++i)
    {
        float d = GeometryUtils::distance(points[i].x, points[i].y, cx, cy);
        float error = std::fabs(d - radius);

        if (error <= tolerance)
        {
            grid.setSelected(i, true);
            result.selectedCount++;
            if (d < minDist) minDist = d;
            if (d > maxDist) maxDist = d;
        }
    }

    if (result.selectedCount > 0)
    {
        result.hasResult = true;
        result.innerRadius = minDist;
        result.outerRadius = maxDist;
    }

    return result;
}
