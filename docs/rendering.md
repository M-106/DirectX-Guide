[back](../README.md)

# Rendering


<br>

Contents:
- [Rendering Logic Flow](#rendering-logic-flow)
- [Explanations to understad GPU APIs](#explanations-to-understad-gpu-apis)
- [How a Graphics API flow** (DirectX/D3D11, OpenGL, ...) works high-level and per frame](#how-a-graphics-api-flow-directxd3d11-opengl--works-high-level-and-per-frame)

<br><br>

---
### Rendering Logic Flow

Every software have following abstract flow, in the application main there is a main-while loop:
- Get and process Inputs
    - Key
    - MouseButton
    - ControllerButton
    - WindowQuit
    - ...
- Update Logic
    - Movement
    - ...
- Generate Output
    - Rendering
    - Audio
    - ...



<br><br>

---
### Explanations to understad GPU APIs

- A **vertex** is simply a point in 3D space (plus optional forection of the surface (normal) and where the point is on the texture (uv). Most GPUs draw not points but triangles. One vertex is a corner and 3 vertices (3x vertex) is a triangle, many triangles is a mesh and many meshes is a scene.
    ```cpp
    struct Vertex {
        vec3 position;  // where in 3D
        vec3 normal;    // which direction the surface faces
        vec2 uv;        // where on the texture
    };
    ```
- **shaders** are (small) programs which run on the GPU. But there different types of shaders/GPU-programs:
    - **Vertex Shader**: Runs for every vertex once (does not know about triangle, meshes, scene and runs every vertex independently). Target is to calculate its position on the screen, because the vertices are only the local model space values -> (0,0,0) is relative to the model of the vertex not the world and not the scene. Therefore the vertex shader have to make multiple transformations:<br>
    `Object (Model) Space` -> `World Space` -> `View (Camera) Space` -> `Screen Space`<br>
    Or in other words:<br>
    `Local coordinates of the mesh` -> `Where the object is in the scene` -> `Relative to the camera` -> `2D screen coordinates`
    - **Frament Shader**: Runs for every pixel and have the task of:
        - Calculate the color
        - Find the Texture
        - Calculate the lighting
- **Pipeline**/**GPU API**: You can think of it as a factory:
    - The *GPU*/*GPU-Hardware-Units* are the machines on the conveyor belt which calculates and really makes the work / which process the materials (numbers/data). 
    - The *Shaders* are the instructions for the machines on the belt.
    - The *pipeline* is the conveyor belt which defines how we come from numbers and data to pixels. 
    - The *GPU-API* is the factory-manager with who you can talk to and he will manage everything that the conveyor-belt (pipeline) and the factory itself (GPU) can make what you said.
    - The *Vertex/Index/Uniform-Data* are the materials.
    - The *Command Buffer* is the commands.
    - The *Swapchain* is the delivery gate.
- **Buffer**: Buffers are memory-spaces inside the GPU (can read/write these memory-blocks). Important buffer-types are:
    - **Vertex Buffer**: Memory-space which contains vertex data (point data). Gets read by the vertex shader.
    - **Index Buffer**: Memory-space which contains indizes, which get used to build the triangles (the vertices a, b, c build a triangle).
    - **Uniform Buffer**: Memory-space which contains little, constant data. This is for camera/view-projection, light-parameters, object/model-matrices, time and gets used from all shader-instances. Called **Constant Buffer** in DirectX. And to solve a common confusion: They are only constant per frame/draw.
    - **Storage Buffer**: Memory-space which contains big, free-usable data. Shader can read and write these blocks. Can be used for example by particlesimulations.
    - **Staging Buffer**: Memory-space which contains data for CPU to GPU transfer. It is a temporary buffer and is not used by shaders.
    - **Frame Buffer**: Memory-space which contains frames (textur + depth).
    - **Command Buffer**: Memory-space which contains instructions for the GPU.
- **Flow of Buffers**:
    ```text
    CPU:
    - create Buffer
    - fills Buffer
    - updates Buffer (optional)

    GPU:
    - read Buffer during Draw
    ```

<br><br>

---
### How a Graphics API flow** (DirectX/D3D11, OpenGL, ...) works high-level and per frame


1. **Initialize the API (once)**
    - Create instance/device/context
    - Select GPU
    - Create swapchain (framebuffers to present to screen)
2. **Define pipeline state (once)**
    - Shaders (vertex, fragment, ...)
    - Pipeline state (rasterizer -> triangles or lines, blending, depth test)
    - Input layout / vertex formats (how does your data looks like)
3. **Create GPU resources (once, sometimes update per frame)**
    - Buffers (vertex, index, uniform, storage)
    - Textures
    - Descriptor sets / resource bindings<br>
    => they live on the GPU
4. **Acquire a frame**
    - Get the next image from the swapchain
5. **Update per-frame data**
    - Update uniform buffers (camera, transforms, ...)
    - Possibly update dynamic vertex data (-> GPU-side update from CPU-side Logic-Update part in toplevel loop: particles, animated meshes, ...)
6. **Record commands** (into a command buffer)
    - Bind pipeline (tell GPU the pipeline)
    - Bind buffers and decriptors (tell GPU the data)
    - Issure draw calls (start pipeline now)














