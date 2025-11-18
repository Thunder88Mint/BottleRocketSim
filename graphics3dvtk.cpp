#include "graphics3dvtk.hpp"


#include <QVTKOpenGLNativeWidget.h>
#include <QGridLayout>

// VTK Pipeline Libaries
#include <vtkSmartPointer.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkCamera.h>

// Object Libraries
#include <vtkCylinderSource.h>
#include <vtkPlaneSource.h>

#include <vtkProperty.h>


Graphics3dVTK::Graphics3dVTK() {}


void Graphics3dVTK::initialize_graphics(QWidget* container)
{
    // Add Graphics View to Container
    mQVtkWidget = new QVTKOpenGLNativeWidget(container);

    QGridLayout* layout = new QGridLayout(container);
    layout->addWidget(mQVtkWidget, 1, 1);
    container->setLayout(layout);

    setup_vtk_pipeline();
}


void Graphics3dVTK::setup_vtk_pipeline()
{
    // Data -> filter -> more filters -> mapper -> actor -> renderer -> render window

    // Objects
    vtkSmartPointer<vtkCylinderSource> rocket = vtkSmartPointer<vtkCylinderSource>::New();
    double rocketHeight{2.0};
    rocket->SetRadius(0.5);
    rocket->SetHeight(rocketHeight);
    rocket->SetResolution(36);

    vtkSmartPointer<vtkPlaneSource> planet = vtkSmartPointer<vtkPlaneSource>::New();
    double groundSideLength{1000};
    planet->SetOrigin(-groundSideLength/2, -groundSideLength/2, 0);
    planet->SetPoint1(groundSideLength/2, -groundSideLength/2, 0);
    planet->SetPoint2(-groundSideLength/2, groundSideLength/2, 0);
    planet->Update();

    // Mappers
    vtkSmartPointer<vtkPolyDataMapper> rocketMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    rocketMapper->SetInputConnection(rocket->GetOutputPort());

    vtkSmartPointer<vtkPolyDataMapper> planetMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    planetMapper->SetInputConnection(planet->GetOutputPort());

    // Actors
    rocketActor = vtkSmartPointer<vtkActor>::New();
    rocketActor->SetMapper(rocketMapper);
    rocketActor->RotateX(90);
    rocketActor->SetPosition(0, 0, rocketHeight/2);

    vtkSmartPointer<vtkActor> planetActor = vtkSmartPointer<vtkActor>::New();
    planetActor->SetMapper(planetMapper);
    planetActor->GetProperty()->SetColor(0.4, 0.8, 0.4);

    // Renderer
    vtkSmartPointer<vtkRenderer> mRenderer = vtkSmartPointer<vtkRenderer>::New();
    mRenderer->AddActor(rocketActor);
    mRenderer->AddActor(planetActor);

    mRenderer->GradientBackgroundOn();
    mRenderer->SetBackground(0.52, 0.8, 0.98);
    mRenderer->SetBackground2(0.9, 0.95, 1);

    // Camera
    vtkCamera* camera = mRenderer->GetActiveCamera();
    camera->SetPosition(5, 5, 5);
    camera->SetFocalPoint(0, 0, 0);
    camera->SetViewUp(0, 0, 1);

    // Render Window
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> window = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    window->AddRenderer(mRenderer);

    // Connect Widget
    mQVtkWidget->setRenderWindow(window);

    mRenderer->ResetCamera();
}


void Graphics3dVTK::update_graphics(double altitude)
{
    rocketActor->SetPosition(0, 0, 1.0 + altitude);
    mQVtkWidget->renderWindow()->Render();
}
