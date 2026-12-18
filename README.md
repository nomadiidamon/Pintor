@mainpage Pintor

# Pintor

Pintor is a standalone, windowing-system-agnostic rendering library for C++.
It is designed to be a reusable renderer dependency rather than a subsystem
owned by one engine or application.

The project is currently in an architecture and type-foundation phase. Its
implemented public surface is small and deliberately explicit: core renderer
types, generation-checked handles, format helpers, backend identity,
recoverable error/result types, resource and pipeline descriptors, and the
renderer/device interfaces. A renderer-independent GUI backend contract,
Dear ImGui stub backend, optional GUI/renderer binding, direct- and RHI-tier
interfaces, and a compile-time device factory are also present.

OpenGL, Vulkan, and NVRHI have factory and recorder/device declarations, but
their implementations are stubs: resource creation and buffer writes report
`UnsupportedFeature`, command and lifecycle operations are no-ops, and native
handles/backbuffers are empty. Real graphics execution, presentation, Dear
ImGui integration, and GUI draw recording are not yet implemented.

## Goals

- **App-owned devices:** renderer state should be instantiated and owned by
  the host application, not hidden behind a process-wide singleton.
- **Window-system independence:** rendering contracts should not depend on a
  particular window SDK. A host supplies native window and presentation
  information through adapters.
- **Direct and RHI implementations:** direct backends and RHI-backed
  implementations should be sibling choices with a consistent command
  vocabulary.
- **Descriptor-set-style resources:** binding should use set and binding
  coordinates that map naturally to Vulkan, Direct3D 12, and RHI APIs.
- **Recoverable failures:** operations that can fail return a status or
  result instead of relying on exceptions.
- **Portable core contracts:** resources and pipeline concepts should be
  described through plain data, with backend-specific code behind interfaces.
- **GUI independence:** GUI integration should be a peer adapter, not a
  renderer layer or engine-specific base class.

Pintor deliberately does not include a scene graph, camera-controller, or
2D renderer. Those are application or engine concerns built above the
renderer.

## Current C++ surface

The headers in `cpp/include/pintor/renderer/core/` currently provide:

- `Result.hpp` - `Error`, `ErrorCode`, `Result<T>`, and `VoidResult`.
- `types/Handles.hpp` - strongly typed, generation-checked resource handles.
- `types/Backend.hpp` - backend kinds and direct/RHI tiers.
- `types/Formats.hpp` - portable format values and format/helper queries.
- `types/ResourceUsage.hpp` - buffer, texture, and memory-access usage flags.
- `types/PipelineState.hpp` - topology, raster, blend, depth, shader, and index
  state values.
- `types/Geometry.hpp` - extents, offsets, rectangles, viewports, and clear values.
- `Types.hpp` - a compatibility umbrella for the individual type headers.
- `Span.hpp` - a non-owning view over contiguous element storage.
- `ResourceDesc.hpp` - compatibility umbrella for buffer, texture, sampler,
  shader, pipeline, render-pass, and framebuffer descriptors.
- `RenderDevice.hpp` - the app-owned device interface, capabilities, and frame
  lifecycle contract.
- `DeviceFactory.hpp` - the device factory and available-backend queries.
- `CommandRecorder.hpp` - the portable graphics, compute, copy, barrier, and
  debug command-recording interface.

Platform and renderer interop contracts are under:

- `cpp/include/pintor/platform/WindowProvider.hpp` -
  native-window handles and dimensions.
- `cpp/include/pintor/renderer/RenderSurfaceProvider.hpp` -
  host-window, Metal, and optional OpenGL surface hooks.

The GUI integration surface is under:

- `cpp/include/pintor/gui/GuiBackend.hpp` - renderer-independent GUI input,
  draw-data, texture-id, and backend contracts.
- `cpp/include/pintor/gui/imgui_backend/ImGuiBackend.hpp` -
  a Dear ImGui-shaped stub that returns empty draw data.
- `cpp/include/pintor/GuiRendererBinding.hpp` -
  an optional adapter between GUI draw data and renderer command recording.

The GUI and renderer implementations are currently stubs. `CreateGuiBackend()`
returns the ImGui stub, and `CreateGuiRendererBinding()` constructs a binding
whose operations report `UnsupportedFeature`.

The renderer factory currently dispatches to compile-time-enabled backend
stubs. `GetAvailableBackends()` reports only enabled OpenGL, Vulkan, or NVRHI
groups. `CreateRenderDevice()` returns `UnsupportedBackend` for disabled and
unknown backends.

Backend name and format helper implementations are in `cpp/src/core/types/`.
The library targets C++17 for compatibility with existing C++17 projects.

## Repository layout

```text
cpp/
  include/pintor/               Public GUI, platform, binding, and renderer headers
  include/pintor/platform/      Native-window provider contracts
  include/pintor/renderer/      Surface-provider contracts
  include/pintor/renderer/core/ Public core, descriptor, and device headers
  src/core/types/               Current type implementations
  src/core/DeviceFactory.cpp    Compile-time backend dispatch
  src/gui/                     GUI backend dispatch and stub implementations
  src/GuiRendererBinding.cpp   Stub GUI/renderer binding
  src/direct/gl/               OpenGL tier and recorder stubs
  src/direct/vulkan/           Vulkan tier and recorder stubs
  src/rhi/nvrhi_backend/       NVRHI tier and recorder stubs
  tests/renderer/core/         GoogleTest unit tests
  premake5.lua                 C++17 Premake workspace and build toggles
docs/
  Architecture.md                 Repository structure and implementation tiers
  Concepts.md                     Core vocabulary and design principles
  Semantics.md                    Current and planned API behavior
project.ini                        Shared project metadata
```

## Build

Premake5 is the C++ build entry point:

To install Premake locally, run `python cpp/scripts/install_premake5.py` from
the repository root. Unless Premake is already on `PATH`, it is installed to
`cpp/vendor/bin/premake`. On Windows, run `cpp/scripts/Win-GenCPP.bat` to
generate the Visual Studio 2022 solution and `cpp/scripts/ResetCPP.bat` to
remove generated C++ project and build files.

```sh
cd cpp
premake5 gmake2
make -C build config=debug_x64
```

The Premake script also supports the `vs2022` and `xcode4` actions and keeps
optional backend groups behind `ENABLE_OPENGL`, `ENABLE_VULKAN`,
`ENABLE_NVRHI`, and `ENABLE_IMGUI` flags.

These flags control which backend discovery and stub source groups are compiled.
They do not enable functional graphics or Dear ImGui implementations.

## Documentation

- [Architecture](https://nomadiidamon.github.io/Pintor/Architecture.html)
- [Semantics](https://nomadiidamon.github.io/Pintor/Semantics.html)
- [Concepts](https://nomadiidamon.github.io/Pintor/Concepts.html)
- [Contributing](https://nomadiidamon.github.io/Pintor/contributing.html)

## Status and roadmap

Planned work includes:

1. Concrete device, resource, and command implementations.
2. Direct OpenGL and Vulkan implementations.
3. An NVRHI-backed implementation.
4. Backend-specific window and render-surface adapters.
5. A peer GUI backend and explicit renderer binding.
6. Real Dear ImGui integration and GUI draw recording.
7. Tests and runnable examples.

Project metadata is shared in `project.ini`; version `0.1.0` is the current
declared project version.
