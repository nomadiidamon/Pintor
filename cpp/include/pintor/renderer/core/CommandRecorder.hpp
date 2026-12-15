/**
 * @file CommandRecorder.hpp
 * @brief Common command-recording interface for all renderer backends.
 * @details Every operation an application uses to record GPU work is declared
 * once on ICommandRecorder. Backend-specific recorder interfaces add native
 * escape hatches only; portable application code can remain independent of
 * whether a backend uses direct or RHI command recording.
 */

#pragma once

#include <cstdint>
#include <string_view>

#include "pintor/renderer/core/Span.hpp"
#include "pintor/renderer/core/Types.hpp"
#include "pintor/renderer/core/ResourceDesc.hpp" // LoadOp, StoreOp, BindingKind

namespace pintor::renderer {

/**
 * @struct RenderTargetBinding
 * @brief Describes a color target for a dynamic rendering scope.
 * @details This structure uses dynamic-rendering semantics that can be mapped
 * by direct backends to a framebuffer or render-pass begin operation.
 */
struct RenderTargetBinding {
    /// @brief Texture used as the color attachment.
    TextureHandle texture;
    /// @brief Operation used to initialize the attachment contents.
    LoadOp loadOp = LoadOp::Clear;
    /// @brief Operation used to retain or discard the attachment contents.
    StoreOp storeOp = StoreOp::Store;
    /// @brief RGBA value used when loadOp is LoadOp::Clear.
    ClearColor clearColor;
};

/**
 * @struct DepthTargetBinding
 * @brief Describes a depth-stencil target for a dynamic rendering scope.
 */
struct DepthTargetBinding {
    /// @brief Texture used as the depth-stencil attachment.
    TextureHandle texture;
    /// @brief Operation used to initialize the attachment contents.
    LoadOp loadOp = LoadOp::Clear;
    /// @brief Operation used to retain or discard the attachment contents.
    StoreOp storeOp = StoreOp::Store;
    /// @brief Depth and stencil values used when loadOp is LoadOp::Clear.
    ClearDepthStencil clearValue;
};

/**
 * @struct RenderingBeginInfo
 * @brief Describes the targets and area of a dynamic render pass.
 */
struct RenderingBeginInfo {
    /// @brief Span of color attachment bindings.
    Span<const RenderTargetBinding> colorTargets;
    /// @brief Optional depth-stencil attachment; null means no depth target.
    const DepthTargetBinding* depthTarget = nullptr;
    /// @brief Pixel region in which rendering is performed.
    Extent2D renderArea;
};

/**
 * @struct ResourceBinding
 * @brief Binds one resource to a pipeline descriptor set and binding slot.
 * @details set and binding must match a BindingLayoutEntry declared by the
 * active pipeline. Exactly one resource field must match kind.
 */
struct ResourceBinding {
    /// @brief Descriptor set containing the binding.
    std::uint32_t set = 0;
    /// @brief Binding slot within the descriptor set.
    std::uint32_t binding = 0;
    /// @brief Kind of resource represented by this binding.
    BindingKind kind = BindingKind::UniformBuffer;

    /// @brief Buffer resource for buffer binding kinds.
    BufferHandle buffer;
    /// @brief Texture resource for texture binding kinds.
    TextureHandle texture;
    /// @brief Sampler resource for sampler binding kinds.
    SamplerHandle sampler;

    /// @brief Byte offset into buffer.
    std::uint64_t bufferOffset = 0;
    /// @brief Byte range bound from bufferOffset; zero means the remainder.
    std::uint64_t bufferRange = 0;
};

/**
 * @struct IndirectDrawArgs
 * @brief Locates indirect argument data for a draw or indexed draw.
 */
struct IndirectDrawArgs {
    /// @brief Buffer containing the indirect argument structure.
    BufferHandle buffer;
    /// @brief Byte offset to the indirect argument data.
    std::uint64_t offset = 0;
    /// @brief Number of draw arguments to execute.
    std::uint32_t drawCount = 1;
    /// @brief Byte stride between indirect argument structures.
    std::uint32_t stride = 0;
};

/**
 * @enum ResourceState
 * @brief Describes the usage state of a buffer or texture.
 * @details Direct backends use explicit barriers to enforce these transitions.
 * RHI backends may track state automatically and treat explicit barriers as
 * advisory hints.
 */
enum class ResourceState : std::uint8_t {
    /// @brief State is unknown or has not been established.
    Undefined = 0,
    /// @brief Resource is readable as a vertex buffer.
    VertexBufferRead,
    /// @brief Resource is readable as an index buffer.
    IndexBufferRead,
    /// @brief Resource is readable as a uniform buffer.
    UniformBufferRead,
    /// @brief Resource is readable by shaders.
    ShaderResourceRead,
    /// @brief Resource is readable and writable by unordered-access operations.
    UnorderedAccess,
    /// @brief Resource is usable as a render target.
    RenderTarget,
    /// @brief Resource is writable as a depth-stencil target.
    DepthStencilWrite,
    /// @brief Resource is readable as a depth-stencil target.
    DepthStencilRead,
    /// @brief Resource is usable as a copy source.
    CopySrc,
    /// @brief Resource is usable as a copy destination.
    CopyDst,
    /// @brief Resource is usable for presentation.
    Present,
};

/**
 * @struct BufferBarrier
 * @brief Specifies a resource-state transition for a buffer.
 */
struct BufferBarrier {
    /// @brief Buffer to transition.
    BufferHandle buffer;
    /// @brief Required state before the transition.
    ResourceState before = ResourceState::Undefined;
    /// @brief Required state after the transition.
    ResourceState after = ResourceState::Undefined;
};

/**
 * @struct TextureBarrier
 * @brief Specifies a resource-state transition for a texture.
 */
struct TextureBarrier {
    /// @brief Texture to transition.
    TextureHandle texture;
    /// @brief Required state before the transition.
    ResourceState before = ResourceState::Undefined;
    /// @brief Required state after the transition.
    ResourceState after = ResourceState::Undefined;
};

/**
 * @class ICommandRecorder
 * @brief Records portable graphics, compute, copy, and synchronization commands.
 * @details A recorder is acquired from IRenderDevice and is valid only for the
 * frame scope established by BeginFrame() and EndFrame().
 */
class ICommandRecorder {
public:
    /// @brief Destroys the command recorder.
    virtual ~ICommandRecorder() = default;

