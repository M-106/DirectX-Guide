# # Add 3rd Party Libraries
# include("${CMAKE_SOURCE_DIR}/Scripts/FetchLibraries.cmake")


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
    01_Basics.cpp
    ${ENGINE_SOURCES}
    # ${ENGINE_HEADERS}
)

target_compile_features(DirectXGuide PRIVATE cxx_std_20)

target_include_directories(DirectXGuide PRIVATE 
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Set CMake version
# if (CMAKE_VERSION VERSION_GREATER 3.12)
#   set_property(TARGET DirectXGuide PROPERTY CXX_STANDARD 20)
# endif()
# target_compile_features(DirectXGuide PRIVATE cxx_std_20)


# link external libs
target_link_libraries(DirectXGuide PRIVATE 
    DirectXTK12
    dxc  # manually added/downloaded
    d3d12  # from windows sdk
    dxgi  # from windows sdk
    dxguid  # from windows sdk
    imgui
)





