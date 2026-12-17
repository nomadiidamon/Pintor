# Pintor Implementation Plan

## 1. Purpose

Pintor is a standalone, windowing-system-agnostic C++ rendering foundation.
It is intended to be reusable by applications and engines without owning an
application lifecycle, scene graph, entity system, camera controller, or global
renderer singleton.

This plan describes the work needed to turn the current architecture-first
interface layer into a usable, tested renderer.

## 2. Current State

Pintor currently has:

- C++17 public renderer types and resource descriptors.
- `IRenderDevice`, `ICommandRecorder`, `IWindowProvider`, and
  `IRenderSurfaceProvider` contracts.
- Typed, generation-checked resource handles.
- `Result<T>`, `VoidResult`, and `ErrorCode` error types.
- Backend and pixel-format helper implementations.
- A GUI abstraction with platform-independent frame input and draw data.
- A Dear ImGui-shaped GUI backend stub.
- A stub GUI/renderer binding.
- A Premake5 workspace with backend and GUI build toggles.
- A compile-time `CreateRenderDevice()` / `GetAvailableBackends()` dispatch.
- Direct-tier OpenGL and Vulkan device/recorder declarations and stubs.
- RHI-tier NVRHI device/recorder declarations and stubs.
- GoogleTest coverage for enabled, disabled, unknown, and unimplemented backend
  factory selections.
- GoogleTest integration and `Span<T>` unit tests.
- Shared project metadata in `project.ini`.
- Architecture, concepts, semantics, and repository documentation.

The current implementation is not a graphics runtime:

- OpenGL, Vulkan, and NVRHI are discoverable as stub implementations only.
- No concrete `IRenderDevice` implementation performs GPU resource allocation.
- No concrete `ICommandRecorder` implementation executes GPU commands.
- No swapchain or presentation implementation exists.
- No direct or RHI graphics backend is implemented.
- The Dear ImGui backend does not generate real draw data.
- The GUI/renderer binding does not upload resources or record GUI draws.
- No example application is currently present.

## 3. Architecture Targets

### 3.1 Tier 0: Core values and descriptors

The core tier should contain only portable data and small helper behavior:

- resource handles;
- formats and format queries;
- resource usage flags;
- geometry and pipeline-state values;
- result and error types;
- non-owning spans;
- resource descriptors;
- binding layouts; and
- vertex layout builders.

Core descriptors must remain independent of graphics APIs and window systems.
Core helper types must not allocate resources or require a backend implementation.

### 3.2 Tier 1: Renderer device

`IRenderDevice` is the app-owned root interface for resource lifetime, frame
lifecycle, capability queries, command acquisition, and submission.

Concrete implementations must provide:

- resource creation and destruction;
- initial buffer upload behavior;
- CPU mapping and buffer writes;
- frame begin/end behavior;
- idle synchronization;
- command-recorder acquisition;
- submission;
- native escape-hatch access; and
- accurate device information and capabilities.

Application code should construct a device explicitly through
`CreateRenderDevice()` and retain its lifetime. Pintor must not introduce a
process-wide renderer singleton.

### 3.3 Tier 2: Command recording

`ICommandRecorder` is the shared direct/RHI command vocabulary. It should remain
the only portable application-facing drawing interface.

Command recording must cover:

- recording scope;
- dynamic render passes;
- fixed-function viewport and scissor state;
- pipeline and resource binding;
- vertex and index buffers;
- push constants;
- graphics and compute dispatch;
- buffer, texture, and cross-resource copies;
- resource-state barriers; and
- debug scopes.

Direct backends implement graphics API state explicitly. RHI backends translate
the same portable operations into the abstraction. Neither tier should add a
second application-facing command vocabulary.

### 3.4 Platform boundary

The host application provides native-window and presentation information through
`IWindowProvider` and `IRenderSurfaceProvider`. Pintor must not depend on a
particular windowing SDK in the core.

Platform adapters should remain separate from resource and command semantics.
Presentation details, native contexts, and surface handles should be confined
to backend and platform code.

### 3.5 GUI boundary

The GUI subsystem is a peer abstraction rather than a renderer layer.

`IGuiBackend` owns GUI-library integration and produces:

- platform-independent frame input;
- vertices and indices;
- draw commands;
- clipping rectangles; and
- opaque texture identifiers.

`IGuiRendererBinding` is the only public Pintor component that depends on both
GUI and renderer contracts. It should construct GUI resources and translate
draw data without introducing a dependency from `IRenderDevice` back to a GUI
library.

## 4. Implementation Phases

### Phase 1: Validation and test foundation

