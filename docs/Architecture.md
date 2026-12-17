@page Architecture Pintor Architecture

# Pintor Architecture

Pintor is organized around a window-system-independent renderer core and
replaceable graphics implementations. The architecture separates portable
contracts from host-platform and graphics-API details.

## Repository structure

```text
cpp/
  include/pintor/platform/       Native-window provider contracts
  include/pintor/renderer/       Surface-provider contracts
  include/pintor/renderer/core/  Public C++ core, descriptor, and device types
  include/pintor/gui/            Renderer-independent GUI and ImGui stub contracts
  include/pintor/GuiRendererBinding.hpp
                                 Optional GUI/renderer adapter
  src/core/types/                Implementations for backend and format helpers
  src/core/DeviceFactory.cpp     Compile-time backend discovery and dispatch
  src/gui/                       GUI dispatch and stub implementations
  src/direct/gl/                 OpenGL device and recorder stubs
  src/direct/vulkan/             Vulkan device and recorder stubs
  src/rhi/nvrhi_backend/         NVRHI device and recorder stubs
  premake5.lua                   C++17 library and test workspace
docs/                            Doxygen documentation pages
project.ini                        Shared project metadata
scripts/                           Repository and Git hook utilities
tools/                             Formatting and repository maintenance tools
```

The active implementation is C++. Python is described in project metadata as
a future or parallel implementation, but no Python package or source tree
currently exists in this repository.

## Current implementation boundary

The present public surface is a foundational core:

- Core data types describe formats, memory usage, pipeline state, geometry,
  backend identity, and resource handles.
- `Result<T>` and `VoidResult` provide status-bearing operations without
  exceptions.
- Format helpers classify depth, stencil, and compressed formats and report
  texel sizes for uncompressed formats.
- Backend helpers convert backend kinds and tiers to readable names.
- Resource descriptor structures describe buffers, textures, samplers, shaders,
  pipelines, render passes, framebuffers, vertex layouts, and binding layouts.
- `IRenderDevice`, `ICommandRecorder`, `IWindowProvider`, and
  `IRenderSurfaceProvider` declare the root device, command, window, and
  presentation contracts.
- `Span<T>` supplies non-owning contiguous views to public APIs.
- `gui::IGuiBackend` describes renderer-independent GUI input, draw data,
  texture identifiers, and backend lifecycle operations.
- `ImGuiBackend` provides a compile-and-link stub with empty draw data.
- `IGuiRendererBinding` declares the optional bridge from GUI draw data to
  renderer resources and command recording.

These additions declare C++ interfaces and value types. The repository does
have compile-time backend dispatch and stub Direct/RHI implementations, but it
does not yet contain functional resource allocation, command execution,
presentation, real ImGui integration, or graphics API initialization. The GUI
backend/binding implementations and the OpenGL, Vulkan, and NVRHI
devices/recorders are architectural stubs: they return unsupported operations,
empty data, or no-op behavior as documented by their headers.

## Intended type tiers

The design is divided into stable tiers as the API grows:

1. **Descriptors and core values**
   Plain structures describe resources and pipeline state. Examples include
   buffer, texture, shader, pipeline, sampler, render-pass, framebuffer, and
   binding-layout descriptions. This tier has no device ownership and is
   declared in the public headers.
2. **Root device interface**
   A render device owns resource lifetime and frame lifecycle, creates
   resources, and supplies command recorders. `IRenderDevice` declares this
   contract, while concrete implementations are pending.
3. **Recording interface**
   A command recorder accepts one portable command vocabulary for binding,
   drawing, dispatching, copying, barriers, and presentation-related work.
   `ICommandRecorder` is the declared contract, not an implemented recorder.
4. **Backend implementations**
   Direct backends implement graphics APIs explicitly; RHI backends implement
   the same root concepts through a higher-level abstraction.

OpenGL and Vulkan currently provide direct-tier stub types. NVRHI provides an
RHI-tier stub type. `CreateRenderDevice()` dispatches only to backends enabled
by Premake macros. None of these stubs initializes an external API or
vendor library.

The direct and RHI tiers should remain sibling implementations. Neither
should expose a second application-facing command vocabulary.

## Ownership and lifetime

The host application constructs and owns render devices. Devices and resources
are not global singletons. A unique ownership model prevents hidden lifetime
coupling and permits independent devices, test instances, headless rendering,
and multi-window hosts.

Resources are represented by typed handles rather than raw pointers. Handles
include an index and generation so stale handles can be distinguished from
replacement resources.

## Backend and API boundary

Current backend types identify OpenGL, Vulkan, Direct3D 12, Metal, and NVRHI,
and distinguish direct state management from RHI state tracking.

The intended direct tier includes APIs such as OpenGL and Vulkan. The intended
RHI tier includes implementations such as NVRHI. Optional backend support
should be compile-time selectable and should not require unsupported SDK
dependencies for unrelated builds.

Backend identifiers are capability and namespace foundations. The factory
reports enabled backend groups and constructs their stub device types; it does
not imply that a GPU implementation is available. Direct D3D12 and Metal
implementations are not present.

## Platform boundary

Pintor should remain independent of windowing SDKs. A host application provides
generic native-window and dimension information through `IWindowProvider`.
Graphics-specific presentation can add native surface or context
interoperability through `IRenderSurfaceProvider`.

This split keeps core resources and command semantics reusable in engines,
tests, tools, and applications with different platform layers.

## GUI boundary

The GUI subsystem should be a peer abstraction. A GUI backend should not inherit
from or contain a renderer, and a renderer should not know about GUI frameworks.

If integration is needed, an explicit adapter constructs or binds a GUI backend
to the host's chosen renderer. This preserves standalone use and avoids making
the GUI an engine-specific layer.

The current GUI peer is `IGuiBackend`. It receives platform-independent frame
input and produces `GuiDrawData`; it never owns renderer resources or a
command recorder. `IGuiRendererBinding` is the one public adapter that refers
to both sides. `ImGuiBackend` is a stub implementation and does not create or
depend on a native Dear ImGui context.

## Error and status model

Recoverable operations use `ErrorCode` plus a human-readable `Error`, or the
corresponding `Result<T>`/`VoidResult`. Common categories include unsupported
features and backends, resource allocation, invalid handles and arguments,
shader compilation, file access, and swapchain loss.

Exceptions are not the normal contract for recoverable renderer failures.
Programmer misuse and invariant violations may still be enforced by assertions
or debug checks.

## Explicit out-of-scope concerns

Pintor is a renderer foundation, not an engine framework. Scene graphs,
entity systems, renderer components, `Renderer2D`, orthographic or first-person
cameras, input systems, and application lifecycle management belong above this
layer.