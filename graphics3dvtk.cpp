#include "graphics3dvtk.hpp"


#include <QVTKOpenGLNativeWidget.h>
#include <QGridLayout>
#include <numbers>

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
    double rocketHeight{0.254};
    rocket->SetRadius(0.10668/2);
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
    planetActor->GetProperty()->LightingOff();

    // Renderer
    vtkSmartPointer<vtkRenderer> mRenderer = vtkSmartPointer<vtkRenderer>::New();
    mRenderer->AddActor(rocketActor);
    mRenderer->AddActor(planetActor);

    mRenderer->GradientBackgroundOn();
    // sky blue: 0.52, 0.8, 0.98
    // light blue: 0.9, 0.95, 1
    // dark Sky blue: 0, 15/255, 30/255
    mRenderer->SetBackground(0.52, 0.8, 0.98);
    mRenderer->SetBackground2(0, 0.5, 0.6);

    // Camera
    vtkCamera* camera = mRenderer->GetActiveCamera();
    double viewDistance{30};
    camera->SetPosition(viewDistance, 0, 1.8);
    double pi{std::numbers::pi};
    double viewAngle{10};
    camera->SetFocalPoint(viewDistance-std::cos(viewAngle * pi/180), 0, 1.8+std::sin(viewAngle * pi/180));
    camera->SetViewUp(0, 0, 1);

    // Render Window
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> window = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    window->AddRenderer(mRenderer);

    // Connect Widget
    mQVtkWidget->setRenderWindow(window);
}


void Graphics3dVTK::update_graphics(double altitude)
{
    rocketActor->SetPosition(0, 0, 0.254 + altitude);  // fix hard coded number
    mQVtkWidget->renderWindow()->Render();
}
