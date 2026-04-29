
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QVBoxLayout>
#include <QSlider>
#include <QTimer>
#include <QFileDialog>
#include <QMessageBox>

#include <vtkImageData.h>
#include <vtkIdList.h>
#include <vtkStringArray.h>
#include <vtkDICOMImageReader.h>
#include <vtkImageViewer2.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkPointPicker.h>

#include "vtk/callbacks/WindowLevelCallback.h"
#include "utils/BuildInfo.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->action_OpenDICOM_Folder, &QAction::triggered,
        this, &MainWindow::openDicomFolder);

    connect(ui->actionAbout, &QAction::triggered,
        this, &MainWindow::showAbout);

    // ----------------------------
    // Layout
    // ----------------------------
    auto layout = new QVBoxLayout(ui->centralwidget);
    layout->setContentsMargins(0, 0, 0, 0);

    vtkWidget = new QVTKOpenGLNativeWidget(ui->centralwidget);
    layout->addWidget(vtkWidget);

    slider = new QSlider(Qt::Horizontal);
    slider->setEnabled(false); // pas de données au départ
    layout->addWidget(slider);

    infoLabel = new QLabel("No DICOM loaded");
    infoLabel->setMaximumHeight(20);
    layout->addWidget(infoLabel);

    pixelLabel = new QLabel("Pixel value");
    pixelLabel->setMaximumHeight(20);
    layout->addWidget(pixelLabel);

    // ----------------------------
    // VTK objects (VIDES AU DÉPART)
    // ----------------------------
    imageViewer = vtkSmartPointer<vtkImageViewer2>::New();
    imageViewer->SetInputConnection(dicomLoader.outputPort());

    imageViewer->SetRenderWindow(vtkWidget->renderWindow());
    imageViewer->SetupInteractor(vtkWidget->renderWindow()->GetInteractor());

    auto interactor = vtkWidget->renderWindow()->GetInteractor();

    // ----------------------------
    // Interactor style
    // ----------------------------
    style = vtkSmartPointer<SliceInteractorStyle>::New();
    style->viewer = imageViewer;
    style->slider = slider;

    // valeurs par défaut (aucune série chargée)
    style->minSlice = 0;
    style->maxSlice = 0;

    interactor->SetInteractorStyle(style);

    // ----------------------------
    // Window/Level callback
    // ----------------------------
    auto wlCallback = vtkSmartPointer<WindowLevelCallback>::New();
    wlCallback->viewer = imageViewer;
    wlCallback->infoLabel = infoLabel;

    style->AddObserver(vtkCommand::WindowLevelEvent, wlCallback);

    // ----------------------------
    // Picker + mouse callback
    // ----------------------------
    auto picker = vtkSmartPointer<vtkPointPicker>::New();
    interactor->SetPicker(picker);

    moveCallback = vtkSmartPointer<MouseMoveCallback>::New();
    moveCallback->viewer = imageViewer;
    moveCallback->image = nullptr; // pas de données encore
    moveCallback->picker = picker;
    moveCallback->pixelLabel = pixelLabel;

    interactor->AddObserver(vtkCommand::MouseMoveEvent, moveCallback);

    // ----------------------------
    // Render initial vide
    // ----------------------------
    imageViewer->Render();
    vtkWidget->renderWindow()->Render();

    // ----------------------------
    // Slider handler (safe même sans données)
    // ----------------------------
    connect(slider, &QSlider::valueChanged, this,
        [this](int value)
        {
            if (!imageViewer || !dicomLoader.outputPort())
                return;

            int minSlice = imageViewer->GetSliceMin();
            int maxSlice = imageViewer->GetSliceMax();

            value = std::max(minSlice, std::min(maxSlice, value));

            imageViewer->SetSlice(value);
            imageViewer->Render();

            double window = imageViewer->GetColorWindow();
            double level = imageViewer->GetColorLevel();

            infoLabel->setText(
                QString("Slice: %1 | Window: %2 | Level: %3")
                .arg(value)
                .arg(window, 0, 'f', 1)
                .arg(level, 0, 'f', 1)
            );
        });
}


void MainWindow::openDicomFolder()
{
    QString dir = QFileDialog::getExistingDirectory(this, "Select DICOM Folder");
    if (dir.isEmpty())
        return;

    // CURSEUR : chargement
    QApplication::setOverrideCursor(Qt::WaitCursor);

    // ----------------------------
    // 1. Charger données
    // ----------------------------
    if (!dicomLoader.loadDirectory(dir))
    {
        QApplication::restoreOverrideCursor();
        return;
    }

    auto* output = dicomLoader.output();

    // ----------------------------
    // 2. Reconnect viewer
    // ----------------------------
    imageViewer->SetInputConnection(dicomLoader.outputPort());
    imageViewer->GetRenderer()->ResetCameraClippingRange();

    // ----------------------------
    // 3. Reset Window/Level
    // ----------------------------
    double* range = output->GetScalarRange();
    imageViewer->SetColorWindow(range[1] - range[0]);
    imageViewer->SetColorLevel((range[1] + range[0]) / 2.0);

    // ----------------------------
    // 4. Slice range
    // ----------------------------
    int minSlice = imageViewer->GetSliceMin();
    int maxSlice = imageViewer->GetSliceMax();

    slider->blockSignals(true);
    slider->setMinimum(minSlice);
    slider->setMaximum(maxSlice);
    slider->setValue(minSlice);
    slider->blockSignals(false);

    imageViewer->SetSlice(minSlice);

    // ----------------------------
    // 5. ACTIVER UI
    // ----------------------------
    slider->setEnabled(true);

    infoLabel->setText("DICOM loaded");

    // ----------------------------
    // 6. Mettre à jour interactor style
    // ----------------------------
    if (style)
    {
        style->viewer = imageViewer;
        style->minSlice = minSlice;
        style->maxSlice = maxSlice;
    }

    // ----------------------------
    // 7. Mettre à jour callback souris
    // ----------------------------
    if (moveCallback)
    {
        moveCallback->image = output;
        moveCallback->viewer = imageViewer;
    }

    // ----------------------------
    // 8. Reset caméra (évite zoom/pan cassé)
    // ----------------------------
    imageViewer->GetRenderer()->ResetCamera();

    // ----------------------------
    // 9. Render
    // ----------------------------
    imageViewer->Render();
    vtkWidget->renderWindow()->Render();


    // CURSEUR : retour normal
    QApplication::restoreOverrideCursor();

    // ----------------------------
    // 10. Update label info initial
    // ----------------------------
    double window = imageViewer->GetColorWindow();
    double level = imageViewer->GetColorLevel();

    infoLabel->setText(
        QString("Slice: %1 | Window: %2 | Level: %3")
        .arg(minSlice)
        .arg(window, 0, 'f', 1)
        .arg(level, 0, 'f', 1)
    );
}

void MainWindow::showAbout()
{
    QString text =
        "<h2>VTK DICOM Viewer</h2>"
        "<p><b>Version:</b> " + QString(APP_VERSION) + "</p>"
        "<p>Build type:</b> " + formatBuildType(BUILD_TYPE) + "</p>"
        "<p><b>Qt:</b> 6.x</p>"
        "<p><b>VTK:</b> 9.x</p>"
        "<hr>"
        "<p>Medical imaging viewer for DICOM series</p>"
        "<p>© 2026 Julio Daniel Gil Cano</p>";

    QMessageBox::about(this, "About", text);
}

MainWindow::~MainWindow()
{
    delete ui;
}

