
#include "DicomViewWidget.h"

#include <QVBoxLayout>
#include <QApplication>


#include <vtkRenderWindowInteractor.h>
#include <vtkRenderWindow.h>
#include <vtkPointPicker.h>
#include <vtkRenderer.h>

#include "vtk/callbacks/WindowLevelCallback.h"

DicomViewWidget::DicomViewWidget(QWidget* parent)
    : QWidget(parent)
{
    // ----------------------------
    // Layout
    // ----------------------------
    auto layout = new QVBoxLayout(this);

    layout->setContentsMargins(0, 0, 0, 0);

    // ----------------------------
    // VTK widget
    // ----------------------------
    vtkWidget = new QVTKOpenGLNativeWidget(this);

    layout->addWidget(vtkWidget);

    // ----------------------------
    // Slider
    // ----------------------------
    slider = new QSlider(Qt::Horizontal);

    slider->setEnabled(false);

    layout->addWidget(slider);

    // ----------------------------
    // Labels
    // ----------------------------
    infoLabel = new QLabel("No DICOM loaded");

    infoLabel->setMaximumHeight(20);

    layout->addWidget(infoLabel);

    pixelLabel = new QLabel("Pixel value");

    pixelLabel->setMaximumHeight(20);

    layout->addWidget(pixelLabel);

    // ----------------------------
    // Viewer
    // ----------------------------
    imageViewer = vtkSmartPointer<vtkImageViewer2>::New();

    imageViewer->SetInputConnection(dicomLoader.outputPort());

    imageViewer->SetRenderWindow(vtkWidget->renderWindow());

    imageViewer->SetupInteractor(
        vtkWidget->renderWindow()->GetInteractor());

    auto interactor =
        vtkWidget->renderWindow()->GetInteractor();

    // ----------------------------
    // Interactor style
    // ----------------------------
    style = vtkSmartPointer<SliceInteractorStyle>::New();

    style->viewer = imageViewer;
    style->slider = slider;

    interactor->SetInteractorStyle(style);

    // ----------------------------
    // WL callback
    // ----------------------------
    auto wlCallback =
        vtkSmartPointer<WindowLevelCallback>::New();

    wlCallback->viewer = imageViewer;
    wlCallback->infoLabel = infoLabel;

    style->AddObserver(
        vtkCommand::WindowLevelEvent,
        wlCallback);

    // ----------------------------
    // Picker
    // ----------------------------
    auto picker =
        vtkSmartPointer<vtkPointPicker>::New();

    interactor->SetPicker(picker);

    moveCallback =
        vtkSmartPointer<MouseMoveCallback>::New();

    moveCallback->viewer = imageViewer;
    moveCallback->picker = picker;
    moveCallback->pixelLabel = pixelLabel;

    interactor->AddObserver(
        vtkCommand::MouseMoveEvent,
        moveCallback);

    // ----------------------------
    // Slider
    // ----------------------------
    connect(slider,
        &QSlider::valueChanged,
        this,
        [this](int value)
        {
            if (!imageViewer)
                return;

            int minSlice =
                imageViewer->GetSliceMin();

            int maxSlice =
                imageViewer->GetSliceMax();

            value = std::max(
                minSlice,
                std::min(maxSlice, value));

            imageViewer->SetSlice(value);

            imageViewer->Render();

            double window =
                imageViewer->GetColorWindow();

            double level =
                imageViewer->GetColorLevel();

            infoLabel->setText(
                QString("Slice: %1 | Window: %2 | Level: %3")
                .arg(value)
                .arg(window, 0, 'f', 1)
                .arg(level, 0, 'f', 1));
        });

    // ----------------------------
    // Initial render
    // ----------------------------
    imageViewer->Render();

    vtkWidget->renderWindow()->Render();
}

bool DicomViewWidget::loadDicomFolder(const QString& dir)
{
    if (dir.isEmpty())
        return false;

    QApplication::setOverrideCursor(Qt::WaitCursor);

    // ----------------------------
    // Load DICOM
    // ----------------------------
    if (!dicomLoader.loadDirectory(dir))
    {
        QApplication::restoreOverrideCursor();

        return false;
    }

    auto* output = dicomLoader.output();

    // ----------------------------
    // Connect viewer
    // ----------------------------
    imageViewer->SetInputConnection(
        dicomLoader.outputPort());

    // ----------------------------
    // WL
    // ----------------------------
    double* range = output->GetScalarRange();

    imageViewer->SetColorWindow(
        range[1] - range[0]);

    imageViewer->SetColorLevel(
        (range[1] + range[0]) / 2.0);

    // ----------------------------
    // Slice range
    // ----------------------------
    int minSlice =
        imageViewer->GetSliceMin();

    int maxSlice =
        imageViewer->GetSliceMax();

    slider->blockSignals(true);

    slider->setMinimum(minSlice);
    slider->setMaximum(maxSlice);
    slider->setValue(minSlice);

    slider->blockSignals(false);

    imageViewer->SetSlice(minSlice);

    slider->setEnabled(true);

    // ----------------------------
    // Update style
    // ----------------------------
    style->minSlice = minSlice;
    style->maxSlice = maxSlice;

    // ----------------------------
    // Update callback
    // ----------------------------
    moveCallback->viewer = imageViewer;
    moveCallback->image = output;

    // ----------------------------
    // Camera
    // ----------------------------
    imageViewer->GetRenderer()->ResetCamera();

    // ----------------------------
    // Render
    // ----------------------------
    imageViewer->Render();

    vtkWidget->renderWindow()->Render();

    QApplication::restoreOverrideCursor();

    return true;
}