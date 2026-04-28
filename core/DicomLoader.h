#ifndef DICOMLOADER_H
#define DICOMLOADER_H

#include <QString>
#include <vtkSmartPointer.h>
#include <vtkAlgorithmOutput.h>

class vtkDICOMImageReader;
class vtkImageData;

class DicomLoader
{
public:
    DicomLoader();

    bool loadDirectory(const QString& dir);

    vtkImageData* output() const;
    vtkDICOMImageReader* reader() const;

    double* scalarRange() const;

    vtkAlgorithmOutput* outputPort() const;

private:
    vtkSmartPointer<vtkDICOMImageReader> m_reader;
};

#endif // DICOMLOADER_H