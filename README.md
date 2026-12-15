# Pintor

Pintor is a standalone, windowing-system-agnostic rendering library for C++.
It is designed to be a reusable renderer dependency rather than a subsystem
owned by one engine or application.

The project is currently in an architecture and type-foundation phase. Its
implemented public surface is small and deliberately explicit: core renderer
types, generation-checked handles, format helpers, backend identity, and
recoverable error/result types. Resource creation, command recording,
presentation, and graphics backends are planned rather than implemented.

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

Backend name and format helper implementations are in `cpp/src/core/types/`.
The library targets C++17 for compatibility with existing C++17 projects.

## Repository layout

```text
cpp/
  include/pintor/renderer/core/  Public core headers
  src/core/types/                Current type implementations
  premake5.lua                   C++17 Premake workspace and build toggles
docs/
  Architecture.md                 Repository structure and implementation tiers
  Concepts.md                     Core vocabulary and design principles
  Semantics.md                    Current and planned API behavior
project.ini                        Shared project metadata
```

## Build

Premake5 is the C++ build entry point:

```sh
cd cpp
premake5 gmake2
make -C build config=debug_x64
```

The Premake script also supports the `vs2022` and `xcode4` actions and keeps
optional backend groups behind `ENABLE_OPENGL`, `ENABLE_VULKAN`,
`ENABLE_NVRHI`, and `ENABLE_IMGUI` flags.

These flags describe the intended build layout. No OpenGL, Vulkan, NVRHI, or
Dear ImGui implementation is present in the current checkout.

## Documentation

- [Architecture](docs/Architecture.md)
- [Semantics](docs/Semantics.md)
- [Concepts](docs/Concepts.md)
- [Contributing](CONTRIBUTING.md)

## Status and roadmap

Planned work includes:

1. Resource descriptors and descriptor/factory APIs.
2. An app-owned render-device interface and command recorder.
3. Direct OpenGL and Vulkan implementations.
4. An NVRHI-backed implementation.
5. Window and render-surface adapters.
6. A peer GUI backend and explicit renderer binding.
7. Tests and runnable examples.

Project metadata is shared in `project.ini`; version `0.1.0` is the current
declared project version.
