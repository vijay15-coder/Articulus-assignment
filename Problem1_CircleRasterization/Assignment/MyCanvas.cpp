#include "MyCanvas.h"
#include <cmath>
#include <cstdlib>

MyCanvas::MyCanvas()
    : _lastWidth(0)
    , _lastHeight(0)
    , _isDragging(false)
    , _hasCircle(false)
    , _centerX(0.0f)
    , _centerY(0.0f)
    , _radius(0.0f)
{
    _rasterResult.hasResult = false;
    _rasterResult.innerRadius = 0.0f;
    _rasterResult.outerRadius = 0.0f;
    _rasterResult.selectedCount = 0;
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

    // Draw all 400 grid points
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

    if (_hasCircle && _radius > 0.0f)
    {
        GLint cx = static_cast<GLint>(std::round(_centerX));
        GLint cy = static_cast<GLint>(std::round(_centerY));
        GLuint r = static_cast<GLuint>(std::round(_radius));

        if (_isDragging)
        {
            // Preview circle while dragging
            glLineWidth(2.0f);
            drawCircle(cx, cy, r, 0, 102, 255);
            glLineWidth(1.3f);
        }
        else
        {
            // Original circle in thick blue
            glLineWidth(3.0f);
            drawCircle(cx, cy, r, 0, 102, 255);

            // Inner and outer circles in thin red
            if (_rasterResult.hasResult)
            {
                glLineWidth(1.0f);
                GLuint rInner = static_cast<GLuint>(std::round(_rasterResult.innerRadius));
                GLuint rOuter = static_cast<GLuint>(std::round(_rasterResult.outerRadius));
                if (rInner > 0)
                {
                    drawCircle(cx, cy, rInner, 220, 0, 0);
                }
                if (rOuter > 0)
                {
                    drawCircle(cx, cy, rOuter, 220, 0, 0);
                }
            }

            glLineWidth(1.3f);
        }
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    ensureGridInitialized();

    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            _grid.resetSelection();
            _rasterResult.hasResult = false;
            _centerX = static_cast<float>(x);
            _centerY = static_cast<float>(y);
            _radius = 0.0f;
            _isDragging = true;
            _hasCircle = true;
        }
        else if (state == GLUT_UP && _isDragging)
        {
            _radius = GeometryUtils::distance(_centerX, _centerY, static_cast<float>(x), static_cast<float>(y));
            _isDragging = false;
            _rasterResult = CircleRasterizer::rasterize(_grid, _centerX, _centerY, _radius);
        }
        refresh();
    }
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_isDragging)
    {
        _radius = GeometryUtils::distance(_centerX, _centerY, static_cast<float>(x), static_cast<float>(y));
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    if (key == 27) // ESC
    {
        std::exit(0);
    }
}