    /**
     * @brief Returns the implementation tier used for command recording.
     * @return The direct or RHI backend tier.
     */
    virtual BackendTier GetBackendTier() const noexcept = 0;

    /** @name Recording scope */
    /** @{ */

    /// @brief Begins recording commands.
    virtual void Begin() = 0;
    /// @brief Ends recording commands and makes the recorder ready for submission.
    virtual void End() = 0;

    /**
     * @brief Begins dynamic rendering into one or more targets.
     * @param info Color, depth, and render-area bindings.
     */
    virtual void BeginRenderPass(const RenderingBeginInfo& info) = 0;
    /// @brief Ends the active dynamic rendering scope.
    virtual void EndRenderPass() = 0;
    /** @} */

    /** @name Fixed-function state */
    /** @{ */

    /**
     * @brief Sets the viewport used by subsequent draw operations.
     * @param viewport Viewport position, size, and depth range.
     */
    virtual void SetViewport(const Viewport& viewport) = 0;

    /**
     * @brief Sets the scissor rectangle used by subsequent draw operations.
     * @param scissor Pixel region used for fragment clipping.
     */
    virtual void SetScissor(const ScissorRect& scissor) = 0;
    /** @} */

    /** @name Pipeline and resource binding */
    /** @{ */

    /**
     * @brief Binds a graphics pipeline.
     * @param pipeline Graphics pipeline handle.
     */
    virtual void BindGraphicsPipeline(PipelineHandle pipeline) = 0;

    /**
     * @brief Binds a compute pipeline.
     * @param pipeline Compute pipeline handle.
     */
    virtual void BindComputePipeline(PipelineHandle pipeline) = 0;

    /**
     * @brief Binds one resource to the active pipeline.
     * @param binding Descriptor set, binding, resource kind, and optional range.
     */
    virtual void BindResource(const ResourceBinding& binding) = 0;

    /**
     * @brief Binds multiple resources to the active pipeline.
     * @param bindings Resource bindings to apply.
     */
    virtual void BindResources(Span<const ResourceBinding> bindings) = 0;

    /**
     * @brief Binds a vertex buffer to an input slot.
     * @param slot Vertex input slot.
     * @param buffer Vertex buffer handle.
     * @param offset Byte offset into the buffer.
     */
    virtual void BindVertexBuffer(std::uint32_t slot, BufferHandle buffer, std::uint64_t offset = 0) = 0;

    /**
     * @brief Binds an index buffer.
     * @param buffer Index buffer handle.
     * @param indexType Width of each index value.
     * @param offset Byte offset into the buffer.
     */
    virtual void BindIndexBuffer(BufferHandle buffer, IndexType indexType, std::uint64_t offset = 0) = 0;

    /**
     * @brief Sets small, frequently updated constants for selected shader stages.
     * @param stages Shader stages that receive the constants.
     * @param offset Byte offset within the push-constant block.
     * @param data Bytes to upload. Backends without native support may emulate
     * it with an internal uniform buffer.
     */
    virtual void SetPushConstants(ShaderStage stages, std::uint32_t offset,
                                   Span<const std::byte> data) = 0;
    /** @} */

    /** @name Draw and dispatch */
    /** @{ */

    /**
     * @brief Records a non-indexed draw.
     * @param vertexCount Number of vertices to draw.
     * @param instanceCount Number of instances to draw.
     * @param firstVertex Index of the first vertex.
     * @param firstInstance Index of the first instance.
     */
    virtual void Draw(std::uint32_t vertexCount, std::uint32_t instanceCount = 1,
                       std::uint32_t firstVertex = 0, std::uint32_t firstInstance = 0) = 0;

