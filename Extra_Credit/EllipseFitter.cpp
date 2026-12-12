#include "EllipseFitter.h"
#include <algorithm>
#include <cmath>

EllipseFitResult EllipseFitter::fit(const std::vector<GeometryUtils::Point2D>& points)
{
    EllipseFitResult result = { false, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, "" };

    if (points.size() < 5)
    {
        result.errorMessage = "Insufficient points: at least 5 points are required to fit an ellipse.";
        return result;
    }

    double meanX = 0.0, meanY = 0.0;
    for (size_t i = 0; i < points.size(); ++i)
    {
        meanX += points[i].x;
        meanY += points[i].y;
    }
    meanX /= static_cast<double>(points.size());
    meanY /= static_cast<double>(points.size());

    // Normal equations for 5 unknowns: [A, B, D, E, F]
    // Basis vector v = [x^2 - y^2, x*y, x, y, 1], rhs = -y^2
    double mat[5][6] = { { 0.0 } };

    for (size_t i = 0; i < points.size(); ++i)
    {
        double x = points[i].x - meanX;
        double y = points[i].y - meanY;
        double v[5] = { x * x - y * y, x * y, x, y, 1.0 };
        double rhs = -(y * y);

        for (int r = 0; r < 5; ++r)
        {
            for (int c = 0; c < 5; ++c)
            {
                mat[r][c] += v[r] * v[c];
            }
            mat[r][5] += v[r] * rhs;
        }
    }

    // Gaussian elimination with partial pivoting
    for (int col = 0; col < 5; ++col)
    {
        int pivotRow = col;
        double maxVal = std::fabs(mat[col][col]);
        for (int row = col + 1; row < 5; ++row)
        {
            double val = std::fabs(mat[row][col]);
            if (val > maxVal)
            {
                maxVal = val;
                pivotRow = row;
            }
        }

        if (maxVal < 1e-8)
        {
            result.errorMessage = "Degenerate point configuration; cannot fit a unique ellipse.";
            return result;
        }

        if (pivotRow != col)
        {
            for (int j = col; j < 6; ++j)
            {
                std::swap(mat[col][j], mat[pivotRow][j]);
            }
        }

        for (int row = col + 1; row < 5; ++row)
        {
            double factor = mat[row][col] / mat[col][col];
            for (int j = col; j < 6; ++j)
            {
                mat[row][j] -= factor * mat[col][j];
            }
        }
    }

    double sol[5] = { 0.0 };
    for (int row = 4; row >= 0; --row)
    {
        double sum = mat[row][5];
        for (int j = row + 1; j < 5; ++j)
        {
            sum -= mat[row][j] * sol[j];
        }
        sol[row] = sum / mat[row][row];
    }

    double A = sol[0];
    double B = sol[1];
    double C = 1.0 - A;
    double D = sol[2];
    double E = sol[3];
    double F = sol[4];

    double disc = B * B - 4.0 * A * C;
    if (disc >= -1e-8)
    {
        result.errorMessage = "Fitted conic is not an ellipse (B^2 - 4AC >= 0).";
        return result;
    }

    // Center in shifted coordinates
    double cx = (2.0 * C * D - B * E) / disc;
    double cy = (2.0 * A * E - B * D) / disc;

    // Rotation angle
    double theta = 0.5 * std::atan2(B, A - C);

    // Semi-axes lengths
    double num = 2.0 * (A * E * E + C * D * D - B * D * E + disc * F);
    double rootTerm = std::sqrt((A - C) * (A - C) + B * B);
    double denom1 = disc * (rootTerm - (A + C));
    double denom2 = disc * (-rootTerm - (A + C));

    if (denom1 == 0.0 || denom2 == 0.0)
    {
        result.errorMessage = "Invalid ellipse semi-axes.";
        return result;
    }

    double aSq = num / denom1;
    double bSq = num / denom2;
    if (aSq <= 0.0 || bSq <= 0.0 || !std::isfinite(aSq) || !std::isfinite(bSq))
    {
        result.errorMessage = "Imaginary ellipse semi-axes.";
        return result;
    }

    result.valid = true;
    result.cx = static_cast<float>(cx + meanX);
    result.cy = static_cast<float>(cy + meanY);
    result.semiMajor = static_cast<float>(std::sqrt(std::max(aSq, bSq)));
    result.semiMinor = static_cast<float>(std::sqrt(std::min(aSq, bSq)));
    result.angleRad = static_cast<float>(theta);
    return result;
}
