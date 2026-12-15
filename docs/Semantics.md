@page Semantics Pintor Semantics

# Pintor Semantics

This page defines observable behavior for the implemented C++ core and records
the intended semantics of APIs that are not implemented yet.

## Implemented behavior

### Result and error handling

`pintor::renderer::Error` contains an `ErrorCode` and a descriptive message.
`Result<T>` stores exactly one of a successful `T` or an `Error`.

- `IsOk()` is true for a successful result.
- `IsError()` is true for a failed result.
- `operator bool()` is true only for success.
- `Value()` returns or moves the successful value and is valid only after an
  success check.
- `Err()` returns the stored error and is valid only after an error check.
- `ValueOr(fallback)` returns the successful value or the supplied fallback.

`VoidResult` provides the same success/error distinction for operations with no
successful payload.

Recoverable failures use these types. There is no exception-based return path
in the current core result API.

### Resource handles

Every handle specialization is a distinct C++ type:

```cpp
BufferHandle
TextureHandle
SamplerHandle
ShaderModuleHandle
PipelineHandle
RenderPassHandle
FramebufferHandle
DescriptorSetHandle
```

Each handle has an index and a generation. `IsValid()` is true when generation
is nonzero. Equality and inequality compare both fields. A handle's tag type
prevents one resource category from being passed to another accidentally.

The generation rule is a validity convention: it does not currently allocate,
create, invalidate, or track resources.

### Format helpers

`BytesPerTexel()` reports bytes per texel for known uncompressed formats.
Compressed formats and `Unknown` return zero. It does not report block
dimensions or row-padding for compressed formats.

`IsDepthFormat()` identifies D24/S8, D32, and D32/S8 depth formats.
`IsStencilFormat()` identifies formats containing stencil.
`IsCompressedFormat()` identifies BC1, BC3, and BC7 formats.

### Backend identity

`BackendKind` names the graphics API or abstraction. `BackendTier` distinguishes
direct state management from RHI state tracking.

`ToString()` returns a stable, readable enum name. Unknown backend kinds and
tiers have named fallback behavior:

- Unknown `BackendKind` returns `"Unknown"`.
- `BackendTier::Direct` returns `"Direct"`; `BackendTier::RHI` returns `"RHI"`.

Enums describe the supported vocabulary; they do not imply that all named
implementations exist or are usable.

### Usage and pipeline values

Buffer and texture usage values are flags and may be combined with `operator|`.
`HasFlag()` tests whether a specific flag is present.

Shader stages are also flags. Geometry, tessellation, vertex, fragment, and
compute stages are represented independently and may be combined.

Geometry and pipeline structures provide only value storage and default values.
They do not perform validation or backend conversion in the current
implementation.

## Planned resource semantics

The following behaviors are goals, not currently implemented:

1. Resource descriptors describe creation intent and backend-neutral constraints.
2. A resource creation method validates the descriptor and returns a typed
   handle plus a recoverable error on failure.
3. Destroying a resource invalidates existing handles or generation at the
   device boundary.
4. Command recorders accept a portable call sequence and may translate it to
   direct or RHI backend operations.
5. Synchronization and barriers are explicit for direct backends and may be
   tracked or inserted by RHI implementations.
6. Resource bindings use set, binding, and resource-kind coordinates rather than
   backend-specific texture-unit slots.
7. Swapchain loss is recoverable and follows the `SwapchainLost` error category.

Planned APIs must not change the implemented core types unless the behavior is
documented first in this page and in API documentation.

## Handle lifetime contract

Once an app-owned resource implementation is added, the intended contract is:

- A handle issued by a device is valid for the same resource generation.
- Reusing an index for a replacement resource requires a different generation.
- Passing a stale, invalid, or foreign-device handle is an error.
- Handles must not be reinterpreted across resource types.
- Destruction and handle invalidation must be deterministic at a well-defined
  point in the frame or device lifecycle.

These lifetime guarantees apply to future APIs; the current header-only handle
type cannot enforce device ownership or resource reuse by itself.

## C++ naming and compatibility

Public types live in namespace `pintor::renderer`.
Public functions use PascalCase, while private and local names may follow local
C++ conventions.

The compatibility header `Types.hpp` includes the individual core type headers.
New code should include the specific header it needs.