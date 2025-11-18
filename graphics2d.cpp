#include "graphics2d.hpp"

#include <QGraphicsPixmapItem>
#include <QGraphicsView>
#include <QGridLayout>


Graphics2d::~Graphics2d()
{
    if (scene)
    {
        if (rocketItem)
        {
            scene->removeItem(rocketItem);
            delete rocketItem;
            rocketItem = nullptr;
        }
        delete scene;
        scene = nullptr;
    }
}


void Graphics2d::initialize_graphics(QWidget* container)
{
    // Scene
    scene = new QGraphicsScene(container);
    double sceneWidth{200};
    double sceneHeight{400};
    scene->setSceneRect(0, 0, sceneWidth, sceneHeight);

    // Graphics View
    QGraphicsView* view = new QGraphicsView(container);
    view->setScene(scene);
    view->setMinimumHeight(sceneHeight);
    view->setMinimumWidth(sceneWidth);

    QGridLayout* layout = new QGridLayout(container);
    layout->addWidget(view, 0, 0);
    container->setLayout(layout);

    // Actor
    add_rocket_2_scene();
    update_graphics(0);
}


void Graphics2d::add_rocket_2_scene()
{
    QPixmap rocketPixmap("bottleRocketImage.jpg");
    rocketPixmap = rocketPixmap.scaled(50, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    rocketItem = new QGraphicsPixmapItem(rocketPixmap);
    rocketItem->setTransformOriginPoint(rocketPixmap.width()/2, rocketPixmap.height()/2);
    rocketItem->setRotation(180);

    scene->addItem(rocketItem);
}


void Graphics2d::update_graphics(double altitude)
{
    double rocketYpixelLocation{groundLevelPixel - altitude * pixelsPerMeter};
    rocketItem->setPos(75, rocketYpixelLocation);
}

