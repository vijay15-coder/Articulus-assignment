#include "GridModel.h"
#include <algorithm>
#include <limits>

GridModel::GridModel()
    : _spacingX(0.0f)
    , _spacingY(0.0f)
{
    _points.resize(TOTAL_POINTS);
}

void GridModel::initialize(int canvasWidth, int canvasHeight, float margin)
{
    float usableWidth = std::max(1.0f, static_cast<float>(canvasWidth) - 2.0f * margin);
    float usableHeight = std::max(1.0f, static_cast<float>(canvasHeight) - 2.0f * margin);

    _spacingX = usableWidth / static_cast<float>(COLS - 1);
    _spacingY = usableHeight / static_cast<float>(ROWS - 1);

    for (int r = 0; r < ROWS; ++r)
    {
        for (int c = 0; c < COLS; ++c)
        {
            int idx = r * COLS + c;
            bool wasSelected = _points[idx].selected;
            _points[idx].row = r;
            _points[idx].col = c;
            _points[idx].x = margin + c * _spacingX;
            _points[idx].y = margin + r * _spacingY;
            _points[idx].selected = wasSelected;
        }
    }
}

void GridModel::resetSelection()
{
    for (int i = 0; i < TOTAL_POINTS; ++i)
    {
        _points[i].selected = false;
    }
}

int GridModel::findNearestPoint(float x, float y, float maxDistance) const
{
    int bestIndex = -1;
    float bestDistSq = maxDistance * maxDistance;

    for (int i = 0; i < TOTAL_POINTS; ++i)
    {
        float dSq = GeometryUtils::distanceSq(x, y, _points[i].x, _points[i].y);
        if (dSq <= bestDistSq)
        {
            bestDistSq = dSq;
            bestIndex = i;
        }
    }
    return bestIndex;
}

void GridModel::setSelected(int index, bool selected)
{
    if (index >= 0 && index < TOTAL_POINTS)
    {
        _points[index].selected = selected;
    }
}

void GridModel::toggleSelected(int index)
{
    if (index >= 0 && index < TOTAL_POINTS)
    {
        _points[index].selected = !_points[index].selected;
    }
}

std::vector<GeometryUtils::Point2D> GridModel::getSelectedCoordinates() const
{
    std::vector<GeometryUtils::Point2D> result;
    for (int i = 0; i < TOTAL_POINTS; ++i)
    {
        if (_points[i].selected)
        {
            GeometryUtils::Point2D pt = { _points[i].x, _points[i].y };
            result.push_back(pt);
        }
    }
    return result;
}
