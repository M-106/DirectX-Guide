[back](../README.md)

# Direct X (11 & 12)

<br>

Contents:
- [What is DirectX?](#what-is-directx)
- [Versions](#versions)
- [DirectX 11 vs 12](#directx-11-vs-12)
- [DirectX 11 vs Direct3D 11 vs D3D11 vs D3DX11](#directx-11-vs-direct3d-11-vs-d3d11-vs-d3dx11)
- [Initial-Components](#initial-components)

<!--FIXME: add `DirectXTex` or `DirectXTk` guide with installation and usage -->

<br><br>

---
### What is DirectX?

DirectX is essentially a Swiss Army Knife for developers. It is a collection of several specialized APIs, each handling a specific piece of the multimedia puzzle—graphics, sound, input, and even high-speed data loading.

1. **The Graphics Core**
    This is what most people mean when they say "DirectX".
    - **Direct3D (D3D):** The heavy hitter. It handles all 3D rendering. D3D12 is the modern "low-level" version that allows for extreme optimization, while D3D11 remains a popular, easier-to-use standard.
    - **Direct2D:** Specialized for high-performance 2D vector graphics (think of the sharp lines in a user interface or a 2D game like Hollow Knight).
    - **DirectWrite:** The partner to Direct2D. It handles high-quality text rendering and font management so text looks crisp even when zoomed in.
    - **DXGI (DirectX Graphics Infrastructure):** The "handshake" between the API and your hardware. It handles things like full-screen transitions and identifying which GPU (if you have two) the game should use.
2. **The Input & Control**
    - **GameInput:** The modern unified standard. It is the successor to both XInput and DirectInput, designed to work across Windows and Xbox with lower latency.
    - **XInput:** The classic API for Xbox 360 and Xbox One/Series controllers. It’s simple but limited to 4 controllers and specific button layouts.  
    - **DirectInput (Legacy):** An older API used for "everything else"; flight sticks, racing wheels, and older joysticks. It's rarely used for new games but kept for backward compatibility.
3. **The Audio Suite**
    - **XAudio2:** The current high-level audio engine. It handles 3D spatial sound, reverb, and mixing multiple audio streams (music, dialogue, and sound effects).  
    - **X3DAudio:** An extension of XAudio2 that specifically calculates how sound should change based on where the player is standing relative to a noise.
4. **The Cutting Edge (The "DirectX Ultimate" Era)**
    As of 2026, these are the "Next-Gen" components:
    - **DirectX Raytracing (DXR):** Simulates the physical behavior of light to create realistic reflections, shadows, and global illumination.
    - **DirectStorage:** Bypasses the CPU to let the GPU pull data directly from your NVMe SSD. This is what enables "instant" loading screens and massive open worlds.  
    - **DirectML (Machine Learning):** Used for AI-upscaling (like DLSS/FSR competitors) and NPC AI.
    - **DirectX Compute:** Similiar to DirectML but much less abstract/much more low-level to enable computational communication with the GPU.
    - **DirectX Linear Algebra** (New in 2026): A specialized API for shader-level machine learning, allowing developers to run complex AI math directly inside their graphics code.


<br><br>

---
### Versions

see on wiki after the versions -> history

<br><br>

---
### DirectX 11 vs 12

Reference:
- https://learn.microsoft.com/en-us/windows/win32/direct3d12/important-changes-from-directx-11-to-directx-12

<br><br>

---
### DirectX 11 vs Direct3D 11 vs D3D11 vs D3DX11

That can be very confusion but it is pretty simple and different.<br>
- **DirectX VERSION-Nr.:** Overarching brand name for the API (Application Programming Interface) collection. It includes:
    - Direct3D - 3D graphics
    - Direct2D - 2D graphics
    - DirectWrite - text
    - DirectCompute - GPU calculations
    - ...
- **Direct3D VERSION-Nr.:** Also known as D3D is a specific component of DirectX used for rendering graphics three-dimensionally. This is the actual API which "talks" to your GPU. Developers often refer to Direct3D if they say that they code in DirectX.
- **D3DVERSION-Nr.:** Just another name (shortcut) for the same 3D graphical API from above.
- **D3DXVERSION-Nr.:** Was a utility library for helpful math and other shortcuts. Nowadays it is deprecated and replaced by libraries like `DirectXTex` or `DirectXTk` (DirectX Toolkit).

<br><br>

---
### Initial-Components

Initial components are objects provided by the Graphics API (DirectX) that initialize and define the communication layer between the CPU and the GPU.

Through these components, the application selects the GPU, creates a logical device, defines the rendering pipeline (how data is processed to produce screen frames), and creates GPU resources such as buffers and textures that the CPU can read from or write to and that the GPU can access during rendering.

FIXME -> add components

For example DirectX11 / D3D11 have following components:
FIXME





