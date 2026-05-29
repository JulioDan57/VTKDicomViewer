#ifndef DICOMVIEWWIDGET_H
#define DICOMVIEWWIDGET_H

#include <QWidget>
#include <QSlider>
#include <QLabel>

#include <QVTKOpenGLNativeWidget.h>

#include <vtkSmartPointer.h>
#include <vtkImageViewer2.h>
#include <vtkImageData.h>

#include "vtk/interactor/SliceInteractorStyle.h"
#include "vtk/callbacks/MouseMoveCallback.h"

#include "core/DicomLoader.h"

class DicomViewWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DicomViewWidget(QWidget* parent = nullptr);

    bool loadDicomFolder(const QString& dir);

private:

    // ----------------------------
    // UI
    // ----------------------------
    QVTKOpenGLNativeWidget* vtkWidget;

    QSlider* slider;

    QLabel* infoLabel;
    QLabel* pixelLabel;

    // ----------------------------
    // VTK
    // ----------------------------
    vtkSmartPointer<vtkImageViewer2> imageViewer;

    vtkSmartPointer<SliceInteractorStyle> style;

    vtkSmartPointer<MouseMoveCallback> moveCallback;

    // ----------------------------
    // DICOM
    // ----------------------------
    DicomLoader dicomLoader;
};

#endif // DICOMVIEWWIDGET_H