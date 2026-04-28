#ifndef MOUSEMOVECALLBACK_H
#define MOUSEMOVECALLBACK_H

#include <vtkCommand.h>
#include <vtkImageViewer2.h>
#include <vtkPointPicker.h>
#include <vtkImageData.h>

#include <QLabel>

class MouseMoveCallback : public vtkCommand
{
public:
    static MouseMoveCallback* New();
    vtkTypeMacro(MouseMoveCallback, vtkCommand);

    vtkImageViewer2* viewer = nullptr;
    vtkImageData* image = nullptr;
    vtkPointPicker* picker = nullptr;
    QLabel* pixelLabel = nullptr;

    void Execute(vtkObject* caller, unsigned long eventId, void* callData) override;
};

#endif