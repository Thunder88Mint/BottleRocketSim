#ifndef GRAPHICS3DVTK_HPP
#define GRAPHICS3DVTK_HPP

#include "igraphics.h"
#include <QGraphicsPixmapItem>


class graphics3dVTK : public IGraphics
{
public:
    graphics3dVTK();
    ~graphics3dVTK() = default;

    void initialize_graphics(QWidget* container);
    void update_graphics(double altitude);
};

#endif // GRAPHICS3DVTK_HPP
