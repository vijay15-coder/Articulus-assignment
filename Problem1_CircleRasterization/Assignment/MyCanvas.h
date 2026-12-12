#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "../../Common/GridModel.h"
#include "CircleRasterizer.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    void ensureGridInitialized();

    GridModel _grid;
    GLuint _lastWidth;
    GLuint _lastHeight;

    bool _isDragging;
    bool _hasCircle;
    float _centerX;
    float _centerY;
    float _radius;
    RasterizationResult _rasterResult;
};

#endif // MyCanvas_h
