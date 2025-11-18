#ifndef GRAPHICS3DVTK_HPP
#define GRAPHICS3DVTK_HPP

#include "igraphics.h"
#include <QGraphicsPixmapItem>


class Graphics3dVTK : public IGraphics
{
public:
    Graphics3dVTK();
    ~Graphics3dVTK() = default;

    void initialize_graphics(QWidget* container);
    void update_graphics(double altitude);
};

#endif // GRAPHICS3DVTK_HPP
