#include "graphics2d.hpp"

#include <QGraphicsPixmapItem>


void Graphics2d::initialize_graphics(QWidget* container)
{
    // --- Set up scene ---
    scene = new QGraphicsScene();
    int sceneWidth{200};
    int sceneHeight{400};
    scene->setSceneRect(0, 0, sceneWidth, sceneHeight);

    // --- Load rocket image ---
    QPixmap rocketPixmap("bottleRocketImage.jpg");
    rocketPixmap = rocketPixmap.scaled(50, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    rocketItem = new QGraphicsPixmapItem(rocketPixmap);
    rocketItem->setTransformOriginPoint(rocketPixmap.width()/2, rocketPixmap.height()/2);
    rocketItem->setRotation(180);

    scene->addItem(rocketItem);
    update_graphics(groundLevelPixel);
}

void Graphics2d::update_graphics(double altitude)
{
    double rocketYpixelLocation{groundLevelPixel - altitude * pixelsPerMeter};
    rocketItem->setPos(75, rocketYpixelLocation);
}

