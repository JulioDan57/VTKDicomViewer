#include "SliceInteractorStyle.h"

#include <vtkCommand.h>
#include <vtkObjectFactory.h>
#include <vtkRenderWindowInteractor.h>
#include <algorithm>


vtkStandardNewMacro(SliceInteractorStyle);

// Scroll vers le haut
void SliceInteractorStyle::OnMouseWheelForward()
{
    if (!viewer || !slider) return;

    int slice = viewer->GetSlice();
    slice = std::min(slice + 1, maxSlice);

    slider->setValue(slice); // ?? sync UI + render
}

// Scroll vers le bas
void SliceInteractorStyle::OnMouseWheelBackward()
{
    if (!viewer || !slider) return;

    int slice = viewer->GetSlice();
    slice = std::max(slice - 1, minSlice);

    slider->setValue(slice);
}

void SliceInteractorStyle::OnLeftButtonDown()
{
    leftButtonPressed = true;

    lastX = 0;
    lastY = 0;

    vtkInteractorStyleImage::OnLeftButtonDown();
}

void SliceInteractorStyle::OnLeftButtonUp()
{
    leftButtonPressed = false;

    lastX = 0;
    lastY = 0;

    vtkInteractorStyleImage::OnLeftButtonUp();
}

void SliceInteractorStyle::OnMouseMove()
{
    int x, y;
    this->GetInteractor()->GetEventPosition(x, y);

    if (leftButtonPressed)
    {
        if (lastX == 0 && lastY == 0)
        {
            lastX = x;
            lastY = y;
            return;
        }

        int dx = x - lastX;
        int dy = y - lastY;

        lastX = x;
        lastY = y;

        if (this->viewer)
        {
            double window = this->viewer->GetColorWindow();
            double level = this->viewer->GetColorLevel();

            double sensitivity = 3;

            window += dx * sensitivity;
            level -= dy * sensitivity;

            window = std::clamp(window, 1.0, 10000.0);

            this->viewer->SetColorWindow(window);
            this->viewer->SetColorLevel(level);
            this->viewer->Render();

            this->InvokeEvent(vtkCommand::WindowLevelEvent);
        }
    }
    else
    {
        // laisse VTK gérer zoom / pan
        vtkInteractorStyleImage::OnMouseMove();
    }
}