1. Add constructor and data-validation tests for descriptors.
2. Test enum conversions and format helpers.
3. Test generation, validity, equality, and conversion behavior for handles.
4. Expand `Result<T>` and `VoidResult` tests.
5. Test span storage lifetime assumptions and boundary behavior.
6. Test GUI draw-data value behavior.
7. Add device-factory test doubles or stubs that exercise dispatch and failure
   paths.
8. Integrate tests into every Premake action and CI build.

Exit criteria:

- The core behavior has deterministic unit coverage.
- Invalid values are observable through `Result` or explicit contract
  validation.
- Tests pass through the C++ build pipeline.

### Phase 2: Device contract implementation

1. Implement internal resource pools and handle allocation.
2. Allocate resource generations independently from index reuse.
3. Add deterministic handle invalidation on destruction.
4. Implement resource-descriptor validation.
5. Implement `CreateBuffer()`, `CreateTexture()`, `CreateSampler()`, and
   shader-module creation contracts.
6. Implement pipeline, render-pass, and framebuffer creation contracts.
7. Define frame-owned and persistent resource lifetimes.
8. Implement validation and mapping behavior without backend-specific leakage.

Exit criteria:

- A concrete test device or reference device can create, destroy, and track
  resources.
- Foreign, invalid, and stale handles are rejected or safely ignored by contract.
- Frame and submission lifetimes are testable.

### Phase 3: Command recorder implementation

1. Implement recorder begin/end state.
2. Implement dynamic rendering scopes.
3. Implement fixed-function state and binding operations.
4. Implement draw, compute, copy, barrier, and debug commands.
5. Define recorder invalidation at `BeginFrame()` and `EndFrame()`.
6. Validate resource kinds and descriptor-set coordinates.
7. Add command-list tests that verify recorded operations and state.

Exit criteria:

- Portable application code can record a complete frame without referring to a
  backend API.
- Invalid recorder use is diagnosed and does not corrupt submission state.
- Direct and RHI implementations consume the same command vocabulary.

### Phase 4: Backend discovery and factory

Status: implemented for compile-time-enabled OpenGL, Vulkan, and NVRHI stubs.
The remaining device metadata and validation work requires functional
implementations.

1. Implement the `CreateRenderDevice()` dispatch. (Complete for registered stub
   backends.)
2. Implement `GetAvailableBackends()` with build-enabled values. (Complete.)
3. Return `UnsupportedBackend` for disabled or unknown backends. (Complete.)
4. Validate `DeviceCreateInfo` and surface requirements.
5. Populate backend names, driver versions, API versions, and capabilities.
   (Stub names and tier/API labels currently exist.)
6. Keep all backend-specific headers behind the existing build macros.
   (Complete.)

Exit criteria:

- Backend discovery reflects the compiled build.
- Unsupported requests fail through `Result<RenderDevicePtr>`.
- Application code does not need to include backend-specific headers.

### Phase 5: OpenGL direct backend

1. Implement the device and command-recorder interfaces.
2. Create and destroy buffers, textures, samplers, shaders, and pipelines.
3. Implement vertex layout and index buffer binding.
4. Implement dynamic rendering behavior or an internal render-pass adapter.
5. Implement copy operations and resource transitions.
6. Implement viewport, scissor, draw, and dispatch calls.
7. Implement a platform-neutral or host-provided context/surface adapter.
8. Implement swapchain acquisition and presentation.
9. Report supported capabilities accurately.

Exit criteria:

- A sample or test application can acquire a device, begin a frame, record a
  clear, and present it.
- Resource and shader failures return recoverable Pintor errors.
- Driver misuse is handled or reported through validation mode.

### Phase 6: Vulkan direct backend

1. Implement instance and physical-device selection.
2. Implement logical-device and queue selection.
3. Implement descriptor layouts and resource bindings.
4. Implement buffer, texture, sampler, shader, and pipeline creation.
5. Implement explicit synchronization and resource barriers.
6. Implement command allocation and submission.
7. Implement swapchain recreation and presentation.
8. Handle surface loss and swapchain errors through `SwapchainLost` or a
   documented equivalent.
9. Add validation-layer support and optional debug markers.

Exit criteria:

- Vulkan can run a minimal clear/draw/present loop.
- Resource generation and stale-handle behavior match the common semantics.
- Swapchain loss is recoverable and documented.

### Phase 7: RHI backend

1. Select or vendor the RHI dependency behind `ENABLE_NVRHI`.
2. Implement the RHI device and command recorder.
3. Translate Pintor resources and descriptors into RHI objects.
4. Translate the portable binding model into RHI binding coordinates.
5. Map RHI state tracking and synchronization to Pintor barriers.
6. Implement presentation and native-device escapes.
7. Keep RHI-specific types out of public core headers.

Exit criteria:

- The RHI backend implements the same device and command contract as direct
  backends.
- Application code can switch backends without changing portable recording code.

