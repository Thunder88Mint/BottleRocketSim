#ifndef GRAPHICS3DVTK_HPP
#define GRAPHICS3DVTK_HPP

#include "igraphics.h"

#include <QVTKOpenGLNativeWidget.h>
#include <vtkActor.h>
#include <vtkRenderer.h>

class Graphics3dVTK : public IGraphics
{
public:
    Graphics3dVTK();
    ~Graphics3dVTK() = default;

    void initialize_graphics(QWidget* container);
    void update_graphics(double altitude);

private:
    QVTKOpenGLNativeWidget* mQVtkWidget;
    vtkSmartPointer<vtkActor> rocketActor;


    void setup_vtk_pipeline();
};

#endif // GRAPHICS3DVTK_HPP
