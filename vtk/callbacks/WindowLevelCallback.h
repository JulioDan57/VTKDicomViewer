#ifndef WINDOWLEVELCALLBACK_H
#define WINDOWLEVELCALLBACK_H

#include <vtkCommand.h>
#include <vtkImageViewer2.h>
#include <QLabel>

class WindowLevelCallback : public vtkCommand
{
public:
    static WindowLevelCallback* New();
    vtkTypeMacro(WindowLevelCallback, vtkCommand);

    vtkImageViewer2* viewer = nullptr;
    QLabel* infoLabel = nullptr;

    void Execute(vtkObject*, unsigned long, void*) override;
};

#endif