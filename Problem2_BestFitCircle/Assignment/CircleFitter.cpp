#include "CircleFitter.h"
#include <cmath>
#include <algorithm>

CircleFitResult CircleFitter::fit(const std::vector<GeometryUtils::Point2D>& points)
{
    CircleFitResult result = { false, 0.0f, 0.0f, 0.0f, "" };

    if (points.size() < 3)
    {
        result.errorMessage = "Insufficient points: at least 3 non-collinear points are required.";
        return result;
    }

    // Center coordinates around their mean for better numerical stability.
    double meanX = 0.0, meanY = 0.0;
    for (size_t i = 0; i < points.size(); ++i)
    {
        meanX += points[i].x;
        meanY += points[i].y;
    }
    meanX /= static_cast<double>(points.size());
    meanY /= static_cast<double>(points.size());

    double sumX = 0.0, sumY = 0.0;
    double sumXX = 0.0, sumYY = 0.0, sumXY = 0.0;
    double sumXR = 0.0, sumYR = 0.0, sumR = 0.0;
    double n = static_cast<double>(points.size());

    for (size_t i = 0; i < points.size(); ++i)
    {
        double x = points[i].x - meanX;
        double y = points[i].y - meanY;
        double r2 = x * x + y * y;

        sumX += x;
        sumY += y;
        sumXX += x * x;
        sumYY += y * y;
        sumXY += x * y;
        sumXR += x * r2;
        sumYR += y * r2;
        sumR += r2;
    }

    // Augmented 3x4 matrix for normal equations: M * [A, B, C]^T = rhs
    double mat[3][4] = {
        { sumXX, sumXY, sumX, -sumXR },
        { sumXY, sumYY, sumY, -sumYR },
        { sumX,  sumY,  n,    -sumR  }
    };

    // Gaussian elimination with partial pivoting
    for (int col = 0; col < 3; ++col)
    {
        int pivotRow = col;
        double maxVal = std::fabs(mat[col][col]);
        for (int row = col + 1; row < 3; ++row)
        {
            double val = std::fabs(mat[row][col]);
            if (val > maxVal)
            {
                maxVal = val;
                pivotRow = row;
            }
        }

        if (maxVal < 1e-6)
        {
            result.errorMessage = "Points are collinear or degenerate; cannot fit a unique circle.";
            return result;
        }

        if (pivotRow != col)
        {
            for (int j = col; j < 4; ++j)
            {
                std::swap(mat[col][j], mat[pivotRow][j]);
            }
        }

        for (int row = col + 1; row < 3; ++row)
        {
            double factor = mat[row][col] / mat[col][col];
            for (int j = col; j < 4; ++j)
            {
                mat[row][j] -= factor * mat[col][j];
            }
        }
    }

    // Back substitution
    double sol[3] = { 0.0, 0.0, 0.0 };
    for (int row = 2; row >= 0; --row)
    {
        double sum = mat[row][3];
        for (int j = row + 1; j < 3; ++j)
        {
            sum -= mat[row][j] * sol[j];
        }
        sol[row] = sum / mat[row][row];
    }

    double A = sol[0];
    double B = sol[1];
    double C = sol[2];

    double cx = -A / 2.0 + meanX;
    double cy = -B / 2.0 + meanY;
    double radiusSq = (A * A + B * B) / 4.0 - C;

    if (radiusSq <= 0.0 || !std::isfinite(radiusSq) || !std::isfinite(cx) || !std::isfinite(cy))
    {
        result.errorMessage = "Invalid circle fit (non-positive radius or numerical instability).";
        return result;
    }

    result.valid = true;
    result.cx = static_cast<float>(cx);
    result.cy = static_cast<float>(cy);
    result.radius = static_cast<float>(std::sqrt(radiusSq));
    return result;
}
