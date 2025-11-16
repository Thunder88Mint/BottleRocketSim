#ifndef GRAPHICS2D_HPP
#define GRAPHICS2D_HPP

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>

#include "igraphics.h"


class Graphics2d : public IGraphics
{
public:
    Graphics2d() = default;

    void initialize_graphics(QWidget* container) override;
    void update_graphics(double altitude) override;

private:
    QGraphicsScene* scene;
    QGraphicsPixmapItem* rocketItem;
    double groundLevelPixel{300};
    double pixelsPerMeter{10};
};

#endif // GRAPHICS2D_HPP
