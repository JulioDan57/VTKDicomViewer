# 🧠 VTK DICOM Viewer

![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![Qt](https://img.shields.io/badge/Qt-6-green)
![VTK](https://img.shields.io/badge/VTK-9-orange)
![CMake](https://img.shields.io/badge/CMake-3.19+-blueviolet)
![Visual Studio 2022](https://img.shields.io/badge/Visual%20Studio-2022-purple?logo=visualstudio&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey)

A lightweight **DICOM viewer** built with **Qt 6** and **VTK 9**, designed for learning medical imaging pipelines and building modular visualization applications.

---

## 📸 Overview

This project allows loading and visualization of DICOM image series with basic interaction tools:

- Slice navigation
- Window / Level adjustment
- Pixel inspection under mouse cursor

It is structured in a modular architecture to separate UI, core logic, and VTK visualization layers.

### 🖥️ Main Viewer
![Main Viewer](docs/images/viewer_main.jpg)

### 🧠 Window / Level Adjustment
![Window Level](docs/images/window_level.jpg)

### 🧭 Slice Navigation
![Slice Navigation](docs/images/slice_navigation.jpg)

### 🔍 Zoom & Pan Interaction
![Zoom Pan](docs/images/zoom_pan.jpg)

---

## 📂 DICOM Series Structure

This project loads DICOM series organized as sequential files.

![DICOM Structure](docs/images/dicom_series_structure.jpg)

Example filenames:

IM-0001-1000310.dcm  
IM-0001-1000311.dcm  
IM-0001-1000312.dcm  
IM-0001-1000313.dcm  

---


## 🏗️ Architecture

```mermaid
graph TD

%% --- APP ---
subgraph APP [Qt Application]
    A[main.cpp]
    B[MainWindow]
end

%% --- CORE ---
subgraph CORE [Core Logic]
    C[DicomLoader]
end

%% --- VTK ---
subgraph VTK [Visualization Layer]
    D[vtkImageViewer2]

    subgraph INTERACTION
        E[SliceInteractorStyle]
        F[MouseMoveCallback]
        G[WindowLevelCallback]
    end

    H[Slice Navigation]
    I[Pixel Value Display]
    J[Window Level Control]
end

%% --- UTILS ---
subgraph UTILS [Utilities]
    K[BuildInfo - Version & Build]
end

%% --- RELATIONS ---
A --> B
B --> C
B --> D
B --> K

D --> E
D --> F
D --> G

E --> H
F --> I
G --> J
```

---

## 📁 Project structure
```
VTKDicomViewer/
│
├── app/                    # Qt application (MainWindow)
│   ├── mainwindow.cpp
│   └── mainwindow.h
│
├── core/                   # Core logic
│   ├── DicomLoader.cpp
│   └── DicomLoader.h
│
├── vtk/
│   ├── interactor/         # Custom interaction styles
│   │   ├── SliceInteractorStyle.cpp
│   │   └── SliceInteractorStyle.h
│   │
│   └── callbacks/          # VTK event callbacks
│       ├── MouseMoveCallback.cpp
│       ├── MouseMoveCallback.h
│       ├── WindowLevelCallback.cpp
│       └── WindowLevelCallback.h
│
├── ui/                     # Qt Designer UI
│   └── mainwindow.ui
│
├── utils/ # Utility helpers (build info, versioning)
│ ├── BuildInfo.cpp
│ └── BuildInfo.h
│
├── main.cpp               # Application entry point
└── CMakeLists.txt         # Build configuration
```

---

## 🚀 Build instructions

### Requirements

- CMake ≥ 3.19
- Qt 6.5+
- VTK 9.x (built with DICOM support)
- Visual Studio 2022 (recommended on Windows)


---

### 🔧 Build with CMake (CLI)

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```
---

### 🟦 Build with Visual Studio

1. Open Visual Studio
2. Click File → Open → Folder
3. Select the project root (where CMakeLists.txt is located)
4. Visual Studio will automatically configure the project
5. Select configuration:
   - Debug or Release
6. Click ▶️ Run
  
  ⚠️ Make sure Qt and VTK paths are correctly set in CMakeLists.txt

---
## 🖱️ Controls
| Action                | Description                 | 
| --------------------- | --------------------------- |
| Mouse move            | Display pixel value         |
| Mouse wheel           | Navigate slices             |
| Slider                | Navigate slices             |
| Left button + move    | Adjust window/level         |
| Middle button + move  | Pan (horizontal & vertical) |
| Right button + move   | Zoom                        |

---

## 🧠 Design Philosophy

The project is split into four main layers:
- app/ → Qt GUI (MainWindow)
- core/ → DICOM loading logic (DicomLoader)
- vtk/ → Visualization and interaction (callbacks + interactor)*
- utils/ → Utility helpers (BuildInfo, versioning, build configuration)

This separation makes the code:
- easier to maintain
- easier to extend
- closer to real-world medical imaging software architecture

---

## 🚧 Future Improvements

### 🔹 Short-term
- 📊 DICOM metadata viewer
- 🧠 Advanced window presets (CT/MR)

### 🔹 Mid-term
- 🧭 Multi-planar reconstruction (MPR)
- 🧊 3D volume rendering

### 🔹 Long-term
- ✏️ ROI drawing tools
- 🔬 Integration with ITK for advanced image processing

---

## 👨‍💻 Author
Julio Daniel Gil Cano 

🔗 [LinkedIn](https://www.linkedin.com/in/julio-daniel-gil-cano-8bb07752/)

---

## 📄 License

This project is licensed under the MIT License.

You are free to use, modify, and redistribute this project, including for commercial purposes.

See the LICENSE file for more details.