### Phase 8: Platform adapters

1. Define reference native-window adapter examples for supported hosts.
2. Implement Metal presentation hooks where supported.
3. Implement host/context hooks required by OpenGL.
4. Implement Vulkan or Direct3D surface hooks where supported.
5. Add resize, minimization, and surface-loss handling.
6. Keep native handles opaque and backend-specific.

Exit criteria:

- The core and public renderer headers do not include window SDK dependencies.
- Backend implementations receive surfaces through the provider interfaces.

### Phase 9: Dear ImGui integration

1. Add the Dear ImGui dependency behind `ENABLE_IMGUI`.
2. Forward `GuiFrameInput` to an actual native GUI context.
3. Generate real vertices, indices, draw lists, clipping rectangles, and texture
   identifiers.
4. Create GUI pipelines and font-atlas resources.
5. Implement font-atlas upload and renderer-texture registration.
6. Record GUI draw lists using `ICommandRecorder`.
7. Return unsupported or setup errors instead of silently succeeding.
8. Preserve the `IGuiBackend` interface as renderer-independent.

Exit criteria:

- A real Dear ImGui context can be created and destroyed.
- GUI draw data can be uploaded and rendered by a concrete backend.
- GUI work remains isolated behind the peer adapter.

### Phase 10: Examples and release hardening

1. Add a minimal clear-screen example.
2. Add a triangle or indexed-draw example.
3. Add resource-copy or compute examples when supported.
4. Add a GUI example after the GUI backend is complete.
5. Add build instructions for every supported generator.
6. Add CI builds for debug and release configurations.
7. Add API compatibility and deprecation policy.
8. Publish generated API documentation.

Exit criteria:

- A new checkout can build Pintor and a runnable example.
- Documentation matches observable behavior.
- Core and integration tests are repeatable on supported platforms.

## 5. Resource Lifetime and Handle Semantics

Concrete devices must guarantee:

- Each resource category uses a distinct handle type.
- A handle contains an index and generation.
- Generation changes when an index is reused.
- Destroying a resource invalidates its handle at a documented device or frame
  boundary.
- Foreign-device handles are rejected.
- Invalid and stale handles cannot alias or access replacement resources.
- Resource destruction does not leave externally visible pointers into freed
  memory.

The core handle implementation is not required to track device ownership. The
device implementation must enforce that part of the contract.

## 6. Error Semantics

Recoverable failures should use `ErrorCode`, `Error`, `Result<T>`, and
`VoidResult`.

Common expected categories include:

- unsupported backend or feature;
- invalid argument or descriptor;
- invalid or stale handle;
- resource allocation failure;
- shader compilation failure;
- file access failure;
- surface or context failure;
- swapchain loss; and
- submission failure.

Exceptions should remain reserved for programmer misuse or broken invariants
unless a public API explicitly chooses another behavior.

## 7. Build and CI Plan

Premake5 should remain the C++ build entry point for the initial
implementation. The workspace should:

- generate C++17 static-library projects;
- compile tests and dependencies consistently;
- expose OpenGL, Vulkan, NVRHI, and ImGui build options;
- avoid including or linking disabled backends;
- support Windows, Linux, and macOS actions where dependencies permit;
- run debug and release test configurations; and
- validate generated projects through CI.

Repository maintenance scripts should cover Premake installation and generated
project cleanup/reset.

## 8. Documentation Updates

Documentation must be updated whenever an implementation phase changes:

- `README.md`: project status and build instructions.
- `CHANGELOG.md`: notable additions and behavior changes.
- `docs/Architecture.md`: implementation tiers and ownership.
- `docs/Concepts.md`: renderer and GUI vocabulary.
- `docs/Semantics.md`: observable behavior and lifecycle rules.
- Public header comments: exact contracts and preconditions.
- Doxygen configuration: project inputs and main page.

## 9. Out of Scope

Pintor should not implement:

- scene graphs or entity-component systems;
- application lifecycle management;
- input or event dispatch;
- camera controllers;
- 2D sprite batching or renderer subsystems;
- engine-specific render passes;
- content pipelines;
- script bindings; or
- a global process-wide renderer.

These concerns may be built above Pintor by applications and engines.

## 10. Definition of Done

Pintor reaches a usable renderer foundation when:

- one or more concrete graphics devices implement `IRenderDevice`;
- one or more concrete recorders implement `ICommandRecorder`;
- resource handles are safely allocated and invalidated;
- command submission and presentation are implemented;
- backend discovery works from compiled build features;
- GUI data can be generated and rendered through a concrete adapter;
- unit and integration tests run through Premake;
- examples demonstrate clear, draw, and GUI workflows;
- API documentation matches the implementation; and
- no public core API requires a windowing, GUI, or graphics SDK.