    /**
     * @brief Records an indexed draw.
     * @param indexCount Number of indices to draw.
     * @param instanceCount Number of instances to draw.
     * @param firstIndex Index of the first index.
     * @param vertexOffset Value added to each vertex index.
     * @param firstInstance Index of the first instance.
     */
    virtual void DrawIndexed(std::uint32_t indexCount, std::uint32_t instanceCount = 1,
                              std::uint32_t firstIndex = 0, std::int32_t vertexOffset = 0,
                              std::uint32_t firstInstance = 0) = 0;

    /**
     * @brief Records a non-indexed indirect draw.
     * @param args Buffer and offset containing the indirect arguments.
     */
    virtual void DrawIndirect(const IndirectDrawArgs& args) = 0;

    /**
     * @brief Records an indexed indirect draw.
     * @param args Buffer and offset containing the indirect arguments.
     */
    virtual void DrawIndexedIndirect(const IndirectDrawArgs& args) = 0;

    /**
     * @brief Records a compute dispatch.
     * @param groupCountX Number of work groups along X.
     * @param groupCountY Number of work groups along Y.
     * @param groupCountZ Number of work groups along Z.
     */
    virtual void Dispatch(std::uint32_t groupCountX, std::uint32_t groupCountY,
                           std::uint32_t groupCountZ) = 0;
    /** @} */

    /** @name Copy and transfer */
    /** @{ */

    /**
     * @brief Copies bytes between buffers.
     * @param src Source buffer handle.
     * @param srcOffset Byte offset in the source buffer.
     * @param dst Destination buffer handle.
     * @param dstOffset Byte offset in the destination buffer.
     * @param size Number of bytes to copy.
     */
    virtual void CopyBuffer(BufferHandle src, std::uint64_t srcOffset,
                             BufferHandle dst, std::uint64_t dstOffset, std::uint64_t size) = 0;

    /**
     * @brief Copies a buffer region into a texture region.
     * @param src Source buffer handle.
     * @param srcOffset Byte offset in the source buffer.
     * @param dst Destination texture handle.
     * @param dstOffset Texel offset in the destination texture.
     * @param extent Width, height, and depth of the copied region.
     * @param dstMipLevel Destination texture mip level.
     * @param dstArrayLayer Destination texture array layer.
     */
    virtual void CopyBufferToTexture(BufferHandle src, std::uint64_t srcOffset,
                                      TextureHandle dst, Offset3D dstOffset, Extent3D extent,
                                      std::uint32_t dstMipLevel = 0, std::uint32_t dstArrayLayer = 0) = 0;

    /**
     * @brief Copies a texture region into a buffer.
     * @param src Source texture handle.
     * @param srcOffset Texel offset in the source texture.
     * @param extent Width, height, and depth of the copied region.
     * @param dst Destination buffer handle.
     * @param dstOffset Byte offset in the destination buffer.
     * @param srcMipLevel Source texture mip level.
     * @param srcArrayLayer Source texture array layer.
     */
    virtual void CopyTextureToBuffer(TextureHandle src, Offset3D srcOffset, Extent3D extent,
                                      BufferHandle dst, std::uint64_t dstOffset,
                                      std::uint32_t srcMipLevel = 0, std::uint32_t srcArrayLayer = 0) = 0;

    /**
     * @brief Copies a texture region between textures.
     * @param src Source texture handle.
     * @param srcOffset Texel offset in the source texture.
     * @param dst Destination texture handle.
     * @param dstOffset Texel offset in the destination texture.
     * @param extent Width, height, and depth of the copied region.
     */
    virtual void CopyTexture(TextureHandle src, Offset3D srcOffset,
                              TextureHandle dst, Offset3D dstOffset, Extent3D extent) = 0;
    /** @} */

    /** @name Synchronization */
    /** @{ */

    /**
     * @brief Inserts buffer and texture resource-state barriers.
     * @param bufferBarriers Buffer transition requests.
     * @param textureBarriers Texture transition requests.
     * @details Direct backends enforce each transition. RHI backends may treat
     * explicit transitions as advisory state-tracking hints.
     */
    virtual void InsertBarrier(Span<const BufferBarrier> bufferBarriers,
                                Span<const TextureBarrier> textureBarriers) = 0;
    /** @} */

    /** @name Debug */
    /** @{ */

    /**
     * @brief Opens a debug-label scope.
     * @param label Human-readable scope name.
     */
    virtual void PushDebugGroup(std::string_view label) = 0;
    /// @brief Closes the innermost debug-label scope.
    virtual void PopDebugGroup() = 0;
    /** @} */

    /** @name Native escape hatch */
    /** @{ */

    /**
     * @brief Returns a backend-specific recorder or command-buffer handle.
     * @return An opaque pointer interpreted according to GetBackendTier() and
     * the concrete backend kind.
     * @warning Using this handle ties application code to a specific backend.
     * Callers should prefer the portable interface where possible.
     */
    virtual void* GetNativeHandle() const noexcept = 0;
    /** @} */
};

} // namespace pintor::renderer
