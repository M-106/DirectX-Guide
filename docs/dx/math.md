[back](../README.md)

# DirectX 12

<br>

Contents:
- [Math Basics](#math-basics)
    - [Vector Algebra](#vector-algebra)
    - [Matrix Algebra](#matrix-algebra)
    - [Transformations](#transformations)
- [DirectXMath Overview](#directxmath-overview)
    - [Storage vs. SIMD Types](#storage-vs-simd-types)
    - [Calling Conventions & Register Slots](#calling-conventions--register-slots)
    - [Constant Vector Values](#constant-vector-values)
    - [Constants & Utilities (Miscellaneous)](#constants--utilities-miscellaneous)
- [Vectors in DirectXMath](#vectors-in-directxmath)
    - [Load → Calculate → Store](#load--calculate--store)
    - [Setters & Component Access](#setters--component-access)
    - [Overloaded Operators](#overloaded-operators)
    - [Vector Functions](#vector-functions)
- [Matrices in DirectXMath](#matrices-in-directxmath)
    - [Load → Calculate → Store](#load--calculate--store-1)
    - [Transformation Matrices](#transformation-matrices)
    - [Transforming Points vs. Vectors](#transforming-points-vs-vectors)
    - [View & Projection](#view--projection)
    - [Core & Algebra](#core--algebra)
- [SimpleMath (DirectXTK12 Wrapper)](#simplemath-directxtk12-wrapper)

<br>

> Notice that the `XM` (for example in `XMVECTOR`) stands for **DirectX Math**.
> Also notice that most of the declarations here use the `inline` keyword, because DirectXMath is completely written in header files — meaning the headers contain not only the declarations, but also the definitions. Normally, this would cause a linker error if multiple `.cpp` files include the same header, because C++ allows multiple declarations of the same function, but only **one** definition (the One Definition Rule). The `inline` keyword tells the linker: *"Hey, ignore it if this gets defined multiple times across files, it's the exact same definition."*
> This touches on the core reason why we even use `.cpp` and `.h`/`.hpp` files in the first place: to separate declaration from definition so we can share declarations across many files without duplicating definitions.

<br><br>

---
### Math Basics

(heavily simplified, for a short visiting game dev)

-> See chapters below.

Hier sind die beiden fehlenden Kapitel **`Vector Algebra`** und **`Matrix Algebra`** – exakt im gleichen lockeren, praxisnahen Englisch und in derselben Formatierung wie dein `Transformations`-Kapitel (und fertig zum direkten Einfügen in deine `math.md`):

```markdown
<br><br>

---
#### Vector Algebra

<br>

Vectors are the bread and butter of 3D game development. Mathematically, a vector is just an ordered list of numbers `(x, y, z)`. Visually, you can think of it as an **arrow** with two properties: a **direction** and a **length** (magnitude).

Why do we need them? Because in games, almost everything is either a position or a direction:
- **Where is the player?** Position `(10, 2, -5)`.
- **Which way is the camera looking?** Direction `(0, 0, 1)`.
- **How fast is the bullet moving?** Velocity `(0, 0, 50)`.

<br><br>

**Core Vector Operations**

| Operation | What it does in a Game | How it works |
| --- | --- | --- |
| **Add (`u + v`)** | Move a player by their velocity each frame (`pos += vel * dt`), or combine two forces (gravity + wind). | Add component-wise: `(ux + vx, uy + vy, uz + vz)`. |
| **Subtract (`B - A`)** | Find the arrow pointing **from `A` to `B`** (e.g., direction from enemy to player to shoot at them). | Subtract component-wise: `(Bx - Ax, By - Ay, Bz - Az)`. |
| **Scalar Multiply (`k * v`)** | Speed up, slow down, or flip a vector (e.g., `2 * forward` is twice as far; `-forward` is backward). | Multiply every component by `k`: `(kx, ky, kz)`. |
| **Length / Magnitude (`\|v\|`)** | Find the distance between two points (using `\|B - A\|`). | $\sqrt{x^2 + y^2 + z^2}$ (use **LengthSq** to skip the slow `sqrt` when only comparing distances). |
| **Normalize (`v / \|v\|`)** | Keep the direction, but force the length to exactly **`1`**. Crucial for movement so diagonal walking isn't faster than straight walking. | Divide each component by the vector's length. |

<br><br>

**Dot Product & Cross Product (The 2 Superpowers)**

Almost every clever game mechanic (AI vision cones, lighting, jumping off slopes, building camera axes) comes down to these two operations:

- **Dot Product (`u · v`) → returns a single `float`:**
  Measures **how much two vectors point in the same direction**. If both vectors are normalized (length `1`):
  - `dot == 1.0`: pointing in the exact same direction.
  - `dot == 0.0`: perpendicular (90° angle).
  - `dot == -1.0`: pointing in exact opposite directions.
  - *Game examples:* Checking if an enemy can see the player (FOV cone), or calculating how much sunlight hits a wall.

- **Cross Product (`u × v`) → returns a new `vector`:**
  Creates a vector that is **perpendicular (90°)** to *both* input vectors.
  - *Game examples:* Finding the "right" vector of a camera from `up` and `forward`, or calculating the surface normal of a triangle for lighting and physics.
  - *Order matters:* `u × v` points in the exact opposite direction of `v × u`.


<br><br>

---
#### Matrix Algebra

<br>

If a vector is a single arrow or point, a **matrix** is a **grid of numbers** (in 3D graphics almost always **4×4**). Think of it as a compact **recipe table** that stores transformations (scaling, rotating, translating) or coordinate-system conversions so the GPU can apply them super fast.

<br><br>

**Core Matrix Concepts**

| Concept | What it does in a Game | How it works |
| --- | --- | --- |
| **Identity Matrix (`I`)** | The "do nothing" matrix (like multiplying a number by `1`). Default starting state for any object that hasn't moved or rotated yet. | `1`s on the diagonal, `0`s everywhere else. |
| **Matrix Multiplication (`A * B`)** | **Combines** multiple transformations into one single matrix (e.g., `World = S * R * T`). | Combines rows of `A` with columns of `B` using dot products. **Order matters:** `A * B != B * A`. |
| **Transpose (`Mᵀ`)** | Swaps rows and columns. In DirectX, we often transpose matrices before sending them to HLSL shaders (row-major CPU → column-major GPU). | Entry at `(row, col)` moves to `(col, row)`. |
| **Inverse (`M⁻¹`)** | **Undoes** a transformation (`M * M⁻¹ = I`). Essential for going backwards between coordinate spaces (e.g., turning a 2D mouse click on screen into a 3D ray in the world). | Only exists if the matrix is invertible (determinant != `0`). For pure rotations, `M⁻¹ == Mᵀ` (super cheap!). |
| **Determinant (`det(M)`)** | Tells you how much the matrix scales volume, and whether it can be inverted. | If `det == 0`, the matrix squashes space flat and cannot be inverted. |

<br><br>

**Row-Major vs. Column-Major (Classic Bug Warning)**

Different tools store the 16 numbers of a 4×4 matrix in memory differently:
- **DirectXMath (CPU):** Uses **row-major** matrices and **row vectors** → you multiply left-to-right: `v_world = v_local * S * R * T`.
- **HLSL (GPU shaders):** Defaults to **column-major** storage unless told otherwise. That's why you will almost always see `XMMatrixTranspose(...)` right before uploading a matrix to a Constant Buffer.

```

<br><br>

---
#### Transformations

<br>

Transformations are recipe-tablets (4x4 matrices) with which we can move, rotate, scale and calculate triangles (or other geometrical figures, but the GPU uses triangles as the smallest unit to build together more complex shapes) into another coordinate system.

Why do we need that? Because the GPU does not understand "Put the sword into the hand of the knight and rotate the camera" -> the GPU only understands numbers and so we have to represent everything mathematically.

<br><br>

**Why Matrices?**

One 3D-model, for example a character, consists of thousands of edge points `(x, y, z)`. If you move the character you could compute the change/new position for every frame, but with matrices you can abstract the problem and compute it much more efficiently.
We not only have unified and fast tools (for scaling, rotating and moving), but also reversible tools, which can be beneficial.

<br><br>

**Linear vs. Affine Transformations (and `w` trick)**

Linear transformations stretch, compress (scale) or rotate the coordinate system / an object, but the origin point stays the same.<br>
In comparison to that, an affine transformation can also move (translate) a coordinate system / an object -> It first scales/rotates and then moves.

So that we can represent every transformation as a 4x4 matrix, we add an additional number `w` behind every vector and point.
- Point `(x, y, z, 1)`: Has a location in space, so it has to move during a move-transformation.
- Direction Vector `(x, y, z, 0)`: Only shows the direction and intensity (magnitude), so it should not change position, because it does not store position information.

<br><br>

**3 Key-Transformations**

| Component | Function in Game | How it works | Reverse it |
| --- | --- | --- | --- |
| Scaling (S) | Increases or reduces the size of objects or makes them flatter or thicker. E.g. Mario gets bigger or a door gets thinner. | Multiplies `x, y, z` with `sx, sy, sz`. | Divide by `sx, sy, sz` (`1/s`). |
| Rotating (R) | Rotates an object around an axis. E.g. opening a door. | Rotates axis-directions `i, j, k` with sine and cosine. | Rotate in reverse. For pure rotations, just transpose (super cheap). |
| Translation (T) | Moves an object to another location. E.g. moving the character, firing a gun. | Adds an offset `bx, by, bz`, but only if `w = 1`. | Add the negative offset `-b`. |

<br><br>

**Combine Matrices**

One good reason why we express transformations with the same 4x4 matrices is that we can combine these matrices first and then apply the result.

So instead of applying first `S`, then `R`, then `T` to every vertex, we multiply them into `S * R * T` once. This reduces our computations by hundreds of thousands per transformation. But the order is very important! It matters whether we first walk 100 meters and then rotate 40 degrees, or first rotate and then walk 100 meters. Keep that in mind.

<br><br>

**Change of Coordinate**

A very important topic is the computation of how different coordinate systems relate to each other, and therefore where object A (whose numbers are described in coordinate system A) sits in coordinate system B.<br>
In games, objects are often described in the world coordinate system, model-specific parts in local space, and in the end we want to know where everything is in the view/camera space of the player so we can render it.

For example:
- **Local / Model Space:** The sword grip is at `(0, 0, 0)`.
- **World Space:** The sword lays on the table at `(12, 1, -4)`.
- **View / Camera Space:** Where is the sword relative to the player's camera? (to check visibility).

With that in mind, a chair can "move" while standing still when two coordinate systems change position relative to each other. More precisely, the chair does not move in the world coordinate system, but because the view coordinate system changes (as the player walks), the chair gets a new position in view space.

<br><br>

---
### DirectXMath Overview

<br><br>

#### Storage vs. SIMD Types

<br>

The most important datatypes in DirectXMath are split into **SIMD calculation types** and **plain storage types**:

**Vectors:**
- **`XMVECTOR` (for calculations):** Always **128 bits (16 bytes)** in size — four 32-bit floats packed together into a single hardware SIMD register (like `__m128` on x86/x64). Because it lives in a SIMD register, the CPU can do math on all 4 floats at the same time in a single instruction. It **must be 16-byte aligned** in memory, which makes it great for local variables and function parameters, but annoying to store in classes or arrays. Also, you cannot access `.x`, `.y`, `.z`, `.w` directly.
- **`XMFLOAT2` / `3` / `4` (for storage):** Regular C++ structs containing 2, 3, or 4 standard 32-bit floats (**64 bits / 8 bytes**, **96 bits / 12 bytes**, or **128 bits / 16 bytes**). They have no alignment requirements, take up only the exact memory you need, and let you access `.x`, `.y`, `.z`, `.w` directly. Use these for class members, vertex buffers, and arrays.

**Matrices:**
- **`XMMATRIX` (for calculations):** A 4x4 matrix made of four 128-bit `XMVECTOR` rows (**512 bits / 64 bytes** total). It is 16-byte aligned and designed for local variables and intermediate math — not for storing inside structs, constant buffers, or arrays.
- **`XMFLOAT4X4` (for storage):** A plain C++ struct holding 16 `float` values (**64 bytes**, row-major) with no strict alignment requirements. You can read/write individual entries directly via `_11`..`_44` or `m[row][col]`. (Smaller storage variants like `XMFLOAT3X3` and `XMFLOAT4X3` also exist.)

<br>

> Notice the following for initializing:
```cpp
// In C++ / DirectXMath, there are several ways to initialize an XMFLOAT3
// with the same result (x = 1.0f, y = 2.0f, z = 3.0f):
//   XMFLOAT3 position(1.0f, 2.0f, 3.0f);                // Direct constructor call
//   XMFLOAT3 position{1.0f, 2.0f, 3.0f};                // Direct list-initialization (prevents narrowing)
//   XMFLOAT3 position = {1.0f, 2.0f, 3.0f};             // Copy list-initialization (also handy for return { ... })
//   XMFLOAT3 position = XMFLOAT3(1.0f, 2.0f, 3.0f);     // Explicit temporary construction
// All four typically compile to the same machine code in release builds;
// brace initialization (type var{params} -> the second version) is popular in modern C++ for consistency.
```

<br>

Here are the official definitions (slightly older SDK version) of the `XMFLOAT` structs:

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

#### Calling Conventions & Register Slots

<br>

When we pass `XMVECTOR` parameters into functions, we want as many of them as possible to stay in fast CPU SIMD registers (SSE/SSE2 on x86/x64), where four 32-bit floats are treated as one 128-bit value and processed in a single step.

Because different platforms and calling conventions support a different number of SIMD register parameters, DirectXMath uses preprocessor macros (`XM_CALLCONV`) and `typedef` aliases (`FXMVECTOR`, `GXMVECTOR`, `HXMVECTOR`, `CXMVECTOR`).

- Passing by value (`const XMVECTOR`) puts the vector directly into a **SIMD register**.
- Passing by reference (`const XMVECTOR&`) passes a memory address on the **stack**, keeping the value where it already is.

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

For matrices, a single `XMMATRIX` counts as **four** `XMVECTOR` parameter slots:
- **`FXMMATRIX`:** First matrix parameter.
- **`CXMMATRIX`:** Second and any subsequent matrix parameters.

```cpp
inline XMMATRIX XM_CALLCONV XMMatrixMultiply(
    FXMMATRIX M1,
    CXMMATRIX M2
);
```

Non-`XMVECTOR` parameters (like `float`, `int`, or `bool`) **do not count** toward the register limit:

```cpp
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

<br><br>

#### Constant Vector Values

<br>

For fixed constant vectors with distinct float values, DirectXMath recommends `XMVECTORF32` (alongside `XMVECTORI32`, `XMVECTORU32`, or `XMVECTORU8` for integer/byte constants). These are union/struct wrappers that convert implicitly to `XMVECTOR`:

- **`XMVECTORF32`**: Four constant `float` values (`float f[4]`).
- **`XMVECTORI32`**: Four constant signed 32-bit integers (`int32_t i[4]`).
- **`XMVECTORU32`**: Four constant unsigned 32-bit integers (`uint32_t u[4]`).
- **`XMVECTORU8`**: Sixteen constant unsigned bytes (`uint8_t u[16]`), often used for masks or permutation indices.

```cpp
static const XMVECTORF32 g_CascadeOffsets = { 0.0f, 0.25f, 0.5f, 1.0f };
static const XMVECTORF32 g_LightDir = { -0.57735f, -0.57735f, -0.57735f, 0.0f };

XMVECTOR scaled = XMVectorMultiply(someVector, g_CascadeOffsets);
```

> Why not use `XMVECTOR` as a constant variable? Because defining a constant requires initializing its fixed values, and `XMVECTOR` is a SIMD register type that does not directly support portable `{ ... }` initialization.
> **If you want to store your const data, use `XMFLOAT4`; if you want to compute with it directly, use `XMVECTORF32`.**

<br><br>

#### Constants & Utilities (Miscellaneous)

<br>

> *"Miscellaneous"* simply means a collection of small, assorted constants and helper functions that do not belong to a larger category like vectors, matrices, or quaternions.

The DirectXMath library defines the following constants useful for approximating expressions involving $\pi$:

```cpp
const float XM_PI      = 3.141592654f; // pi
const float XM_2PI     = 6.283185307f; // 2 * pi
const float XM_1DIVPI  = 0.318309886f; // 1 / pi
const float XM_1DIV2PI = 0.159154943f; // 1 / (2 * pi)
const float XM_PIDIV2  = 1.570796327f; // pi / 2
const float XM_PIDIV4  = 0.785398163f; // pi / 4
```

Inline functions for converting between radians and degrees:

```cpp
inline float XMConvertToRadians(float fDegrees)
{
    return fDegrees * (XM_PI / 180.0f);
}

inline float XMConvertToDegrees(float fRadians)
{
    return fRadians * (180.0f / XM_PI);
}
```

Scalar min/max helpers (`XMMin` and `XMMax`) for single values (use `XMVectorMin` / `XMVectorMax` for `XMVECTOR`s):

```cpp
template<class T> inline T XMMin(T a, T b) { return (a < b) ? a : b; }
template<class T> inline T XMMax(T a, T b) { return (a > b) ? a : b; }
```

**Extra Scalar Helpers & Angle Utilities:**
- `XMScalarNearEqual(float S1, float S2, float Epsilon)`: Checks whether two floating-point values are within `Epsilon` of each other — much safer than `==` after floating-point math.
- `XMScalarModAngle(float Value)`: Wraps an angle in radians into the `[-XM_PI, XM_PI)` range.
- `XMScalarSin` / `XMScalarCos` / `XMScalarSinCos`: Scalar trigonometric helpers (plus `*Est` variants when trading a bit of precision for speed).

```cpp
float fovRadians = XMConvertToRadians(60.0f);
float clampedAngle = XMMin(fovRadians, XM_PIDIV2);

if (XMScalarNearEqual(XMConvertToDegrees(XM_PIDIV2), 90.0f, 0.0001f))
{
    // Nearly equal within tolerance
}
```

<br><br>

---
### Vectors in DirectXMath

<br><br>

#### Load → Calculate → Store

<br>

Switch between `XMFLOAT*` and `XMVECTOR` using the built-in load and store functions:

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

Typical **Load → Calculate → Store** workflow:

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

<br><br>

#### Setters & Component Access

<br>

Because you cannot write `v.x` directly on an `XMVECTOR`, DirectXMath provides getter/setter helpers for single components:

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

```cpp
XMVECTOR v = XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);
float y = XMVectorGetY(v);      // y = 2.0f
v = XMVectorSetY(v, y + 5.0f);  // v is now (1.0f, 7.0f, 3.0f, 0.0f)
```

To build or broadcast values across all four SIMD lanes:

| Function | Explanation | Example |
| --- | --- | --- |
| `XMVectorZero()` | Returns an `XMVECTOR` with all four components set to `0.0f`. | `XMVECTOR z = XMVectorZero();` |
| `XMVectorSplatOne()` | Returns an `XMVECTOR` with all four components set to `1.0f`. | `XMVECTOR ones = XMVectorSplatOne();` |
| `XMVectorSet(x, y, z, w)` | Builds an `XMVECTOR` from four individual `float` values. | `XMVECTOR v = XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);` |
| `XMVectorSetInt(x, y, z, w)` | Builds an `XMVECTOR` from four `uint32_t` values (bit patterns / masks). | `XMVECTOR mask = XMVectorSetInt(0xFFFFFFFFu, 0u, 0xFFFFFFFFu, 0u);` |
| `XMVectorReplicate(Value)` | Copies a single `float` value into all four lanes `(Value, Value, Value, Value)`. | `XMVECTOR s = XMVectorReplicate(0.5f);` |
| `XMVectorReplicateInt(Value)` | Copies a single `uint32_t` value into all four lanes. | `XMVECTOR m = XMVectorReplicateInt(0xFFFFFFFFu);` |
| `XMVectorSplatX/Y/Z/W(V)` | Copies the `x`, `y`, `z`, or `w` component of `V` into all four lanes. | `XMVECTOR sy = XMVectorSplatY(v);` |
| `XMVectorSetBinaryConstant(C0, C1, C2, C3)` | Sets each component to `0.0f` or `1.0f` using compile-time literal constants (`0` or `1`). | `XMVECTOR b = XMVectorSetBinaryConstant(1, 0, 1, 0);` |

> Also see the real code for this at [../../src/DirectX_Learning/00_Math/src/MathFunctionDemo.cpp](../../src/DirectX_Learning/00_Math/src/MathFunctionDemo.cpp).

<br><br>

#### Overloaded Operators

<br>

In C++, DirectXMath provides overloaded operators on `XMVECTOR` for common component-wise arithmetic and scalar scaling:

```cpp
XMVECTOR XM_CALLCONV operator+ (FXMVECTOR V);
XMVECTOR XM_CALLCONV operator- (FXMVECTOR V);
XMVECTOR& XM_CALLCONV operator+= (XMVECTOR& V1, FXMVECTOR V2);
XMVECTOR& XM_CALLCONV operator-= (XMVECTOR& V1, FXMVECTOR V2);
XMVECTOR& XM_CALLCONV operator*= (XMVECTOR& V1, FXMVECTOR V2);
XMVECTOR& XM_CALLCONV operator/= (XMVECTOR& V1, FXMVECTOR V2);
XMVECTOR& operator*= (XMVECTOR& V, float S);
XMVECTOR& operator/= (XMVECTOR& V, float S);
XMVECTOR XM_CALLCONV operator+ (FXMVECTOR V1, FXMVECTOR V2);
XMVECTOR XM_CALLCONV operator- (FXMVECTOR V1, FXMVECTOR V2);
XMVECTOR XM_CALLCONV operator* (FXMVECTOR V1, FXMVECTOR V2);
XMVECTOR XM_CALLCONV operator/ (FXMVECTOR V1, FXMVECTOR V2);
XMVECTOR XM_CALLCONV operator* (FXMVECTOR V, float S);
XMVECTOR XM_CALLCONV operator* (float S, FXMVECTOR V);
XMVECTOR XM_CALLCONV operator/ (FXMVECTOR V, float S);
```

Keep two practical details in mind:
- **`*` and `/` between two `XMVECTOR`s are component-wise** (`x * x`, `y * y`, `z * z`, `w * w`), **not** dot products or cross products; use `XMVector3Dot` or `XMVector3Cross` for those.
- For specialized SIMD operations (dot products, clamping, swizzling/permuting), call the dedicated `XMVector*` functions.

```cpp
XMVECTOR position = XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);
XMVECTOR velocity = XMVectorSet(4.0f, 0.0f, -2.0f, 0.0f);
float deltaTime = 0.016f;

position += (velocity * deltaTime);
XMVECTOR negated = -position;
```

<br><br>

#### Vector Functions

<br>

`XMVector3*` functions operate on 3D vectors (with `XMVector2*` and `XMVector4*` equivalents). Operations that mathematically return a scalar (`XMVector3Length`, `XMVector3LengthSq`, `XMVector3Dot`, `XMVector3AngleBetweenVectors`) return `(s, s, s, s)` inside an `XMVECTOR` so you can keep chaining SIMD operations before extracting a `float` (e.g., `XMVectorGetX`).

```cpp
XMVECTOR v1 = XMVectorSet(3.0f, 0.0f, 0.0f, 0.0f);
XMVECTOR v2 = XMVectorSet(0.0f, 4.0f, 0.0f, 0.0f);

XMVECTOR cross = XMVector3Cross(v1, v2);       // (0, 0, 12, 0)
XMVECTOR reflected = XMVector3Reflect(XMVector3Normalize(v1), XMVector3Normalize(v2));
float lenSq = XMVectorGetX(XMVector3LengthSq(v1)); // 9.0f (avoids sqrt)
```

| Function | Explanation | Example |
| --- | --- | --- |
| `XMVector3Length(V)` | Computes the 3D length (magnitude) of `V` across all four lanes. | `XMVECTOR len = XMVector3Length(v);` |
| `XMVector3LengthSq(V)` | Computes the squared 3D length of `V`; avoids `sqrt` for comparisons. | `XMVECTOR lenSq = XMVector3LengthSq(v);` |
| `XMVector3Dot(V1, V2)` | Computes the 3D dot product of `V1` and `V2` across all four lanes. | `XMVECTOR dp = XMVector3Dot(v1, v2);` |
| `XMVector3Cross(V1, V2)` | Computes the 3D cross product `V1 x V2` (perpendicular to both inputs). | `XMVECTOR cross = XMVector3Cross(v1, v2);` |
| `XMVector3Normalize(V)` | Returns a unit-length 3D vector pointing in the same direction as `V`. | `XMVECTOR norm = XMVector3Normalize(v);` |
| `XMVector3Orthogonal(V)` | Returns a 3D vector perpendicular to `V`. | `XMVECTOR ortho = XMVector3Orthogonal(v);` |
| `XMVector3AngleBetweenVectors(V1, V2)` | Computes the angle in radians between `V1` and `V2` across all four lanes. | `XMVECTOR angle = XMVector3AngleBetweenVectors(v1, v2);` |
| `XMVector3ComponentsFromNormal(&pParallel, &pPerpendicular, V, Normal)` | Splits `V` into components parallel and perpendicular to `Normal`. | `XMVector3ComponentsFromNormal(&par, &perp, v, n);` |
| `XMVector3Equal(V1, V2)` | Returns `true` if `x`, `y`, and `z` of `V1` and `V2` are equal. | `bool eq = XMVector3Equal(v1, v2);` |
| `XMVector3NotEqual(V1, V2)` | Returns `true` if any of `x`, `y`, or `z` differs. | `bool neq = XMVector3NotEqual(v1, v2);` |
| `XMVector3NearEqual(V1, V2, Epsilon)` | Returns `true` if `x`, `y`, and `z` are equal within `Epsilon` (important for float precision). | `bool eq = XMVector3NearEqual(v1, v2, XMVectorReplicate(0.001f));` |

> Also see the real code for this at [../../src/DirectX_Learning/00_Math/src/MathVectorDemo.cpp](../../src/DirectX_Learning/00_Math/src/MathVectorDemo.cpp).

<br><br>

---
### Matrices in DirectXMath

<br><br>

#### Load → Calculate → Store

<br>

Use `XMLoadFloat4x4` and `XMStoreFloat4x4` to move matrices across the SIMD boundary:

```cpp
XMMATRIX XM_CALLCONV XMLoadFloat4x4(const XMFLOAT4X4 *pSource);
void XM_CALLCONV XMStoreFloat4x4(XMFLOAT4X4 *pDestination, FXMMATRIX M);
```

Typical workflow (including transposing before uploading to an HLSL constant buffer if your shader expects column-major matrices):

```cpp
XMFLOAT4X4 worldStorage;
XMFLOAT4X4 viewStorage;
XMFLOAT4X4 projStorage;

XMMATRIX world = XMLoadFloat4x4(&worldStorage);
XMMATRIX view  = XMLoadFloat4x4(&viewStorage);
XMMATRIX proj  = XMLoadFloat4x4(&projStorage);

XMMATRIX wvp = XMMatrixMultiply(XMMatrixMultiply(world, view), proj);

XMFLOAT4X4 wvpForShader;
XMStoreFloat4x4(&wvpForShader, XMMatrixTranspose(wvp));
```

<br><br>

#### Transformation Matrices

<br>

DirectXMath matrices are **row-major** by default. Combine them in **Scale → Rotate → Translate** order:

| Function | Explanation | Example |
| --- | --- | --- |
| `XMMatrixScaling(ScaleX, ScaleY, ScaleZ)` | Builds a scaling matrix from scalar factors. | `XMMATRIX s = XMMatrixScaling(2.0f, 1.0f, 2.0f);` |
| `XMMatrixScalingFromVector(Scale)` | Builds a scaling matrix from `(sx, sy, sz)` in an `XMVECTOR`. | `XMMATRIX s = XMMatrixScalingFromVector(scaleVec);` |
| `XMMatrixRotationX/Y/Z(Angle)` | Builds a rotation matrix around the X, Y, or Z axis (radians, clockwise). | `XMMATRIX r = XMMatrixRotationY(XMConvertToRadians(45.0f));` |
| `XMMatrixRotationAxis(Axis, Angle)` | Builds a rotation matrix around an arbitrary axis vector. | `XMMATRIX r = XMMatrixRotationAxis(axis, angle);` |
| `XMMatrixRotationQuaternion(Quaternion)` | Builds a rotation matrix from a unit quaternion. | `XMMATRIX r = XMMatrixRotationQuaternion(q);` |
| `XMMatrixTranslation(OffsetX, OffsetY, OffsetZ)` | Builds a translation matrix from scalar offsets. | `XMMATRIX t = XMMatrixTranslation(0.0f, 1.0f, 5.0f);` |
| `XMMatrixTranslationFromVector(Offset)` | Builds a translation matrix from `(tx, ty, tz)` in an `XMVECTOR`. | `XMMATRIX t = XMMatrixTranslationFromVector(offsetVec);` |

```cpp
XMMATRIX world = XMMatrixScaling(2.0f, 2.0f, 2.0f)
               * XMMatrixRotationY(XMConvertToRadians(45.0f))
               * XMMatrixTranslation(0.0f, 1.0f, 5.0f);
```

<br><br>

#### Transforming Points vs. Vectors

<br>

When multiplying a 3D vector by a 4×4 matrix `M`, use these two functions so you never have to worry about setting `w` yourself:

```cpp
// Transforms a 3D POINT (always assumes w = 1 -> translation IS applied)
XMVECTOR XM_CALLCONV XMVector3TransformCoord(
    FXMVECTOR V, // Input point v
    CXMMATRIX M  // Input matrix M
);

// Transforms a 3D VECTOR / DIRECTION (always assumes w = 0 -> translation is IGNORED)
XMVECTOR XM_CALLCONV XMVector3TransformNormal(
    FXMVECTOR V, // Input vector v
    CXMMATRIX M  // Input matrix M
);
```

Real usage example:

```cpp
XMMATRIX S = XMMatrixScaling(1.0f, 2.0f, 1.0f);
XMMATRIX R = XMMatrixRotationY(XMConvertToRadians(30.0f));
XMMATRIX T = XMMatrixTranslation(10.0f, 0.0f, -5.0f);

XMMATRIX world = S * R * T;

XMVECTOR localPoint = XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f); // w is ignored by TransformCoord
XMVECTOR localDir   = XMVectorSet(0.0f, 0.0f, 1.0f, 1.0f); // w is ignored by TransformNormal

XMVECTOR worldPoint = XMVector3TransformCoord(localPoint, world);   // uses w = 1
XMVECTOR worldDir   = XMVector3TransformNormal(localDir, world);    // uses w = 0
```

<br><br>

#### View & Projection

<br>

Functions that depend on coordinate-system handedness come in `*LH` (left-handed) and `*RH` (right-handed) variants:

| Function | Explanation | Example |
| --- | --- | --- |
| `XMMatrixLookAtLH/RH(EyePos, FocusPos, UpDir)` | Builds a view matrix from camera position, target point, and up vector. | `XMMATRIX v = XMMatrixLookAtLH(eye, target, up);` |
| `XMMatrixLookToLH/RH(EyePos, EyeDir, UpDir)` | Builds a view matrix from camera position and a forward direction vector. | `XMMATRIX v = XMMatrixLookToLH(eye, dir, up);` |
| `XMMatrixPerspectiveFovLH/RH(FovY, Aspect, NearZ, FarZ)` | Builds a perspective projection matrix from vertical FOV and aspect ratio. | `XMMATRIX p = XMMatrixPerspectiveFovLH(fov, aspect, 0.1f, 100.0f);` |
| `XMMatrixOrthographicLH/RH(Width, Height, NearZ, FarZ)` | Builds an orthographic projection matrix. | `XMMATRIX o = XMMatrixOrthographicLH(w, h, 0.1f, 100.0f);` |

<br><br>

#### Core & Algebra

| Function | Explanation | Example |
| --- | --- | --- |
| `XMMatrixIdentity()` | Returns the 4x4 identity matrix. | `XMMATRIX I = XMMatrixIdentity();` |
| `XMMatrixMultiply(M1, M2)` | Computes the matrix product `M1 * M2`. | `XMMATRIX m = XMMatrixMultiply(a, b);` |
| `XMMatrixTranspose(M)` | Swaps rows and columns of `M`. | `XMMATRIX t = XMMatrixTranspose(m);` |
| `XMMatrixInverse(&pDeterminant, M)` | Computes the inverse of `M` (and optionally outputs its determinant). | `XMMATRIX inv = XMMatrixInverse(nullptr, m);` |
| `XMMatrixDeterminant(M)` | Computes the determinant as an `XMVECTOR` with all lanes replicated. | `XMVECTOR det = XMMatrixDeterminant(m);` |
| `XMMatrixDecompose(&outScale, &outRotQuat, &outTrans, M)` | Extracts scaling, rotation quaternion, and translation from an affine matrix. | `XMMatrixDecompose(&s, &q, &t, m);` |

<br><br>

---
### SimpleMath (DirectXTK12 Wrapper)

Using raw DirectXMath can feel verbose because of the constant **Load → Calculate → Store** pattern between `XMFLOAT*` and `XMVECTOR` / `XMMATRIX`.

`SimpleMath` (from `DirectXTK12/Inc/SimpleMath.h`, namespace `DirectX::SimpleMath`) wraps DirectXMath to hide those SIMD register transfers.

<br><br>

#### DirectXMath vs. SimpleMath Side-by-Side

<br>

Rotating three light direction vectors with raw DirectXMath:

```cpp
// With DirectX Math...
// XMFLOAT3 mBaseLightDirections[3]
// XMFLOAT3 mRotatedLightDirections[3]
XMMATRIX R = XMMatrixRotationY(mLightRotationAngle);

for (int i = 0; i < 3; ++i)
{
    XMVECTOR lightDir = XMLoadFloat3(&mBaseLightDirections[i]);
    lightDir = XMVector3TransformNormal(lightDir, R);
    XMStoreFloat3(&mRotatedLightDirections[i], lightDir);
}
```

The exact same logic with `SimpleMath`:

```cpp
// With SimpleMath...
// SimpleMath::Vector3 mBaseLightDirections[3]
// SimpleMath::Vector3 mRotatedLightDirections[3]
SimpleMath::Matrix R = SimpleMath::Matrix::CreateRotationY(mLightRotationAngle);

for (int i = 0; i < 3; ++i)
{
    mRotatedLightDirections[i] = SimpleMath::Vector3::TransformNormal(
        mBaseLightDirections[i], R
    );
}
```

<br><br>

#### Interoperability & When to Use Which

<br>

`SimpleMath` defines `Vector2`, `Vector3`, `Vector4`, and `Matrix`, which **inherit directly** from `XMFLOAT2`, `XMFLOAT3`, `XMFLOAT4`, and `XMFLOAT4X4` and provide converting constructors for `XMVECTOR` / `XMMATRIX`. That means you can freely mix both libraries in the same codebase:

- **Use `SimpleMath`** for gameplay logic, camera setup, or small calculations where clean, readable code matters most.
- **Use raw DirectXMath** inside tight, performance-critical loops (e.g., transforming thousands of vertices/particles per frame) to avoid unnecessary repeated load/store overhead.