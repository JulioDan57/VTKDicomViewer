
#include <QApplication>
#include <QCoreApplication>
#include <vtkOutputWindow.h>
#include "app/mainwindow.h"


int main(int argc, char* argv[])
{
    vtkOutputWindow::SetGlobalWarningDisplay(0); // desactive vtkOutputWindow
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}

