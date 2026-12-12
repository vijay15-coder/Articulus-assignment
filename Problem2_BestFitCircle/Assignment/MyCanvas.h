#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "../../Common/GridModel.h"
#include "CircleFitter.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    void ensureGridInitialized();

    GridModel _grid;
    GLuint _lastWidth;
    GLuint _lastHeight;
    CircleFitResult _fitResult;
};

#endif // MyCanvas_h
