# ObjectDetection (minimal scaffold)

Files in this folder:

- `main.cpp` — example program using OpenCV DNN (MobileNet-SSD) and Haar cascades
- `CMakeLists.txt` — build with CMake
- `object_labels.txt` — labels for MobileNet-SSD
- `download_models.ps1` — PowerShell script to download models and cascades

Getting started (Windows PowerShell):

1. Install OpenCV (with C++ libs) and make sure `pkg-config` or CMake can find it.
2. Run the downloader to fetch model files:

```powershell
.\download_models.ps1
```

3. Create a build directory and build with CMake:

```powershell
mkdir build; cd build
cmake ..
cmake --build . --config Release
```

4. Run the program (from the folder containing the models or copy them into the executable folder):

```powershell
.\ObjectDetection.exe
```

Notes:
- The `download_models.ps1` script downloads files from public GitHub repositories. Check the URLs before running.
- If you prefer, you can place your own `haarcascade_*.xml` or MobileNetSSD files in the folder.
