# Changelog

All notable changes to this project are documented here.
Format: [Keep a Changelog](https://keepachangelog.com/en/1.1.0/). Versioning: [SemVer](https://semver.org/).

## [Unreleased]

### Fixed

- Fixed outdated documentation checks that prevented GitHub Pages deployment.

### Added

- Added `CreateRenderDevice()` and `GetAvailableBackends()` dispatch in
  `DeviceFactory.cpp`, controlled by compile-time `PINTOR_RENDERER_ENABLE_*`
  definitions.
- Added direct-tier interfaces and stub devices/recorders for OpenGL and
  Vulkan.
- Added RHI-tier interfaces and a stub NVRHI device/recorder.
- Added GoogleTest coverage for enabled, disabled, unknown, and unimplemented
  backend factory selections.
- Added renderer-independent GUI contracts for frame input, draw lists,
  draw commands, texture identifiers, and an `IGuiBackend` factory.
- Added an `ImGuiBackend` stub and a no-op `IGuiRendererBinding` implementation.
  Both establish the GUI integration boundary without linking Dear ImGui or
  implementing font-atlas upload and draw recording.
- Added a GoogleTest `Span<T>` test project.
- Added C++17-compatible public renderer contracts for:
  - Resource descriptors for buffers, textures, samplers, shaders, pipelines,
    render passes, framebuffers, vertex layouts, and binding layouts.
  - An app-owned `IRenderDevice` interface, device capabilities and creation
    settings, backend discovery, and the `CreateRenderDevice` factory contract.
  - A portable `ICommandRecorder` interface for rendering, compute, copy,
    resource-barrier, and debug commands.
  - Non-owning `Span<T>` views for APIs that consume contiguous sequences.
- Added platform-neutral `IWindowProvider` and graphics-facing
  `IRenderSurfaceProvider` interfaces for native-window and presentation
  interoperability.
- Added the initial C++17-compatible renderer core headers for:
  - Recoverable `Result<T>`, `VoidResult`, `Error`, and `ErrorCode` types.
  - Generation-checked resource handles for buffers, textures, samplers,
    shader modules, pipelines, render passes, framebuffers, and descriptor sets.
  - Portable backend, pixel format, resource usage, pipeline state, and geometry
    types.
- Added backend-name and format-helper implementations, including depth,
  stencil, compressed-format, and texel-size queries.
- Added Premake5 support for a C++17 static library and optional graphics
  backend and GUI build groups.
- Added project metadata and MIT licensing.
- Added architecture, concepts, semantics, build, and status documentation.
- Added repository maintenance scripts for Premake installation and generated
  Visual Studio project generation/reset.

### Changed

- Clarified that OpenGL, Vulkan, and NVRHI are discoverable compile-time
  backend groups but remain non-functional stubs.
- Updated repository status documentation to distinguish implemented contracts
  and build dispatch from resource allocation, command execution, presentation,
  real GUI integration, and GPU backends.
- Replaced the placeholder README with repository status, goals, current C++
  surface, build instructions, layout, and roadmap information.
- Replaced placeholder architecture, concepts, and semantics pages with
  documentation grounded in the current implementation.
- Updated Doxygen configuration to use the Pintor README as the documentation
  main page and to include the repository's actual C++ and documentation inputs.

