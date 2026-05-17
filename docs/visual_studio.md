[back](../README.md)

# Visual Studio

<br>

Contents:
- [Best Practises / Workflow](#best-practises--workflow)
- [Add External Libs](#add-external-libs)
- [Ressources](#ressources)

<br><br>

---
### Best Practises / Workflow

- Choose "CMAKE-Project" as template/base-project, comes without some bothering Visual Studio things


<br><br>

---
### Add External Libs

If your external lib has a modern CMake integration, the adding process is easy.<br>
You can simply use the Fetch function:
```
include(FetchContent)

# DirectX Toolkit
FetchContent_Declare(
  DirectXTK12
  GIT_REPOSITORY https://github.com/microsoft/DirectXTK12.git
  GIT_TAG may2026
)

FetchContent_MakeAvailable(DirectXTK12)

# link external lib
target_link_libraries(DirectXGuide PRIVATE DirectXTK12)
```

Using this way you have to use the name (in the target linking step) which is defined by the library itself.<br>
You might find the name by:<br>
Search in GitHub or the project / cmake files of the projects after:
- `add_library(`
- `target_include_directories(`
- `install(TARGETS`
If you run the script and it is the wrong name, CMake might say something like `Target "imgui" not found`.

<br><br>


If your external lib does not have an CMake integration or is an old CMake Project than you might have to build the lib by yourself, by adding this in the Cmake file:
```bash
add_library(imgui
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/backends/imgui_impl_dx12.cpp
    external/imgui/backends/imgui_impl_win32.cpp
)

target_include_directories(imgui PUBLIC
    external/imgui
    external/imgui/backends
)

target_link_libraries(DirectXGuide PRIVATE imgui)
```

And downloading / cloning the subproject, also as submodule possible:
```bash
cd your_repo/src/DirectX_Learning
mkdir external
git submodule init
git submodule add https://github.com/ocornut/imgui.git
```

<br><br>

In some cases you should not build the external library again and then you should use pre-compiled/builded versions

For example if using the DirectX Shader Compiler to compile the GPU-hardware code you should download a pre compilation from [GitHub](https://github.com/microsoft/DirectXShaderCompiler/releases?utm_source=chatgpt.com).<br>
Just download a dxc zip file and unzip it under `cd your_repo/src/DirectX_Learning/extrnal/dxc`.<br>
This should contain files like:
```text
/bin/x64/dxcompiler.dll
/bin/x64/dxil.dll
/lib/x64/dxcompiler.lib
/include/dxcapi.h
```

In CMake you can add:
```cmake
add_library(dxc SHARED IMPORTED)

set_target_properties(dxc PROPERTIES
    IMPORTED_IMPLIB "${CMAKE_SOURCE_DIR}/external/dxc/lib/x64/dxcompiler.lib"
    IMPORTED_LOCATION "${CMAKE_SOURCE_DIR}/external/dxc/bin/x64/dxcompiler.dll"
)

target_include_directories(dxc INTERFACE
    "${CMAKE_SOURCE_DIR}/external/dxc/include"
)
```


<br><br>

---
### Ressources

- [Getting Started with Visual Studio for C++ Development](https://www.youtube.com/watch?v=0Io3-cJMvXY)
- [Getting Started with C++ in Visual Studio](https://www.youtube.com/watch?v=W9VxRRtC_-U)
- [C++ in Visual Studio 2026 | Beginner’s Guide](https://www.youtube.com/watch?v=Q7LCWZUyVUk)
- [Visual Studio tutorials | C++](https://learn.microsoft.com/en-us/cpp/get-started/?view=msvc-170)
- [Tutorial: Debug C++ code with Visual Studio](https://learn.microsoft.com/en-us/visualstudio/debugger/getting-started-with-the-debugger-cpp?view=vs-2022)
- [Overview of the profiling tools (C#, Visual Basic, C++, F#)](https://learn.microsoft.com/en-us/visualstudio/profiling/profiling-feature-tour?view=vs-2022&pivots=programming-language-cpp)
- [Performance Profiling | Part 1 An Introduction](https://www.youtube.com/watch?v=FpibK0PKfcI&list=PLReL099Y5nRf2cOurn1hI-gSRxsdbC27C)
- [Visual Studio For Beginners - 2022 and Beyond (Applies in 2026)](https://www.youtube.com/watch?v=VcU2HGsxeII&t=224s)
- [Visual Studio 2026 Windows C++ development tutorial - December 2025 - 2db0e7a3](https://www.youtube.com/watch?v=RTMW_rAdtoc)




