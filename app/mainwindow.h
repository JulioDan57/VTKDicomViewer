
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSlider>
#include <QLabel>
#include <QAction>

#include <QVTKOpenGLNativeWidget.h>
#include <vtkSmartPointer.h>
#include <vtkRenderer.h>
#include <vtkImageViewer2.h>
#include <vtkStringArray.h>
#include <vtkDICOMImageReader.h>

#include "vtk/interactor/SliceInteractorStyle.h"
#include "vtk/callbacks/MouseMoveCallback.h"
#include "core/DicomLoader.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;

    QVTKOpenGLNativeWidget* vtkWidget;

    QSlider* slider;
    QLabel* infoLabel;
    QLabel* pixelLabel;

    vtkSmartPointer<SliceInteractorStyle> style;
    vtkSmartPointer<MouseMoveCallback> moveCallback;

    DicomLoader dicomLoader;
    vtkSmartPointer<vtkImageViewer2> imageViewer;

private slots:
    void openDicomFolder();
    void showAbout();
};
#endif // MAINWINDOW_H

