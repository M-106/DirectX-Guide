[back](../README.md)

# DirectX 12

<br>

Contents:
- [What is DirectX?](#what-is-directx)
- [Versions](#versions)
- [The Connection to Xbox](#the-connection-to-xbox)
- [Famous & Best Implementations of DirectX 12](#famous--best-implementations-of-directx-12)
- [Most Famous DirectX Games of All Time](#most-famous-directx-games-of-all-time)
- [DirectX 11 vs 12](#directx-11-vs-12)
- [DirectX 11 vs Direct3D 11 vs D3D11 vs D3DX11](#directx-11-vs-direct3d-11-vs-d3d11-vs-d3dx11)
- [Initial-Components](#initial-components)
- [Datatypes](#datatypes)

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

DirectX was originally created by Microsoft in **1995** (for Windows 95) to solve a simple problem: game developers were sticking to MS-DOS because Windows was too slow for games. DirectX gave developers **direct access** to graphics, audio, and input hardware without going through the slow standard Windows layers.

Over the decades, Direct3D (the graphics part of DirectX) went through a few major milestones:

- **DirectX 1–7 (1995–1999):** The era of the **fixed-function pipeline**. Developers could only configure pre-built rendering steps (DX7 added hardware Transform & Lighting).
- **DirectX 8 (2000):** A massive turning point—introduced **programmable vertex and pixel shaders**, letting developers write custom math for geometry and lighting.
- **DirectX 9 (2002):** One of the longest-lived versions ever. Introduced **HLSL** (High-Level Shader Language), making shader programming much more readable than assembly.
- **DirectX 10 (2006):** Completely dropped the old fixed-function pipeline, introduced the **unified shader architecture** and geometry shaders, and was tied exclusively to Windows Vista.
- **DirectX 11 (2009):** Refined DX10 and added **tessellation**, **compute shaders**, and basic multithreading. It became the industry standard for over a decade.
- **DirectX 12 (2015) & 12 Ultimate (2020):** Shifted to a low-level, explicit API. **DirectX 12 Ultimate** unified modern hardware features—like Raytracing (DXR), Mesh Shaders, and Variable Rate Shading (VRS)—under one standard.



<br><br>

---
### The Connection to Xbox

DirectX is not just used on Xbox—it is literally where the console gets its name. The original Xbox prototype in 1999 was called the **"DirectX Box"**, built around standard PC hardware running a stripped-down version of Windows and DirectX 8.

- **Shared ecosystem:** Because Windows PCs and Xbox consoles run on the same DirectX foundation, developers can build one rendering engine and target both platforms with minimal rewriting.
- **DirectX 12 Ultimate:** With the Xbox Series X|S, Microsoft completely aligned the console and PC feature sets. If a GPU supports DirectX 12 Ultimate on PC, it supports the exact same core graphics features as the Xbox Series X|S.

> Notice that while DirectX originally meant a whole collection of APIs (Direct3D, DirectSound, DirectInput, DirectDraw), today most people say "DirectX" when they specifically mean **Direct3D** (the 3D graphics API).



<br><br>

---
### Famous & Best Implementations of DirectX 12

To see what DirectX 12 can actually do when pushed to its limits, it helps to look at the engines that were specifically engineered around its low-level architecture.

<br><br>

**Forza Horizon 6 — ForzaTech Engine**

<br>

Developed by Turn 10 and Playground Games, **ForzaTech** is a showcase for how Microsoft's own studios use DirectX 12 exclusively.

- **Ray-Traced Reflections & Global Illumination (DXR):** Uses DirectX 12 Raytracing in real time across a massive, dense open world (set in Japan, including Tokyo) rather than limiting RT to photo mode or car garages.
- **DirectX 12 Agility SDK:** Ships with Microsoft's Agility SDK (`D3D12Core.dll`), allowing the engine to use the latest D3D12 runtime features and improved frame pacing without waiting for Windows OS updates.
- **Continuous Asset Streaming & Modern Upscaling:** Combines D3D12's low-overhead multithreaded command lists with fast NVMe streaming for dense city zones, alongside native integration of modern upscalers and frame generation (DLSS 4, FSR 4, XeSS 2.1).

<br><br>

**Alan Wake 2 — Northlight Engine**

<br>

Remedy's proprietary **Northlight Engine** is one of the most technically aggressive DirectX 12 Ultimate implementations ever released.

- **Mandatory Mesh Shaders:** One of the first major games to drop the traditional vertex/index buffer geometry pipeline and require **DX12 Mesh Shaders**. This lets the GPU cull invisible triangles in small clusters (meshlets) before rasterization, massively increasing geometric detail.
- **Full Path Tracing (DXR):** Uses DirectX Raytracing for unified lighting, reflections, and shadows, replacing traditional rasterized shadow maps and screen-space reflections.

<br><br>

**Cyberpunk 2077 — REDengine 4**

<br>

CD Projekt Red's **REDengine 4** became the go-to PC graphics benchmark for DirectX 12's raytracing capabilities.

- **Path Tracing (RT Overdrive):** Pushes DXR to trace multiple bounces of light per pixel in a dense, neon-lit open world, handling thousands of emissive light sources dynamically without pre-baked lightmaps.
- **Async Compute:** Heavy use of D3D12's **Asynchronous Compute Queues** allows the GPU to run post-processing, lighting, and raytracing workloads in parallel with standard geometry rendering, filling idle GPU cycles.

<br><br>

**Unreal Engine 5 (e.g., Senua's Saga: Hellblade II / Fortnite)**

<br>

Epic's **Unreal Engine 5** uses DirectX 12 as its primary Windows backend to power two flagship systems that would be impossible in DirectX 11:

- **Nanite (Virtualized Geometry):** Uses DX12 **Compute Shaders** (and Mesh Shaders on supported hardware) to render film-quality meshes with millions of polygons, automatically scaling detail down to single-pixel triangles without traditional LOD popping.
- **Lumen (Dynamic Global Illumination):** Combines software raytracing with hardware **DXR** to calculate real-time bounce lighting and reflections dynamically as the time of day or environment changes.

> Notice that all of these engines share one thing: they don't just "port" a DX11 renderer to DX12. They rebuild their core pipelines around **DX12 Ultimate** features—like **DXR**, **Mesh Shaders**, and **Async Compute**—to move work off the CPU and let the GPU manage its own workload.

<br><br>

**Rise & Shadow of the Tomb Raider — Foundation Engine (Nixxes Software)**

<br>

Ported to PC by **Nixxes Software**, the modern *Tomb Raider* games are legendary for having some of the cleanest, most well-optimized DirectX 12 implementations ever built—especially at a time when most early DX12 ports ran worse than DX11.

- **Massive CPU Scaling:** In CPU-heavy areas (like the Soviet Installation in *Rise* or Paititi in *Shadow*), Nixxes split command list recording across multiple CPU cores, jumping frame rates dramatically compared to DX11's single-threaded bottleneck.
- **Explicit Multi-GPU & Async Compute:** *Rise of the Tomb Raider* was one of the first games to properly implement **DX12 Explicit Multi-GPU** (achieving up to 40% better scaling over DX11) alongside **Asynchronous Compute** brought over from the Xbox One version.
- **Early DXR Showcase:** *Shadow of the Tomb Raider* was one of the very first titles to ship with **DirectX Raytracing (DXR)** for realistic ray-traced shadows.

<br><br>

**Halo Series — Blam! & Slipspace Engine**

<br>

*Halo* is the franchise most historically tied to DirectX and Xbox. **Halo: Combat Evolved (2001)** was the flagship launch title that proved the original Xbox ("DirectX Box") and **DirectX 8's programmable pixel shaders** could deliver console graphics nobody had seen before (like bump-mapped metallic armor and reflective water).

- **Halo Infinite (Slipspace Engine):** Built specifically for DirectX 12 on PC and Xbox Series X|S. It uses a **GPU-driven rendering pipeline** with heavy **Async Compute** to handle large open-world draw distances and dynamic lighting at high frame rates.
- **Variable Rate Shading (VRS):** Uses DX12 Ultimate's VRS to lower shading resolution in low-detail or fast-moving areas of the screen while keeping sharp edges intact, saving GPU performance without noticeable quality loss.

<br><br>

**Metro Exodus Enhanced Edition — 4A Engine**

<br>

4A Games' **4A Engine** did something almost no other studio dared to do: they released an entire standalone version of the game that **completely deleted the traditional rasterized lighting pipeline** and required a DirectX 12 Ultimate (DXR) GPU just to boot.

- **100% Ray-Traced Global Illumination (RTGI):** Every single light source—from the sun to a tiny lighter or glowing mushroom—casts real-time infinite-bounce lighting via DXR.
- **No Fallback Overhead:** By dropping DX11 and legacy baked lighting entirely, the engine became cleaner, faster, and more predictable, proving that a pure DX12 ray-traced pipeline can run at 60+ FPS even on mid-range hardware.

<br><br>

**Gears 5 — Unreal Engine 4 (The Coalition)**

<br>

Microsoft's studio **The Coalition** is famous for pushing DirectX 12 on Xbox and PC further than almost anyone else—often working directly with Microsoft's DirectX team to test new features before they go public.

- **Tier 2 Variable Rate Shading (VRS):** *Gears 5* was one of the first major games to ship with DX12 VRS on both PC and Xbox Series X, gaining double-digit percentage performance boosts with virtually zero visual downgrade.
- **120 FPS Console Target:** By combining aggressive DX12 multithreading, Async Compute, and dynamic resolution scaling, they turned a heavy AAA shooter into a locked 120 FPS showcase on Xbox Series X|S.



<br><br>

---
### Most Famous DirectX Games of All Time

Before DirectX 12, every major generation of DirectX had a few legendary games that defined what was technically possible on PC and Xbox at the time.

<br><br>

**Tomb Raider (1996) — DirectX 3.0 (Core Design Engine)**

<br>

At a time when 3dfx's proprietary Glide API dominated early 3D gaming, *Tomb Raider* was one of the first major titles to adopt **DirectX 3.0**. It proved that Microsoft's new Windows graphics API could handle true 3D environments and helped push developers away from MS-DOS.

<br><br>

**The Elder Scrolls III: Morrowind (2002) — DirectX 8 (NetImmerse Engine)**

<br>

*Morrowind* was a massive technical turning point for open-world RPGs, using **DirectX 8** to introduce **skeletal animations** and **32-bit textures**. Its real-time reflective pixel-shader water became one of the most famous early showcases of DirectX 8's programmable shaders.

<br><br>

**Half-Life 2 (2004) — DirectX 9 (Source Engine)**

<br>

Valve's **Source Engine** became the gold standard of the **DirectX 9** era. *Half-Life 2* was celebrated for its groundbreaking facial animations and physics, while using DX9 shaders for realistic water reflections, normal mapping, and clean performance scaling across almost any PC hardware of the time.

<br><br>

**Far Cry (2004) — DirectX 9 (CryEngine 1)**

<br>

Crytek's original *Far Cry* was light-years ahead of its competition, introducing **DirectX 9** rendering features and massive, lush outdoor draw distances that set the template for modern shooters.

<br><br>

**Crysis (2007) — DirectX 10 (CryEngine 2)**

<br>

The undisputed king of PC graphics benchmarks ("But can it run Crysis?"). Built around **DirectX 10**, *Crysis* pushed volumetric lighting, dense destructible foliage, and advanced shader effects so hard that high-end GPUs struggled to run it on Ultra settings for years after release.

<br><br>

**Battlefield 3 (2011) — DirectX 11 (Frostbite 2)**

<br>

*Battlefield 3* was one of the first major AAA games to completely drop Windows XP and DirectX 9, making **DirectX 11** mandatory. Frostbite 2 used DX11 compute shaders for deferred lighting, massive destructible environments, and hardware tessellation, setting the visual bar for the entire DX11 generation.

<br><br>

**Grand Theft Auto V (2015 PC) — DirectX 11 (RAGE Engine)**

<br>

When Rockstar brought *GTA V* to PC, it became one of the most impressive **DirectX 11** open-world showcases ever made—delivering huge draw distances, dense city simulation, and high frame rates while scaling cleanly across a massive range of hardware.

> Notice how each of these games didn't just look good—they acted as the "killer app" that convinced gamers to upgrade their GPUs and Windows versions to the next DirectX generation.



<br><br>

---
### DirectX 11 vs 12

The core difference between **DirectX 11 (D3D11)** and **DirectX 12 (D3D12)** is **who does the heavy lifting: the driver or you**.

- **Abstraction & Control:** D3D11 is a higher-level API. The graphics driver automatically handles GPU memory management, resource states, and CPU-GPU synchronization behind the scenes. D3D12 is a low-level ("close to the metal") API—you explicitly manage memory heaps, resource barriers, synchronization (fences), and pre-compiled Pipeline State Objects (PSOs).
- **CPU Overhead:** Because the D3D11 driver has to guess what you are doing and validate states on the fly, it creates a lot of CPU overhead. D3D12 strips this away, giving you predictable performance at the cost of much more boilerplate code.
- **Multithreading:** D3D11 relies on a single `ID3D11DeviceContext` to submit commands, which bottlenecks modern multi-core CPUs. D3D12 replaces this with **Command Lists** and **Command Queues**, allowing multiple CPU threads to record draw calls in parallel and submit them to the GPU simultaneously.

<br><br>

**Why DirectX 12 is the modern standard**

<br>

D3D12 is now the default for modern Windows and Xbox development (and engines like Unreal Engine 5) for three main reasons:

1. **Built for modern hardware:** Today's CPUs have many cores and GPUs are massively parallel. D3D12 removes the single-threaded CPU bottleneck that held D3D11 back.
2. **Exclusive modern features:** Microsoft only adds new GPU hardware features to D3D12—such as **DirectX Raytracing (DXR)**, **Mesh Shaders**, **Variable Rate Shading (VRS)**, and **Work Graphs**. D3D11 is essentially in maintenance mode.
3. **Cross-platform alignment:** D3D12 follows the same explicit, low-level design philosophy as **Vulkan** and **Metal**, making it much easier for modern engines to support multiple platforms with one shared architecture.

> Notice that D3D12 is not automatically "faster" out of the box—a poorly written D3D12 renderer can easily be slower than D3D11. It simply gives you the control to unlock performance and hardware features that D3D11 cannot reach.

Reference:
- https://learn.microsoft.com/en-us/windows/win32/direct3d12/important-changes-from-directx-11-to-directx-12



<br><br>

---
### DirectX 12 vs Direct3D 12 vs D3D12 vs D3DX12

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

- **Factory / Adapter:** Enumerates available GPUs and selects the physical graphics hardware.
- **Logical Device:** Acts as the main interface for creating GPU resources, command objects, descriptor heaps, and pipeline states.
- **Command Queue, Allocator & List:** Replaces the old single device context. Command lists record draw and state commands, allocators manage the backing memory for those commands, and the command queue submits them to the GPU.
- **Swap Chain:** Manages the front and back buffers to present rendered frames to the display.
- **Descriptor Heaps (RTV / DSV):** Blocks of memory that store descriptors (views) binding textures as output surfaces for color (Render Target) and depth/stencil rendering.
- **Fence:** Synchronizes the CPU and GPU so the CPU doesn't overwrite resources that the GPU is still using.

For example DirectX12 / D3D12 has the following components:

- `IDXGIFactory4` / `IDXGIAdapter1` (GPU enumeration and selection)
- `ID3D12Device` (logical device and resource creation)
- `ID3D12CommandQueue` / `ID3D12CommandAllocator` / `ID3D12GraphicsCommandList` (command recording, memory management, and GPU submission)
- `IDXGISwapChain3` (buffer management and frame presentation)
- `ID3D12DescriptorHeap` (stores Render Target Views and Depth/Stencil Views)
- `ID3D12Fence` (CPU-GPU synchronization)



<br><br>

---
### Datatypes


The most important datatypes in DirectXMath are `XMVECTOR` for fast float operations and `XMFLOAT` for storing data. `XMFLOAT` exists as `XMFLOAT2`, `XMFLOAT3`, and `XMFLOAT4`.

<br><br>

**How `XMVECTOR` and `XMFLOAT` are different**

<br>

Even though both store 32-bit `float` values, they are built for completely different jobs:

- **`XMVECTOR` (for calculations):** Always **128 bits (16 bytes)** in size — four 32-bit floats packed together into a single hardware SIMD register (like `__m128` on x86/x64). Because it lives in a SIMD register, the CPU can do math on all 4 floats at the same time in a single instruction. It **must be 16-byte aligned** in memory, which makes it great for local variables and function parameters, but annoying to store in classes or arrays. Also, you cannot access `.x`, `.y`, `.z`, `.w` directly.
- **`XMFLOAT2` / `3` / `4` (for storage):** Regular C++ structs containing 2, 3, or 4 standard 32-bit floats (**64 bits / 8 bytes**, **96 bits / 12 bytes**, or **128 bits / 16 bytes**). They have no alignment requirements, take up only the exact memory you need, and let you access `.x`, `.y`, `.z`, `.w` directly. Use these for class members, vertex buffers, and arrays.

<br><br>

**Switching between them** (Load → Calculate → Store)

<br>

We can easily switch between `XMFLOAT*` and `XMVECTOR` using the built-in load and store functions:

```cpp
// Loads XMFLOAT2/3/4 into XMVECTOR
XMVECTOR XM_CALLCONV XMLoadFloat2(const XMFLOAT2 *pSource);
XMVECTOR XM_CALLCONV XMLoadFloat3(const XMFLOAT3 *pSource);
XMVECTOR XM_CALLCONV XMLoadFloat4(const XMFLOAT4 *pSource);

// Stores XMVECTOR back into XMFLOAT2/3/4
void XM_CALLCONV XMStoreFloat2(XMFLOAT2 *pDestination, FXMVECTOR V);
void XM_CALLCONV XMStoreFloat3(XMFLOAT3 *pDestination, FXMVECTOR V);
void XM_CALLCONV XMStoreFloat4(XMFLOAT4 *pDestination, FXMVECTOR V);

```

In real code, the typical **Load → Calculate → Store** workflow looks like this:

```cpp
// 1. Store data in XMFLOAT3 (e.g., inside a Player or Mesh class)
XMFLOAT3 position(1.0f, 2.0f, 3.0f);
XMFLOAT3 velocity(0.5f, 0.0f, -1.0f);

// 2. Load into 128-bit XMVECTOR registers for fast math
XMVECTOR posVec = XMLoadFloat3(&position);
XMVECTOR velVec = XMLoadFloat3(&velocity);

// 3. Do the calculation (all components added in one SIMD operation)
XMVECTOR newPosVec = XMVectorAdd(posVec, velVec);

// 4. Store the result back into XMFLOAT3
XMStoreFloat3(&position, newPosVec);

```

And here are the official definitions (slightly older SDK version) of the `XMFLOAT` structs:

```cpp
struct XMFLOAT2
{
    float x;
    float y;
    XMFLOAT2() {}
    XMFLOAT2(float _x, float _y) : x(_x), y(_y) {}
    explicit XMFLOAT2(_In_reads_(2) const float *pArray) :
        x(pArray[0]), y(pArray[1]) {}
    XMFLOAT2& operator=(const XMFLOAT2& Float2)
    { x = Float2.x; y = Float2.y; return *this; }
};

struct XMFLOAT3
{
    float x;
    float y;
    float z;
    XMFLOAT3() {}
    XMFLOAT3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    explicit XMFLOAT3(_In_reads_(3) const float *pArray) :
        x(pArray[0]), y(pArray[1]), z(pArray[2]) {}
    XMFLOAT3& operator=(const XMFLOAT3& Float3)
    { x = Float3.x; y = Float3.y; z = Float3.z; return *this; }
};

struct XMFLOAT4
{
    float x;
    float y;
    float z;
    float w;
    XMFLOAT4() {}
    XMFLOAT4(float _x, float _y, float _z, float _w) :
        x(_x), y(_y), z(_z), w(_w) {}
    explicit XMFLOAT4(_In_reads_(4) const float *pArray) :
        x(pArray[0]), y(pArray[1]), z(pArray[2]), w(pArray[3]) {}
    XMFLOAT4& operator=(const XMFLOAT4& Float4)
    { x = Float4.x; y = Float4.y; z = Float4.z; w = Float4.w; return *this; }
};

```

<br><br>

**Getting and setting a single component**

<br>

Because you can't just write `v.x` on an `XMVECTOR`, DirectXMath provides functions to get or set a single component:

```cpp
float XM_CALLCONV XMVectorGetX(FXMVECTOR V);
float XM_CALLCONV XMVectorGetY(FXMVECTOR V);
float XM_CALLCONV XMVectorGetZ(FXMVECTOR V);
float XM_CALLCONV XMVectorGetW(FXMVECTOR V);

XMVECTOR XM_CALLCONV XMVectorSetX(FXMVECTOR V, float x);
XMVECTOR XM_CALLCONV XMVectorSetY(FXMVECTOR V, float y);
XMVECTOR XM_CALLCONV XMVectorSetZ(FXMVECTOR V, float z);
XMVECTOR XM_CALLCONV XMVectorSetW(FXMVECTOR V, float w);

```

Real usage example:

```cpp
XMVECTOR v = XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);

float y = XMVectorGetY(v);      // y = 2.0f
v = XMVectorSetY(v, y + 5.0f);  // v is now (1.0f, 7.0f, 3.0f, 0.0f)

```

<br><br>

**Passing `XMVECTOR` to functions** (SIMD registers vs. stack)

<br>

When we pass `XMVECTOR` parameters into functions, we want as many of them as possible to stay in fast CPU SIMD registers (SSE/SSE2 on x86/x64), where four 32-bit floats are treated as one 128-bit value and processed in a single step.

Because different platforms and calling conventions support a different number of SIMD register parameters, DirectXMath uses preprocessor macros (`XM_CALLCONV`) and `typedef` aliases (`FXMVECTOR`, `GXMVECTOR`, `HXMVECTOR`, `CXMVECTOR`). This is a neat trick: instead of manually rewriting parameter types for every platform, we just use these aliases and the compiler/preprocessor picks the optimal way to pass them:

* Passing by value (`const XMVECTOR`) puts the vector directly into a **SIMD register**.
* Passing by reference (`const XMVECTOR&`) passes a memory address on the **stack**, keeping the value where it already is.

It is easier to understand when you see the actual definitions:

```cpp
// Smaller calling convention: 32-bit Windows with __fastcall (up to 3 SIMD registers)
typedef const XMVECTOR  FXMVECTOR; // 1st - 3rd XMVECTOR parameter (register)
typedef const XMVECTOR& GXMVECTOR; // 4th XMVECTOR parameter (stack)
typedef const XMVECTOR& HXMVECTOR; // 5th & 6th XMVECTOR parameter (stack)
typedef const XMVECTOR& CXMVECTOR; // 7th+ XMVECTOR parameter (stack)

// Bigger calling convention: 32-bit/64-bit Windows with __vectorcall (up to 6 SIMD registers)
typedef const XMVECTOR  FXMVECTOR; // 1st - 3rd XMVECTOR parameter (register)
typedef const XMVECTOR  GXMVECTOR; // 4th XMVECTOR parameter (register)
typedef const XMVECTOR  HXMVECTOR; // 5th & 6th XMVECTOR parameter (register)
typedef const XMVECTOR& CXMVECTOR; // 7th+ XMVECTOR parameter (stack)

```

The rule is simple: use `FXMVECTOR` for the first 3 `XMVECTOR` parameters, `GXMVECTOR` for the 4th, `HXMVECTOR` for the 5th and 6th, and `CXMVECTOR` for any after that.

Here is an official example from DirectXMath:

```cpp
inline XMMATRIX XM_CALLCONV XMMatrixTransformation(
    FXMVECTOR ScalingOrigin,
    FXMVECTOR ScalingOrientationQuaternion,
    FXMVECTOR Scaling,
    GXMVECTOR RotationOrigin,
    HXMVECTOR RotationQuaternion,
    HXMVECTOR Translation
);

```

Note that if you have normal non-`XMVECTOR` parameters (like `float`, `int`, or `bool`) in between, **they do not count** toward the `FXMVECTOR`/`GXMVECTOR` limit. You only count the `XMVECTOR` parameters:

```cpp
// Non-XMVECTOR parameters (float, bool) are ignored when counting FXMVECTOR slots
XMVECTOR XM_CALLCONV CalculateMovement(
    FXMVECTOR position,    // 1st XMVECTOR -> FXMVECTOR
    float deltaTime,       // normal float -> doesn't count
    FXMVECTOR velocity,    // 2nd XMVECTOR -> FXMVECTOR
    bool applyGravity,     // normal bool  -> doesn't count
    FXMVECTOR gravity,     // 3rd XMVECTOR -> FXMVECTOR
    GXMVECTOR windForce    // 4th XMVECTOR -> GXMVECTOR
)
{
    XMVECTOR totalForce = windForce;
    if (applyGravity)
    {
        totalForce = XMVectorAdd(totalForce, gravity);
    }

    XMVECTOR step = XMVectorScale(XMVectorAdd(velocity, totalForce), deltaTime);
    return XMVectorAdd(position, step);
}

```

To BE CONTINUED...

> Notice that the `XM` stands for **DirectX Math**.
> Also notice that most of the declarations here use the `inline` keyword, because DirectXMath is completely written in header files — meaning the headers contain not only the declarations, but also the definitions. Normally, this would cause a linker error if multiple `.cpp` files include the same header, because C++ allows multiple declarations of the same function, but only **one** definition (the One Definition Rule). The `inline` keyword tells the linker: *"Hey, ignore it if this gets defined multiple times across files, it's the exact same definition."*
> This touches on the core reason why we even use `.cpp` and `.h`/`.hpp` files in the first place: to separate declaration from definition so we can share declarations across many files without duplicating definitions.

```














