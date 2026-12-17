@page Concepts Pintor Concepts

# Pintor Concepts

Pintor is a reusable rendering foundation. It defines portable renderer
vocabulary while leaving window systems and graphics frameworks to explicit
adapters.

## Standalone library

A Pintor-based program should be able to use the renderer without depending on
a specific engine. It must not require a scene graph, entity system, game loop,
event system, or application layer.

The host application owns devices and chooses the implementation. This supports
engines, tools, tests, and standalone applications that share the same renderer
contracts.

## Renderer core

The renderer core describes:

- resource and pipeline data;
- format and memory usage;
- typed resource identities;
- frame and command concepts;
- recoverable errors;
- backend capability and tier identity.

The core vocabulary is backend-neutral. Backend code translates that vocabulary
into graphics API calls or RHI operations.

## Resource descriptors

Creation follows a descriptor-and-factory model. Plain descriptors state what
should be created, including dimensions, format, usage, memory intent, shader
code, pipeline configuration, attachments, and binding layout.

The public descriptor surface currently includes `BufferDesc`,
`TextureDesc`, `SamplerDesc`, `ShaderModuleDesc`, `GraphicsPipelineDesc`,
`ComputePipelineDesc`, `RenderPassDesc`, `FramebufferDesc`, and their
supporting vertex and state structures. The selected device performs backend
allocation and returns a typed handle after a concrete implementation is
provided.

This keeps construction data separate from ownership and makes resource creation
consistent across buffer, texture, sampler, shader, pipeline, render-pass,
framebuffer, and descriptor-set types.

## Typed resource handles

Resource handles are intentionally not raw pointers. They identify a resource
slot and generation while remaining small enough to pass by value.

The tag attached to a handle defines its category. For example, a texture handle
cannot be substituted for a buffer handle at compile time. Generation values
allow a resource implementation to recognize stale references after a slot is
reused.

## Direct backends

A direct backend manages the graphics API itself. The host and implementation
may need to coordinate resource state, synchronization, barriers, and
presentation details.

Examples in this concept include OpenGL and Vulkan. Direct backends should
implement the same command semantics, while retaining API-specific internals.

## RHI backends

An RHI backend uses a higher-level rendering abstraction to manage resources
and state. NVRHI is one planned RHI implementation. RHI should not introduce a
separate application-facing command model; it should implement the same
portable concepts and command sequence as direct backends.

The backend tier communicates responsibility:

- **Direct:** explicit API and resource-state management.
- **RHI:** state and synchronization delegated to the abstraction.

The repository currently has NVRHI-shaped tier interfaces and a stub
implementation. It does not link or initialize the NVRHI library.

## Binding model

Pintor uses set and binding coordinates for resource association:

```text
{ set, binding, resource kind }
```

This model is portable across descriptor-set APIs and RHI implementations.
It replaces texture-unit-only binding because a texture slot does not express
the full range of uniform, storage, sampler, and descriptor-set relationships.

Binding layouts describe the expected association. Recorded commands apply
concrete resource handles to matching set and binding coordinates.

## Command recording

The command model separates recording from submission. `ICommandRecorder`
declares portable operations such as binding resources, setting viewport state,
copying, drawing, dispatching, inserting barriers, and beginning and ending
dynamic render passes.

Submitting a recorded sequence is a separate `IRenderDevice::Submit()`
operation. The recording interface does not vary by direct or RHI backend.
OpenGL, Vulkan, and NVRHI recorders are present as stubs and currently discard
recorded operations. Concrete recorders and submit implementations are planned.

## Frame lifecycle

A frame is a bounded lifetime for frame-owned work. The intended lifecycle
includes `BeginFrame()`, acquiring a command recorder, recording commands,
`Submit()`, `EndFrame()`, and presentation or frame completion when required.

Exact backend synchronization rules belong to implementations. The public
lifecycle must remain consistent enough for host applications to avoid backend
names in normal frame code.

## Window independence

Pintor does not own a window. A host supplies a native window handle and size
through `IWindowProvider`. `IRenderSurfaceProvider` optionally exposes
graphics-context and presentation hooks such as Metal layers and OpenGL context
management. Presentation and graphics-context interoperability remain separate
from core resources.

This allows the library to run under any host window system, including systems
outside a game engine or application framework.

## GUI independence

A GUI backend provides input and draw-data integration for a selected GUI
library. It is independent of the render-device and command-recorder interfaces.
`GuiFrameInput` is a platform-neutral snapshot, while `GuiDrawData` contains
tier-neutral vertices, indices, draw commands, clipping rectangles, and texture
identifiers.

An explicit optional adapter may connect GUI output to renderer resources and
recording calls. `IGuiRendererBinding` is the only public Pintor type that
depends on both a GUI backend and a renderer device. The GUI backend does not
become a mandatory renderer layer, and a renderer does not need to know the GUI
library.

The included `ImGuiBackend` is currently a stub. It accepts frame input, emits
empty draw data, performs no texture registration, and exposes no native
context. Real Dear ImGui integration and binding operations remain planned.

## Result-oriented failures

Recoverable operations use `ErrorCode`, `Error`, `Result<T>`, and `VoidResult`.
An error identifies a category and may include details. Callers decide whether
to retry, recreate, report, or degrade.

Exceptions and assertions remain appropriate for programmer misuse or broken
invariants, not ordinary resource or swapchain failures.

## Vertex layout

Vertex layouts describe attribute locations and formats. A builder can calculate
offset and stride values from attribute order, while an explicit layout remains
available for cases that require full control.

This keeps host code from manually recalculating offsets for common layouts
without removing portability or control.

## Engine-level exclusions

Pintor does not define:

- scene graphs or entity-component systems;
- application lifecycles;
- input or event dispatch;
- camera controllers;
- 2D batching or sprite subsystems;
- engine-specific render passes;
- content pipelines.

Applications and engines may build these features on resources, handles,
pipelines, and command recorders.