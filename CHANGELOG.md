# Changelog

All notable changes to this project are documented here.
Format: [Keep a Changelog](https://keepachangelog.com/en/1.1.0/). Versioning: [SemVer](https://semver.org/).

## [Unreleased]

### Added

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

### Changed

- Replaced the placeholder README with repository status, goals, current C++
  surface, build instructions, layout, and roadmap information.
- Replaced placeholder architecture, concepts, and semantics pages with
  documentation grounded in the current implementation.
- Updated Doxygen configuration to use the Pintor README as the documentation
  main page and to include the repository's actual C++ and documentation inputs.

