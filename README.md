<div align=center>
<img src="./res/dx12_ultimate_700x525.jpg" width=60%></img>
</div>

# DirectX-Guide

This repo documents my learn-path and gained knowledges about learning DirectX (11 &amp; 12) with C++.

<br>

Contents:
- [Installation](#installation)
- [Setup Installation (Developement)](#setup-installation-developement)
- [Learning Ressources](#learning-ressources)
- [CMake](./docs/cmake.md)
- [Visual Studio](./docs/visual_studio.md)
- [Rendering](./docs/rendering.md)
- [DirectX Learnings](./docs/driectx.md)
<!--FIXME: Audio, Game Input and the Toolkit also! -->
    


<br><br>

---
### Installation

> A Windows OS is required for DirectX developement!

The DirectX framework should be already installed with every windows update.<br>
To check your DirectX drivers just type `dxdiag` into your search bar in windows (or you type it in: `WIN + R`) and hit enter, this will open a window where you can see your driver and which checks your installation. <br>
Explicit downloading is possible via [DirectX End-User Runtime Web Installer](https://www.microsoft.com/en-us/download/details.aspx).

Reference:
- https://support.microsoft.com/en-us/topic/how-to-install-the-latest-version-of-directx-d1f5ffa5-dae2-246c-91b1-ee1e973ed8c2

<br>

You also will need [Git](https://git-scm.com/install/windows), maybe [CMake](https://cmake.org/download/), maybe [Visual Studio](https://visualstudio.microsoft.com/de/) or a C++ Compiler (Clang/G++) which can be all (also CMake) get installed via [MSYS2](https://www.msys2.org/) which is recommend if you do not want to use Visual Studio.<br>

> Notice: Visual Studio do provide good Debugging tools.

> In Visual Studio make sure to click following during the installation:
> - Desktop development with C++ (workload) 
> - Gamedevelopment with C++ (workload)
> - C++-Cmake-tools for Windows (single component) → most likely already marked from one of the once before


<br><br>

---
### Setup

shows different setup solutions, msys, vs, ?

<br>

#### Way 1: Visual Studio

FIXME -> maybe improve this guide

1. [Download Visual Studio here](https://visualstudio.microsoft.com/de/downloads/).
2. Run the installation process and make sure to install C++ and Gamedevelopement tools.
3. Also create a `src` folder
4. Next create a new project and choose "CMake Project" as base project and set the created src folder as folder and a wished name (do not place the project configure file and the project files in the same folder -> do  not check the checkbox). <br>I get now a structure like this:
    ```text
    DirectX-Guide
    ----| README.md
    ----| src
    ---------| DirectX-Guide
    --------------| out
    --------------| CMakeLists.txt
    --------------| CMakePresets.json
    --------------| FirstLearning
    -------------------| FirstLearning.cpp
    -------------------| FirstLearning.h
    -------------------| CMakeLists.txt
    ```
    > But in Visual Studio I do not see the top layer
5. Now change the global CMakeLists.txt (my project name was `DirectX-Guide`):
    ```cmake
    cmake_minimum_required (VERSION 3.26)
    project ("DirectX-Guide" LANGUAGES CXX)

    # Activate Hot Reload for MSVC-Compiler
    if (POLICY CMP0141)
        cmake_policy(SET CMP0141 NEW)
        set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
    endif()

    set(CMAKE_CXX_STANDARD 20)

    # Schließen Sie Unterprojekte ein.
    add_subdirectory ("FirstLearning")
    ```
6. Change now the sub CMakeLists.txt:
    ```cmake
    # Add 3rd Party Libraries
    include("${CMAKE_SOURCE_DIR}/Scripts/FetchLibraries.cmake")


    # Add executables (.cpp/.h)
    file(GLOB_RECURSE ENGINE_SOURCES
        "${CMAKE_SOURCE_DIR}/FirstLearning/src/*.cpp"
    )

    file(GLOB_RECURSE ENGINE_HEADERS
        "${CMAKE_SOURCE_DIR}/FirstLearning/include/*.h"
    )

    add_executable(DirectX-Guide
        FirstLearning.cpp
        ${ENGINE_SOURCES}
        ${ENGINE_HEADERS}
    )

    target_include_directories(FirstLearning PRIVATE "${CMAKE_SOURCE_DIR}/FirstLearning/include")

    # target_link_libraries(FirstLearning PRIVATE sdl)
    target_link_libraries(FirstLearning PRIVATE SDL3::SDL3-static)
    # target_link_libraries(FirstLearning PRIVATE SDL3::SDL3)
    ```
7. Right-Click on the top project folder and add new folder and type `Scripts` + right-click on this new folder and add new file which you name as `FetchLibraries.cmake`
8. Inside of the new created file:
    ```cmake
    cmake_minimum_required (VERSION 3.26)

    include(FetchContent)

    FetchContent_Declare(
        SDL
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.2.28
    )

    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TEST OFF CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(SDL)
    ```
    Which will fetch SDL during building. [See here the official repo](https://github.com/libsdl-org/SDL).

    > SDL is here just an example external lib.


<br><br>

#### Way 2: MSYS

...

<br><br>

#### Way 3: WSL

How the workflow looks like?
-> For DirectX good?? Linux?

<br><br>

#### ?

How the workflow looks like?


<br><br>

---
### Learning Ressources

I can highly recommend the book from Frank Luna and most of the Online Guides (see below). Also some of the Udemy and YouTube courses are very helpful.

- Books:
    - `Intro to Game Programming Using DirectX 12` Second Edition (ISBN: 978-1-68392-916-1) by Frank Luna is somewhat the bible of DirectX and is recommended from many. There is also the First Edition and the same book for DirectX 11 but the code could be deprecated so the newest second edition from 2025 is recommended. [[Amazon Link]](https://www.amazon.de/Intro-Game-Programming-Using-DirectX/dp/1683929160/ref=pd_lpo_d_sccl_1/259-8087391-5088825) [[Thalia Link]](https://www.thalia.de/shop/home/artikeldetails/A1069273797)
    <div align=center><img src="./res/3D_Game_Programming_Using_DirectX12_Frank_Luna_Cover.jpg" width=40%></img></div>

    - `DirectX Compute: High-Performance Compute Programming with DirectX and Compute Shaders` (ISBN: 979-8278114772) by  Kenwright → be warned that this is probably an AI book but maybe can still provide some useful information. Only as side-quest book ok-ish. [[Amazon Link]](https://www.amazon.de/DirectX-Compute-High-Performance-Programming-Shaders/dp/B0G64LD78S/ref=sr_1_1)
    - `DirectX+HLSL/Graphics/Compute All-in-One` (ISBN: 979-8289659729) by  Kenwright with the same warning as before as it is the same author. Only as side-quest book ok-ish. [[Amazon Link]](https://www.amazon.de/DirectX-HLSL-Graphics-Compute-All/dp/B0FFMXPSFN/ref=sr_1_1)
    - `3D-Spieleprogrammierung mit DirectX 9 und C++` (ISBN: 978-3446405967) by  David Scherfgen is nowadays deprecated but I wanted to mention it, as I always wanted to buy and read it. [[Amazon Link]](https://www.amazon.de/3D-Spieleprogrammierung-mit-DirectX-9-C/dp/3446405968/ref=sr_1_4)
- Online Guides:
    - [Raw DirectX 12](https://alain.xyz/blog/raw-directx12)
    - 3dgep
        1. [Initialize DirectX 12](https://www.3dgep.com/learning-directx-12-1/)
        2. [Rendering](https://www.3dgep.com/learning-directx-12-2/)
        3. [Framework](https://www.3dgep.com/learning-directx-12-3/)
        4. [Textures](https://www.3dgep.com/learning-directx-12-4/)
    - [Learning Guide by RYOSUKE](https://whoisryosuke.com/blog/2023/learning-directx-12-in-2023/)
- YouTube Tutorials:
    - [Let's Study | DirectX12 | Intro To 3D Game Programming](https://www.youtube.com/watch?v=3Ow6DsJjIZI)
    - [Beginner tutorial: Your first DirectX 12 application in C++ (Part 1: Project Setup)](https://www.youtube.com/watch?v=3ubqb13Cix4&list=PLD3tf_aBsga1A9B7UoDkM-yObxlLh9pku)
    - [C++ DirectX 12 Game Engine - [S01E01] - Creating Our First Window](https://www.youtube.com/watch?v=2vrEIhAajhM)
    - [Beginner C++ Game Programming Tutorial 0 DirectX [Introduction/Setup]](https://www.youtube.com/watch?v=PwuIEMUFUnQ&list=PLqCJpWy5FohcehaXlCIt8sVBHBFFRVWsx)
    - [Your first triangle in DirectX 12](https://www.youtube.com/watch?v=7kPlfH8mOWE)
    - [Game Engine Programming 029.1 - Setting up graphics rendering | C++ Game Engine](https://www.youtube.com/watch?v=mrxTQAtNFuc&list=PLU2nPsAdxKWQw1qBS9YdFi9hUMazppjV7)
    - [I.0 - Introduction [EN] | DirectX 12 Advanced Tutorial](https://www.youtube.com/watch?v=4nxVCn80BkM&list=PL-m4pn2uJvXGgLezWF3tKWc4Frzc8PzvW)
    - [C++ 3D DirectX Tutorial [Introduction] 0](https://www.youtube.com/watch?v=_4FArgOX1I4&list=PLqCJpWy5Fohd3S7ICFXwUomYW0Wv67pDD)
    - [5 Steps To Start Learning DirectX11](https://www.youtube.com/watch?v=O5qT7HGr_Ek)
    - [DirectX12 3D Game from scratch in C++ (Project Setup Part 1 and stream stuff)](https://www.youtube.com/watch?v=ftf3wDH_WVY)
- Udemy Courses:
    - [The Complete Course of Microsoft DirectX 2025](https://www.udemy.com/course/directx-course/)
    - [Advanced game programming with DirectX 11](https://www.udemy.com/course/advanced-game-programming-with-directx-11/)
- General Informations:
    - [DirectX graphics and gaming](https://learn.microsoft.com/en-us/windows/win32/directx)
    - [Wikipedia](https://en.wikipedia.org/wiki/DirectX)
    - https://visualstudio.microsoft.com/de/vs/features/directx-game-dev/
    - [Article: `GDC 2026: Evolving DirectX for the ML Era on Windows`](https://developer.microsoft.com/en-us/games/articles/2026/03/gdc-2026-evolving-directx-for-ml-era-on-windows/#:~:text=DX%20Linear%20Algebra%20adds%20first,with%20DirectX%20Compute%20Graph%20Compiler)
    - [Direct Input vs Xinput](https://www.powera.com/support/pc-product-support/understanding-directinput-xinput/)
    - [Important Changes from Direct3D 11 to Direct3D 12](https://learn.microsoft.com/en-us/windows/win32/direct3d12/important-changes-from-directx-11-to-directx-12#:~:text=Direct3D%2012%20is%20a%20return,and%20tables%20for%20resource%20access.)
- Repos:
    - https://github.com/microsoft/directxtk12
    - https://github.com/microsoft/directxtk
    - https://github.com/naxl/directx12offline/
- Examples:
    - [Diligent Engine](https://diligentgraphics.com/diligent-engine/architecture/d3d12/) ([or directly here to the samples](https://diligentgraphics.com/diligent-engine/samples/))
    - [DirectX-Graphics-Samples](https://github.com/microsoft/DirectX-Graphics-Samples) ([see MiniEngine](https://github.com/Microsoft/DirectX-Graphics-Samples#miniengine-a-directx-12-engine-starter-kit))
    - [Graphics Programming Weekly Database](https://www.jendrikillner.com/article_database/)
- Others:
    - [DirectX-Specs](https://microsoft.github.io/DirectX-Specs/)
    - [Direct3D 11.3 Functional Specification](https://microsoft.github.io/DirectX-Specs/d3d/archive/D3D11_3_FunctionalSpec.htm)
    - [Developer and Optimization Guide for Intel® Processor Graphics Gen11 API](https://www.intel.com/content/www/us/en/developer/articles/guide/developer-and-optimization-guide-for-intel-processor-graphics-gen11-api.html)
    - [RDNA Performance Guide](https://gpuopen.com/learn/rdna-performance-guide/)
- CMake
    - [Introduction to CMake Crash Course [YouTube]](https://www.youtube.com/watch?v=7YcbaupsY8I&list=WL&index=4)
    - [Build, install and find C/C++ dependencies, CMake and find_package](https://www.youtube.com/watch?v=6GkZnII8Jss&list=WL&index=5&t=227s)
- Setup
    - [Build & Debug C++ on WSL 2 (Windows 11) — Visual Studio & VS Code (Step-by-Step)](https://www.youtube.com/watch?v=XnD35kvIN1U)









