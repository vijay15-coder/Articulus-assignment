#ifndef GRID_MODEL_H
#define GRID_MODEL_H

#include <vector>
#include "GeometryUtils.h"

struct GridPoint
{
    int row;
    int col;
    float x;
    float y;
    bool selected;
};

class GridModel
{
public:
    static const int ROWS = 20;
    static const int COLS = 20;
    static const int TOTAL_POINTS = ROWS * COLS;

    GridModel();

    // Compute evenly spaced 20x20 grid positions centered in the canvas.
    void initialize(int canvasWidth, int canvasHeight, float margin = 25.0f);

    // Reset all points to unselected (gray).
    void resetSelection();

    // Find the nearest grid point within maxDistance; returns -1 if none.
    int findNearestPoint(float x, float y, float maxDistance) const;

    void setSelected(int index, bool selected);
    void toggleSelected(int index);

    const std::vector<GridPoint>& getPoints() const { return _points; }
    std::vector<GeometryUtils::Point2D> getSelectedCoordinates() const;

    float getSpacingX() const { return _spacingX; }
    float getSpacingY() const { return _spacingY; }

private:
    std::vector<GridPoint> _points;
    float _spacingX;
    float _spacingY;
};

#endif // GRID_MODEL_H
