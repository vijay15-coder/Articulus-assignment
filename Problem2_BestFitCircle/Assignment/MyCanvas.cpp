#include "MyCanvas.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

MyCanvas::MyCanvas()
    : _lastWidth(0)
    , _lastHeight(0)
{
    _fitResult.valid = false;
    _fitResult.cx = 0.0f;
    _fitResult.cy = 0.0f;
    _fitResult.radius = 0.0f;
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::ensureGridInitialized()
{
    if (_width != _lastWidth || _height != _lastHeight)
    {
        _grid.initialize(static_cast<int>(_width), static_cast<int>(_height));
        _lastWidth = _width;
        _lastHeight = _height;
    }
}

void MyCanvas::display()
{
    ensureGridInitialized();
    clear();

    const std::vector<GridPoint>& points = _grid.getPoints();
    for (int i = 0; i < static_cast<int>(points.size()); ++i)
    {
        if (points[i].selected)
        {
            drawPoint(static_cast<GLint>(std::round(points[i].x)),
                      static_cast<GLint>(std::round(points[i].y)),
                      0, 102, 255);
        }
        else
        {
            drawPoint(static_cast<GLint>(std::round(points[i].x)),
                      static_cast<GLint>(std::round(points[i].y)),
                      127, 127, 127);
        }
    }

    if (_fitResult.valid)
    {
        glLineWidth(2.0f);
        drawCircle(static_cast<GLint>(std::round(_fitResult.cx)),
                   static_cast<GLint>(std::round(_fitResult.cy)),
                   static_cast<GLuint>(std::round(_fitResult.radius)),
                   220, 0, 0);
        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    ensureGridInitialized();

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        float threshold = 0.45f * std::min(_grid.getSpacingX(), _grid.getSpacingY());
        int idx = _grid.findNearestPoint(static_cast<float>(x), static_cast<float>(y), threshold);
        if (idx >= 0)
        {
            _grid.toggleSelected(idx);
            refresh();
        }
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'g':
    case 'G':
    {
        std::vector<GeometryUtils::Point2D> selected = _grid.getSelectedCoordinates();
        _fitResult = CircleFitter::fit(selected);
        if (!_fitResult.valid)
        {
            std::cout << "[Best-Fit Circle] " << _fitResult.errorMessage << std::endl;
        }
        refresh();
        break;
    }
    case 'c':
    case 'C':
        _grid.resetSelection();
        _fitResult.valid = false;
        refresh();
        break;
    case 27: // ESC
        std::exit(0);
        break;
    default:
        break;
    }
}
