#ifndef SLICEINTERACTORSTYLE_H
#define SLICEINTERACTORSTYLE_H

#include <vtkInteractorStyleImage.h>
#include <vtkImageViewer2.h>
#include <QSlider>

class SliceInteractorStyle : public vtkInteractorStyleImage
{
public:
    static SliceInteractorStyle* New();
    vtkTypeMacro(SliceInteractorStyle, vtkInteractorStyleImage);

    // ?? Références externes
    vtkImageViewer2* viewer = nullptr;
    QSlider* slider = nullptr;

    int minSlice = 0;
    int maxSlice = 0;

    int lastX = 0;
    int lastY = 0;

    bool leftButtonPressed = false;

    // ?? Override molette
    void OnMouseWheelForward() override;
    void OnMouseWheelBackward() override;
    void OnLeftButtonDown() override;
    void OnLeftButtonUp() override;

    void OnMouseMove() override;

};

#endif // SLICEINTERACTORSTYLE_H