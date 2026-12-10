# Set CMake Version and general project settings
cmake_minimum_required (VERSION 3.26)
project ("DirectX-Guide" LANGUAGES CXX)

# Activate Hot Reload for MSVC-Compiler
if (POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

# Set Cmake verison
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add external libs
include(cmake/FetchDependencies.cmake)

# Run/add subproject CMake
add_subdirectory ("00_Math")
# add_subdirectory ("00_Setup_Check")
# add_subdirectory ("01_Basics")




