
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QVBoxLayout>
#include <QFileDialog>
#include <QMessageBox>

#include "widgets/DicomViewWidget.h"
#include "utils/BuildInfo.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // ----------------------------
    // Menu actions
    // ----------------------------
    connect(ui->action_OpenDICOM_Folder,
        &QAction::triggered,
        this,
        &MainWindow::openDicomFolder);

    connect(ui->actionAbout,
        &QAction::triggered,
        this,
        &MainWindow::showAbout);

    // ----------------------------
    // Layout principal
    // ----------------------------
    auto layout = new QVBoxLayout(ui->centralwidget);
    layout->setContentsMargins(0, 0, 0, 0);

    // ----------------------------
    // Widget DICOM
    // ----------------------------
    dicomView = new DicomViewWidget(this);

    layout->addWidget(dicomView);
}

void MainWindow::openDicomFolder()
{
    QString dir = QFileDialog::getExistingDirectory(
        this,
        "Select DICOM Folder"
    );

    if (dir.isEmpty())
        return;

    // délégation au widget spécialisé
    dicomView->loadDicomFolder(dir);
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

