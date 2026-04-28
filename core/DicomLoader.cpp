#include "DicomLoader.h"

#include <vtkAlgorithmOutput.h>
#include <vtkDICOMImageReader.h>
#include <vtkImageData.h>

DicomLoader::DicomLoader()
{
    m_reader = vtkSmartPointer<vtkDICOMImageReader>::New();
}

bool DicomLoader::loadDirectory(const QString& dir)
{
    if (dir.isEmpty())
        return false;

    m_reader->SetDirectoryName(dir.toStdString().c_str());
    m_reader->Update();

    return (m_reader->GetOutput() != nullptr);
}

vtkImageData* DicomLoader::output() const
{
    return m_reader->GetOutput();
}

vtkDICOMImageReader* DicomLoader::reader() const
{
    return m_reader;
}

double* DicomLoader::scalarRange() const
{
    if (!m_reader->GetOutput())
        return nullptr;

    return m_reader->GetOutput()->GetScalarRange();
}

vtkAlgorithmOutput* DicomLoader::outputPort() const
{
    return m_reader->GetOutputPort();
}
