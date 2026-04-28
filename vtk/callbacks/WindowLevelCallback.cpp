#include "WindowLevelCallback.h"
#include <vtkObjectFactory.h>

vtkStandardNewMacro(WindowLevelCallback);

void WindowLevelCallback::Execute(vtkObject*, unsigned long, void*)
{
    if (!viewer || !infoLabel) return;

    double window = viewer->GetColorWindow();
    double level = viewer->GetColorLevel();
    int slice = viewer->GetSlice();

    infoLabel->setText(
        QString("Slice: %1 | Window: %2 | Level: %3")
        .arg(slice)
        .arg(window, 0, 'f', 1)
        .arg(level, 0, 'f', 1)
    );
}