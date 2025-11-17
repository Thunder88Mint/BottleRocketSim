#ifndef IGRAPHICS_H
#define IGRAPHICS_H

#include <QGraphicsPixmapItem>

class IGraphics {
public:
    IGraphics() = default;
    virtual ~IGraphics() = default;

    virtual void initialize_graphics(QWidget* container) = 0;
    virtual void update_graphics(double altitude) = 0;

};


#endif // IGRAPHICS_H
