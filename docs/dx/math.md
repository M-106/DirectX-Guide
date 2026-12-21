[back](../README.md)

# DirectX 12

<br>

Contents:
- [Datatypes](#datatypes)
    - [How `XMVECTOR` and `XMFLOAT` are different](#how-xmvector-and-xmfloat-are-different)
    - [Switching between them (Load → Calculate → Store)](#switching-between-them-load--calculate--store)
    - [Getting and setting a single component](#getting-and-setting-a-single-component)
    - [Passing `XMVECTOR` to functions (SIMD registers vs. stack)](#passing-xmvector-to-functions-simd-registers-vs-stack)
    - [Constant Vector Values](#constant-vector-values)
    - [Overloaded Operators](#overloaded-operators)
    - [Miscellaneous](#miscellaneous)
    - [Setter Functions](#setter-functions)
    - [Vector Functions](#vector-functions)
    - [`XMMATRIX` vs. `XMFLOAT4X4`](#xmmatrix-vs-xmfloat4x4)
        - [Switching between them (Load → Calculate → Store)](#switching-between-them-load--calculate--store)
    - [Passing `XMMATRIX` to Functions (`FXMMATRIX` vs. `CXMMATRIX`)](#passing-xmmatrix-to-functions-fxmmatrix-vs-cxmmatrix)
    - [Matrix Functions](#matrix-functions)
        - [Core & Algebra](#core--algebra)
        - [Transformations](#transformations)
        - [View & Projection](#view--projection)





> Notice that the `XM` (for example in `XMVECTOR`) stands for **DirectX Math**.
> Also notice that most of the declarations here use the `inline` keyword, because DirectXMath is completely written in header files — meaning the headers contain not only the declarations, but also the definitions. Normally, this would cause a linker error if multiple `.cpp` files include the same header, because C++ allows multiple declarations of the same function, but only **one** definition (the One Definition Rule). The `inline` keyword tells the linker: *"Hey, ignore it if this gets defined multiple times across files, it's the exact same definition."*
> This touches on the core reason why we even use `.cpp` and `.h`/`.hpp` files in the first place: to separate declaration from definition so we can share declarations across many files without duplicating definitions.



<br><br>

---
### Datatypes


The most important datatypes in DirectXMath are `XMVECTOR` for fast float operations and `XMFLOAT` for storing data. `XMFLOAT` exists as `XMFLOAT2`, `XMFLOAT3`, and `XMFLOAT4`.

<br><br>

#### How `XMVECTOR` and `XMFLOAT` are different

<br>

Even though both store 32-bit `float` values, they are built for completely different jobs:

- **`XMVECTOR` (for calculations):** Always **128 bits (16 bytes)** in size — four 32-bit floats packed together into a single hardware SIMD register (like `__m128` on x86/x64). Because it lives in a SIMD register, the CPU can do math on all 4 floats at the same time in a single instruction. It **must be 16-byte aligned** in memory, which makes it great for local variables and function parameters, but annoying to store in classes or arrays. Also, you cannot access `.x`, `.y`, `.z`, `.w` directly.
- **`XMFLOAT2` / `3` / `4` (for storage):** Regular C++ structs containing 2, 3, or 4 standard 32-bit floats (**64 bits / 8 bytes**, **96 bits / 12 bytes**, or **128 bits / 16 bytes**). They have no alignment requirements, take up only the exact memory you need, and let you access `.x`, `.y`, `.z`, `.w` directly. Use these for class members, vertex buffers, and arrays.

<br><br>

#### Switching between them (Load → Calculate → Store)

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

<br>

> Notice following for initializing!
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

#### Getting and setting a single component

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

#### Passing `XMVECTOR` to functions (SIMD registers vs. stack)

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

<br><br>

#### Constant Vector Values

<br>

For fixed constant vectors with distinct float values, DirectXMath recommends `XMVECTORF32` (alongside `XMVECTORU32`, `XMVECTORI32`, or `XMVECTORU8` for integer/byte constants). You can see it like DirectXMath provides specialized union/struct wrappers that convert implicitly to `XMVECTOR`:
- **`XMVECTORF32`**: Four constant `float` values (`float f[4]`).
- **`XMVECTORI32`**: Four constant signed 32-bit integers (`int32_t i[4]`).
- **`XMVECTORU32`**: Four constant unsigned 32-bit integers (`uint32_t u[4]`).
- **`XMVECTORU8`**: Sixteen constant unsigned bytes (`uint8_t u[16]`), often used for masks or permutation indices.

> Because `XMVECTOR` is designed for SIMD operations rather than direct C++ brace initialization (`{ ... }`), initializing an `XMVECTOR` directly with `{ ... }` is not portable across all platforms and can be inefficient. 

You want constant vectors whenever a calculation repeatedly needs fixed four-float values—such as math weights, offsets, cascade thresholds, or fixed directions—so you don't rebuild them on the fly every frame. If all four components share the same scalar value, `XMVectorReplicate` is often cleaner, and DirectXMath also provides built-in global constants (like `g_XMZero` and `g_XMOne`).

```cpp
static const XMVECTORF32 g_CascadeOffsets = { 0.0f, 0.25f, 0.5f, 1.0f };
static const XMVECTORF32 g_LightDir = { -0.57735f, -0.57735f, -0.57735f, 0.0f };

XMVECTOR scaled = XMVectorMultiply(someVector, g_CascadeOffsets);
```

> Why not use XMVector as constant variable? Because defining a constant requires initializing its fixed values, and `XMVECTOR` is a SIMD register type that does not directly support portable `{ ... }` initialization. Types like `XMVECTORF32` store the constant data cleanly and convert to `XMVECTOR` when passed into math operations.
>   * **No direct `{ ... }` literal initialization:** You cannot cleanly initialize literal constant elements directly into an `XMVECTOR` using `{ ... }` across all platforms/compilers.
>   * **SIMD register vs. stored constant data:** `XMVECTOR` is tailored for active SIMD register/math operations and strict alignment/ABI rules. `XMVECTORF32` (and `XMVECTORI32`, `XMVECTORU32`, `XMVECTORU8`) acts as a portable constant-data container that holds your literal values and converts implicitly to `XMVECTOR` when used in math.
> <br>
> To summarize, we use XMVECTORF32 and it's variants because it allows implicit conversions to XMVECTOR and so we can save fixed (constant) values as such and at the same time do not have to convert always between XMFLOAT and XMVECTOR. **If you want to store your const data then use XMFLOAT4, if you want to compute with it use the XMVECTORF32**.


<br><br>

#### Overloaded Operators

<br>

In C++, DirectXMath provides overloaded operators on `XMVECTOR` for common component-wise arithmetic and scalar scaling. They make expressions much easier to read than chaining function calls like `XMVectorAdd` and `XMVectorScale`, while still using the calling-convention aliases (`FXMVECTOR`) under the hood:

```cpp
XMVECTOR XM_CALLCONV operator+ (FXMVECTOR V); //
XMVECTOR XM_CALLCONV operator- (FXMVECTOR V);
XMVECTOR& XM_CALLCONV operator+= (XMVECTOR& V1, FXMVECTOR V2);
XMVECTOR& XM_CALLCONV operator-= (XMVECTOR& V1, FXMVECTOR V2);
XMVECTOR& XM_CALLCONV operator*= (XMVECTOR& V1, FXMVECTOR V2);
XMVECTOR& XM_CALLCONV operator/= (XMVECTOR& V1, FXMVECTOR V2);
XMVECTOR& operator*= (XMVECTOR& V, float S);
XMVECTOR& operator/= (XMVECTOR& V, float S);
XMVECTOR XM_CALLCONV operator+ (FXMVECTOR V1, FXMVECTOR V2); //
XMVECTOR XM_CALLCONV operator- (FXMVECTOR V1, FXMVECTOR V2); //
XMVECTOR XM_CALLCONV operator* (FXMVECTOR V1, FXMVECTOR V2);
XMVECTOR XM_CALLCONV operator/ (FXMVECTOR V1, FXMVECTOR V2);
XMVECTOR XM_CALLCONV operator* (FXMVECTOR V, float S);
XMVECTOR XM_CALLCONV operator* (float S, FXMVECTOR V);
XMVECTOR XM_CALLCONV operator/ (FXMVECTOR V, float S);

```

Keep two practical details in mind when using them:

* **`*` and `/` between two `XMVECTOR`s are component-wise** (Hadamard product/quotient: `x * x`, `y * y`, `z * z`, `w * w`), **not** dot products or cross products; use `XMVector3Dot` or `XMVector3Cross` for those.
* For more specialized SIMD operations (such as dot products, clamping, swizzling/permuting, or explicit lane control), you still call the dedicated `XMVector*` functions.

```cpp
XMVECTOR position = XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);
XMVECTOR velocity = XMVectorSet(4.0f, 0.0f, -2.0f, 0.0f);
float deltaTime = 0.016f;

position += (velocity * deltaTime); // Scalar multiplication + vector compound addition
XMVECTOR negated = -position;       // Unary negation

```


<br><br>

#### Miscellaneous

<br>

> *"Miscellaneous"* simply means a collection of small, assorted constants and helper functions that do not belong to a larger category like vectors, matrices, or quaternions.

The DirectXMath library defines the following constants useful for approximating different expressions involving $\pi$:

```cpp
const float XM_PI      = 3.141592654f; // pi
const float XM_2PI     = 6.283185307f; // 2 * pi
const float XM_1DIVPI  = 0.318309886f; // 1 / pi
const float XM_1DIV2PI = 0.159154943f; // 1 / (2 * pi)
const float XM_PIDIV2  = 1.570796327f; // pi / 2
const float XM_PIDIV4  = 0.785398163f; // pi / 4
```

In addition, it defines inline functions for converting between radians and degrees:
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

It also defines scalar min/max helpers (`XMMin` and `XMMax`) for single values; use `XMVectorMin` / `XMVectorMax` when operating on `XMVECTOR`s instead:
```cpp
template<class T> inline T XMMin(T a, T b) { return (a < b) ? a : b; }
template<class T> inline T XMMax(T a, T b) { return (a > b) ? a : b; }
```

<br>

**Extra Scalar Helpers & Angle Utilities**

Beyond basic angle conversion and XMMin/XMMax, DirectXMath includes handy scalar functions for common graphics and game-math edge cases:
- `XMScalarNearEqual(float S1, float S2, float Epsilon)`: Checks whether two floating-point values are within `Epsilon` of each other—much safer than `==` after floating-point math.
- `XMScalarModAngle(float Value)`: Wraps an angle in radians into the `[-XM_PI, XM_PI)` range.
- `XMScalarSin` / `XMScalarCos` / `XMScalarSinCos`: Scalar trigonometric helpers (plus *Est variants when trading a bit of precision for speed).


```cpp
float fovRadians = XMConvertToRadians(60.0f);
float clampedAngle = XMMin(fovRadians, XM_PIDIV2);

if (XMScalarNearEqual(XMConvertToDegrees(XM_PIDIV2), 90.0f, 0.0001f))
{
    // Nearly equal within tolerance
}
```


<br><br>

#### Setter Functions

<br>


Use `XMVectorZero`, `XMVectorSplatOne`, `XMVectorSet`, `XMVectorReplicate`, and `XMVectorSplatX/Y/Z` (plus `XMVectorSplatW` or `XMVectorSetInt` when needed) to build or broadcast values into all four SIMD lanes. Splatting a value across all lanes keeps arithmetic inside SIMD registers instead of mixing scalar and vector paths mid-expression.

```cpp
XMVECTOR v = XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);
XMVECTOR splatY = XMVectorSplatY(v);          // (2, 2, 2, 2)
XMVECTOR uniform = XMVectorReplicate(0.5f);   // (0.5, 0.5, 0.5, 0.5)

```


| Function | Explanation | Example |
| --- | --- | --- |
| `XMVectorZero()` | Returns an `XMVECTOR` with all four components set to `0.0f`. | `XMVECTOR z = XMVectorZero();` |
| `XMVectorSplatOne()` | Returns an `XMVECTOR` with all four components set to `1.0f`. | `XMVECTOR ones = XMVectorSplatOne();` |
| `XMVectorSet(x, y, z, w)` | Builds an `XMVECTOR` from four individual `float` values. | `XMVECTOR v = XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);` |
| `XMVectorSetInt(x, y, z, w)` | Builds an `XMVECTOR` from four `uint32_t` values (bit patterns / masks). | `XMVECTOR mask = XMVectorSetInt(0xFFFFFFFFu, 0u, 0xFFFFFFFFu, 0u);` |
| `XMVectorReplicate(Value)` | Copies a single `float` value into all four lanes `(Value, Value, Value, Value)`. | `XMVECTOR s = XMVectorReplicate(0.5f);` |
| `XMVectorReplicateInt(Value)` | Copies a single `uint32_t` value into all four lanes. | `XMVECTOR m = XMVectorReplicateInt(0xFFFFFFFFu);` |
| `XMVectorSplatX(V)` | Copies the `x` component of `V` into all four lanes. | `XMVECTOR sx = XMVectorSplatX(v);` |
| `XMVectorSplatY(V)` | Copies the `y` component of `V` into all four lanes. | `XMVECTOR sy = XMVectorSplatY(v);` |
| `XMVectorSplatZ(V)` | Copies the `z` component of `V` into all four lanes. | `XMVECTOR sz = XMVectorSplatZ(v);` |
| `XMVectorSplatW(V)` | Copies the `w` component of `V` into all four lanes. | `XMVECTOR sw = XMVectorSplatW(v);` |
| `XMVectorSetBinaryConstant(C0, C1, C2, C3)` | Sets each component to `0.0f` or `1.0f` using compile-time literal constants (`0` or `1`). | `XMVECTOR b = XMVectorSetBinaryConstant(1, 0, 1, 0);` |

> Also see the real code for this at [../../src/DirectX_Learning/00_Math/src/MathFunctionDemo.cpp](../../src/DirectX_Learning/00_Math/src/MathFunctionDemo.cpp).

<br><br>

#### Vector Functions

<br>

`XMVector3*` functions operate on 3D vectors (with `XMVector2*` and `XMVector4*` equivalents). Operations that mathematically return a scalar (`XMVector3Length`, `XMVector3LengthSq`, `XMVector3Dot`, `XMVector3AngleBetweenVectors`) return `(s, s, s, s)` inside an `XMVECTOR` so you can keep chaining SIMD operations before extracting a `float` (e.g., `XMVectorGetX`).

Helpful additions alongside the core set include `XMVector3ClampLength`, `XMVector3Reflect`, `XMVector3Refract`, and `*Est` approximations (like `XMVector3NormalizeEst`) when speed matters more than full precision—and `XMVector3LengthSq` whenever you can skip a square root.

```cpp
XMVECTOR v1 = XMVectorSet(3.0f, 0.0f, 0.0f, 0.0f);
XMVECTOR v2 = XMVectorSet(0.0f, 4.0f, 0.0f, 0.0f);

XMVECTOR cross = XMVector3Cross(v1, v2);       // (0, 0, 12, 0)
XMVECTOR reflected = XMVector3Reflect(XMVector3Normalize(v1), XMVector3Normalize(v2));
float lenSq = XMVectorGetX(XMVector3LengthSq(v1)); // 9.0f (avoids sqrt)

```


| Function | Explanation | Example |
| --- | --- | --- |
| `XMVector3Length(V)` | Computes the 3D length (magnitude) of `V` and replicates it across all four lanes. | `XMVECTOR len = XMVector3Length(v);` |
| `XMVector3LengthSq(V)` | Computes the squared 3D length of `V` in all four lanes; avoids `sqrt` for comparisons. | `XMVECTOR lenSq = XMVector3LengthSq(v);` |
| `XMVector3Dot(V1, V2)` | Computes the 3D dot product of `V1` and `V2` and replicates the scalar result to all four lanes. | `XMVECTOR dp = XMVector3Dot(v1, v2);` |
| `XMVector3Cross(V1, V2)` | Computes the 3D cross product `V1 x V2` (perpendicular to both inputs). | `XMVECTOR cross = XMVector3Cross(v1, v2);` |
| `XMVector3Normalize(V)` | Returns a unit-length 3D vector pointing in the same direction as `V`. | `XMVECTOR norm = XMVector3Normalize(v);` |
| `XMVector3Orthogonal(V)` | Returns a 3D vector perpendicular to `V`. | `XMVECTOR ortho = XMVector3Orthogonal(v);` |
| `XMVector3AngleBetweenVectors(V1, V2)` | Computes the angle in radians between `V1` and `V2`, replicated across all four lanes. | `XMVECTOR angle = XMVector3AngleBetweenVectors(v1, v2);` |
| `XMVector3ComponentsFromNormal(&pParallel, &pPerpendicular, V, Normal)` | Splits `V` into components parallel and perpendicular to `Normal`. | `XMVector3ComponentsFromNormal(&par, &perp, v, n);` |
| `XMVector3Equal(V1, V2)` | Returns `true` if the `x`, `y`, and `z` components of `V1` and `V2` are equal. | `bool eq = XMVector3Equal(v1, v2);` |
| `XMVector3NotEqual(V1, V2)` | Returns `true` if any of `x`, `y`, or `z` differs between `V1` and `V2`. | `bool neq = XMVector3NotEqual(v1, v2);` |
| `XMVector3NearEqual(V1, V2)` | Returns `true` if any of `x`, `y`, or `z` differs between `V1` and `V2` in a given range which is important due to float pointing inprecisions. | `bool neq = XMVector3NearEqual(v1, v2, 0.001f);` |


> Also see the real code for this at [../../src/DirectX_Learning/00_Math/src/MathVectorDemo.cpp](../../src/DirectX_Learning/00_Math/src/MathVectorDemo.cpp).


<br><br>

#### `XMMATRIX` vs. `XMFLOAT4X4`

<br>

Just like `XMVECTOR` and `XMFLOAT*`, DirectXMath splits matrices into a SIMD calculation type and a storage type:

- **`XMMATRIX` (for calculations):** A 4x4 matrix made of four 128-bit `XMVECTOR` rows (**512 bits / 64 bytes** total). It is 16-byte aligned and designed for local variables and intermediate math—not for storing inside structs, constant buffers, or arrays.
- **`XMFLOAT4X4` (for storage):** A plain C++ struct holding 16 `float` values (**64 bytes**, row-major) with no strict alignment requirements. You can read/write individual entries directly via `_11`..`_44` or `m[row][col]`. (Smaller storage variants like `XMFLOAT3X3` and `XMFLOAT4X3` also exist.)

```cpp
XMFLOAT4X4 matStorage{};
matStorage._11 = 1.0f; matStorage._22 = 1.0f; matStorage._33 = 1.0f; matStorage._44 = 1.0f;
// Equivalent indexed access: matStorage.m[0][0] = 1.0f;

```


<br><br>

#### Switching between them (Load → Calculate → Store)

<br>

Use `XMLoadFloat4x4` and `XMStoreFloat4x4` to move matrices across the SIMD boundary:

```cpp
XMMATRIX XM_CALLCONV XMLoadFloat4x4(const XMFLOAT4X4 *pSource); //
void XM_CALLCONV XMStoreFloat4x4(XMFLOAT4X4 *pDestination, FXMMATRIX M); //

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
XMStoreFloat4x4(&wvpForShader, XMMatrixTranspose(wvp)); //

```



<br><br>

#### Passing `XMMATRIX` to Functions (`FXMMATRIX` vs. `CXMMATRIX`)

<br>

A single `XMMATRIX` counts as **four** `XMVECTOR` parameter slots toward the calling-convention register budget:

* **`FXMMATRIX`:** First matrix parameter (or `const XMMATRIX&` / register-bound alias depending on platform/ABI).
* **`CXMMATRIX`:** Second and any subsequent matrix parameters (`const XMMATRIX&`).

```cpp
inline XMMATRIX XM_CALLCONV XMMatrixMultiply(
    FXMMATRIX M1,
    CXMMATRIX M2
);

```



<br><br>

#### Matrix Functions

<br>

DirectXMath matrices are **row-major** by default, and functions that depend on coordinate-system handedness come in `*LH` (left-handed) and `*RH` (right-handed) variants.

```cpp
XMMATRIX world = XMMatrixScaling(2.0f, 2.0f, 2.0f)
               * XMMatrixRotationY(XMConvertToRadians(45.0f))
               * XMMatrixTranslation(0.0f, 1.0f, 5.0f);

XMMATRIX view = XMMatrixLookAtLH(
    XMVectorSet(0.0f, 2.0f, -5.0f, 1.0f),
    XMVectorSet(0.0f, 1.0f,  0.0f, 1.0f),
    XMVectorSet(0.0f, 1.0f,  0.0f, 0.0f)
);

XMMATRIX proj = XMMatrixPerspectiveFovLH(
    XMConvertToRadians(60.0f),
    16.0f / 9.0f,
    0.1f,
    100.0f
);

```

<br><br>

##### Core & Algebra

| Function | Explanation | Example |
| --- | --- | --- |
| `XMMatrixIdentity()` | Returns the 4x4 identity matrix. | `XMMATRIX I = XMMatrixIdentity();` |
| `XMMatrixMultiply(M1, M2)` | Computes the matrix product `M1 * M2`. | `XMMATRIX m = XMMatrixMultiply(a, b);` |
| `XMMatrixTranspose(M)` | Swaps rows and columns of `M`. | `XMMATRIX t = XMMatrixTranspose(m);` |
| `XMMatrixInverse(&pDeterminant, M)` | Computes the inverse of `M` (and optionally outputs its determinant). | `XMMATRIX inv = XMMatrixInverse(nullptr, m);` |
| `XMMatrixDeterminant(M)` | Computes the determinant as an `XMVECTOR` with all lanes replicated. | `XMVECTOR det = XMMatrixDeterminant(m);` |
| `XMMatrixDecompose(&outScale, &outRotQuat, &outTrans, M)` | Extracts scaling, rotation quaternion, and translation from an affine matrix. | `XMMatrixDecompose(&s, &q, &t, m);` |

<br><br>

##### Transformations

| Function | Explanation | Example |
| --- | --- | --- |
| `XMMatrixScaling(ScaleX, ScaleY, ScaleZ)` | Builds a non-uniform scaling matrix. | `XMMATRIX s = XMMatrixScaling(1.0f, 2.0f, 1.0f);` |
| `XMMatrixRotationX/Y/Z(Angle)` | Builds a rotation matrix around the X, Y, or Z axis (radians). | `XMMATRIX ry = XMMatrixRotationY(angle);` |
| `XMMatrixRotationAxis(Axis, Angle)` | Builds a rotation matrix around an arbitrary axis vector. | `XMMATRIX r = XMMatrixRotationAxis(axis, angle);` |
| `XMMatrixRotationQuaternion(Quaternion)` | Builds a rotation matrix from a unit quaternion. | `XMMATRIX r = XMMatrixRotationQuaternion(q);` |
| `XMMatrixTranslation(OffsetX, OffsetY, OffsetZ)` | Builds a translation matrix from scalar offsets. | `XMMATRIX t = XMMatrixTranslation(x, y, z);` |

<br><br>

##### View & Projection

| Function | Explanation | Example |
| --- | --- | --- |
| `XMMatrixLookAtLH/RH(EyePos, FocusPos, UpDir)` | Builds a view matrix from camera position, target point, and up vector. | `XMMATRIX v = XMMatrixLookAtLH(eye, target, up);` |
| `XMMatrixLookToLH/RH(EyePos, EyeDir, UpDir)` | Builds a view matrix from camera position and a forward direction vector. | `XMMATRIX v = XMMatrixLookToLH(eye, dir, up);` |
| `XMMatrixPerspectiveFovLH/RH(FovY, Aspect, NearZ, FarZ)` | Builds a perspective projection matrix from vertical FOV and aspect ratio. | `XMMATRIX p = XMMatrixPerspectiveFovLH(fov, aspect, 0.1f, 100.0f);` |
| `XMMatrixOrthographicLH/RH(Width, Height, NearZ, FarZ)` | Builds an orthographic projection matrix. | `XMMATRIX o = XMMatrixOrthographicLH(w, h, 0.1f, 100.0f);` |

> Note: To transform points or normals with a matrix, use the vector transform helpers (`XMVector3Transform`, `XMVector3TransformCoord`, `XMVector3TransformNormal`) rather than multiplying a vector directly by an `XMMATRIX`.














