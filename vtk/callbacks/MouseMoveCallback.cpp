#include "MouseMoveCallback.h"

#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include <vtkObjectFactory.h>

vtkStandardNewMacro(MouseMoveCallback);

void MouseMoveCallback::Execute(vtkObject* caller, unsigned long, void*)
{
    if (!viewer || !image || !picker || !pixelLabel) return;

    auto interactor = static_cast<vtkRenderWindowInteractor*>(caller);

    int x, y;
    interactor->GetEventPosition(x, y);

    picker->Pick(x, y, 0, viewer->GetRenderer());

    double pos[3];
    picker->GetPickPosition(pos);

    int ijk[3];
    double pcoords[3];

    if (image->ComputeStructuredCoordinates(pos, ijk, pcoords))
    {
        double value = image->GetScalarComponentAsDouble(
            ijk[0], ijk[1], ijk[2], 0);

        pixelLabel->setText(
            QString("Pixel [%1 %2 %3] = %4")
            .arg(ijk[0])
            .arg(ijk[1])
            .arg(ijk[2])
            .arg(value, 0, 'f', 1)
        );
    }
}