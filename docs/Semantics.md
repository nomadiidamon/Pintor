@page Semantics Pintor Semantics

# Pintor Semantics

This page defines observable behavior for the implemented C++ core and records
the intended semantics of APIs that are not implemented yet.

## Implemented behavior

### Backend factory and backend stubs

`GetAvailableBackends()` returns only the OpenGL, Vulkan, and NVRHI kinds
enabled by the matching `PINTOR_RENDERER_ENABLE_*` build definitions.
`CreateRenderDevice()` dispatches to an enabled backend and returns
`ErrorCode::UnsupportedBackend` for disabled, unknown, or unimplemented
backends.

When enabled, OpenGL, Vulkan, and NVRHI construct owning stub device objects:

- creation and buffer-write operations return `ErrorCode::UnsupportedFeature`;
- resource destruction is currently empty;
- frame lifecycle and submission methods are no-ops;
- command recorder methods are no-ops;
- mapping and native handles return null;
- direct and RHI current-backbuffer queries return empty texture handles.

Successful stub construction only proves that the factory selected and
created the requested type. It does not initialize a graphics API or perform
GPU work.

### Public interfaces and value descriptors

The public headers declare C++ interfaces and descriptors for renderer
devices, resource creation, command recording, window providers, and render
surface providers. These declarations are available to C++ callers, but they
do not yet have a device implementation or execute graphics operations.

The descriptor types and interface methods do not perform validation or backend
allocation by themselves. A concrete `IRenderDevice` implementation must
provide the observable creation, destruction, mapping, frame, and submission
behavior.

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

### Spans

`Span<T>` is a non-owning, length-aware view over contiguous storage. It
does not copy or retain its elements. The referenced container or array must
remain alive and unmoved for the span's lifetime.

### GUI backend and binding stubs

`CreateGuiBackend(GuiBackendKind::ImGui)` constructs `ImGuiBackend`.
The stub currently:

- accepts `GuiFrameInput` without forwarding it to a native GUI context;
- produces an empty `GuiDrawData` from `Render()`;
- ignores texture registration and unregistration calls; and
- returns `nullptr` from `GetNativeContext()`.

`CreateGuiRendererBinding()` constructs a binding object, but
`UploadFontAtlas()`, `RecordDrawData()`, and `RegisterRendererTexture()` return
`ErrorCode::UnsupportedFeature`. `UnregisterRendererTexture()` is currently
empty. These are architectural smoke-test implementations, not usable GUI
rendering.

### Resource descriptors

The `ResourceDesc.hpp` umbrella and individual headers under `descriptions/`
provide backend-neutral creation data. They include:

- buffers and initial upload data;
- textures and samplers;
- shader modules;
- vertex layouts;
- graphics and compute pipeline state;
- binding layouts;
- render-pass attachments and framebuffers.

Building these structures does not allocate resources. Allocation is exposed
through `IRenderDevice` and remains implementation-defined until a backend is
provided.

## Planned resource semantics

The following behaviors are goals, not currently implemented:

1. Concrete resource creation validates descriptors and returns a typed handle
   plus a recoverable error on failure.
2. Destroying a resource invalidates existing handles or generation at the
   device boundary.
3. Command recorders accept a portable call sequence and may translate it to
   direct or RHI backend operations.
4. Synchronization and barriers are explicit for direct backends and may be
   tracked or inserted by RHI implementations.
5. Resource bindings use set, binding, and resource-kind coordinates rather than
   backend-specific texture-unit slots.
6. Swapchain loss is recoverable and follows the `SwapchainLost` error category.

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