# cmake_minimum_required (VERSION 3.26)

include(FetchContent)
set(EXTERNAL_DIR ${CMAKE_SOURCE_DIR}/external)


# DirectX Toolkit
FetchContent_Declare(
  DirectXTK12
  GIT_REPOSITORY https://github.com/microsoft/DirectXTK12.git
  GIT_TAG may2026
)

FetchContent_MakeAvailable(DirectXTK12)



# DirectX Shader Compiler
# FetchContent_Declare(
#   DirectXShaderCompiler
#   GIT_REPOSITORY https://github.com/microsoft/DirectXShaderCompiler.git
#   GIT_TAG v1.10.2605.2
# )

# FetchContent_MakeAvailable(DirectXShaderCompiler)
add_library(dxc SHARED IMPORTED)

set_target_properties(dxc PROPERTIES
    IMPORTED_CONFIGURATIONS "RELEASE;DEBUG"

    IMPORTED_IMPLIB_RELEASE
        "${EXTERNAL_DIR}/dxc/lib/x64/dxcompiler.lib"
    IMPORTED_LOCATION_RELEASE
        "${EXTERNAL_DIR}/dxc/bin/x64/dxcompiler.dll"

    # fallback: use same files for Debug if you don't have debug build
    IMPORTED_IMPLIB_DEBUG
        "${EXTERNAL_DIR}/dxc/lib/x64/dxcompiler.lib"
    IMPORTED_LOCATION_DEBUG
        "${EXTERNAL_DIR}/dxc/bin/x64/dxcompiler.dll"
)

target_include_directories(dxc INTERFACE
    "${EXTERNAL_DIR}/dxc/inc"
)



# ImGUI
# FetchContent_Declare(
#   imgui
#   GIT_REPOSITORY https://github.com/ocornut/imgui.git
#   GIT_TAG v1.92.8
# )

# FetchContent_MakeAvailable(imgui)

# manually do: 
# cd F:/src/DirectX-Guide/src/DirectX-Learning
# mkdir external
# git submodule add https://github.com/ocornut/imgui.git
add_library(imgui
    ${EXTERNAL_DIR}/imgui/imgui.cpp
    ${EXTERNAL_DIR}/imgui/imgui_draw.cpp
    ${EXTERNAL_DIR}/imgui/imgui_tables.cpp
    ${EXTERNAL_DIR}/imgui/imgui_widgets.cpp
    ${EXTERNAL_DIR}/imgui/backends/imgui_impl_dx12.cpp
    ${EXTERNAL_DIR}/imgui/backends/imgui_impl_win32.cpp
)

target_include_directories(imgui PUBLIC
    ${EXTERNAL_DIR}/imgui
    ${EXTERNAL_DIR}/imgui/backends
)

target_link_libraries(imgui PUBLIC
    d3d12
    dxgi
    dxguid
)

target_compile_definitions(imgui PUBLIC
    IMGUI_IMPL_WIN32
    IMGUI_IMPL_DX12
)







