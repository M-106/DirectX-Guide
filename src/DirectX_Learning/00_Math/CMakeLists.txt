# Add executables (.cpp/.h)
#    => maybe remove and add every file
#       seperatly, then missing files will not happen (probably)
#       and changes in the code/cmake run will be better visible
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

file(GLOB_RECURSE ENGINE_HEADERS CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
)

add_executable(DirectXGuide
    Main.cpp
    ${ENGINE_SOURCES}
)

target_compile_features(DirectXGuide PRIVATE cxx_std_20)

target_include_directories(DirectXGuide PRIVATE 
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# link external libs
target_link_libraries(DirectXGuide PRIVATE 
    DirectXTK12
    dxc  # manually added/downloaded
    d3d12  # from windows sdk
    dxgi  # from windows sdk
    dxguid  # from windows sdk
    imgui
)

# copy DirectXShaderCompiler to the folder where the exe also will be
add_custom_command(TARGET DirectXGuide POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${EXTERNAL_DIR}/dxc/bin/x64/dxcompiler.dll"
        $<TARGET_FILE_DIR:DirectXGuide>
)





