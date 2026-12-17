/**
 * @file NVRHICommandRecorder.hpp
 * @brief Declares the stub NVRHI command recorder.
 */

#pragma once

#include "pintor/renderer/rhi/RHIDevice.hpp"

namespace pintor::renderer::rhi::nvrhi_backend {

/**
 * @class NVRHICommandRecorder
 * @brief Stub NVRHI implementation of the RHI command recorder.
 * @warning Recording methods currently do nothing and the native handle is
 * null. No resource state tracking or barriers are performed by this stub.
 * Inherited method documentation describes the intended interface contract.
 */
class NVRHICommandRecorder final : public IRHICommandRecorder {
public:
    // --- ICommandRecorder -----------------------------------------------
    /** @copydoc pintor::renderer::ICommandRecorder::Begin
     * @note The current stub performs no operation.
     */
    void Begin() override;
    /** @copydoc pintor::renderer::ICommandRecorder::End
     * @note The current stub performs no operation.
     */
    void End() override;
    /** @copydoc pintor::renderer::ICommandRecorder::BeginRenderPass
     * @note The current stub performs no operation.
     */
    void BeginRenderPass(const RenderingBeginInfo& info) override;
    /** @copydoc pintor::renderer::ICommandRecorder::EndRenderPass
     * @note The current stub performs no operation.
     */
    void EndRenderPass() override;
    /** @copydoc pintor::renderer::ICommandRecorder::SetViewport
     * @note The current stub performs no operation.
     */
    void SetViewport(const Viewport& viewport) override;
    /** @copydoc pintor::renderer::ICommandRecorder::SetScissor
     * @note The current stub performs no operation.
     */
    void SetScissor(const ScissorRect& scissor) override;
    /** @copydoc pintor::renderer::ICommandRecorder::BindGraphicsPipeline
     * @note The current stub performs no operation.
     */
    void BindGraphicsPipeline(PipelineHandle pipeline) override;
    /** @copydoc pintor::renderer::ICommandRecorder::BindComputePipeline
     * @note The current stub performs no operation.
     */
    void BindComputePipeline(PipelineHandle pipeline) override;
    /** @copydoc pintor::renderer::ICommandRecorder::BindResource
     * @note The current stub performs no operation.
     */
    void BindResource(const ResourceBinding& binding) override;
    /** @copydoc pintor::renderer::ICommandRecorder::BindResources
     * @note The current stub performs no operation.
     */
    void BindResources(Span<const ResourceBinding> bindings) override;
    /** @copydoc pintor::renderer::ICommandRecorder::BindVertexBuffer
     * @note The current stub performs no operation.
     */
    void BindVertexBuffer(std::uint32_t slot, BufferHandle buffer, std::uint64_t offset) override;
    /** @copydoc pintor::renderer::ICommandRecorder::BindIndexBuffer
     * @note The current stub performs no operation.
     */
    void BindIndexBuffer(BufferHandle buffer, IndexType indexType, std::uint64_t offset) override;
    /** @copydoc pintor::renderer::ICommandRecorder::SetPushConstants
     * @note The current stub performs no operation.
     */
    void SetPushConstants(ShaderStage stages, std::uint32_t offset,
                           Span<const std::byte> data) override;
    /** @copydoc pintor::renderer::ICommandRecorder::Draw
     * @note The current stub performs no operation.
     */
    void Draw(std::uint32_t vertexCount, std::uint32_t instanceCount,
              std::uint32_t firstVertex, std::uint32_t firstInstance) override;
    /** @copydoc pintor::renderer::ICommandRecorder::DrawIndexed
     * @note The current stub performs no operation.
     */
    void DrawIndexed(std::uint32_t indexCount, std::uint32_t instanceCount,
                      std::uint32_t firstIndex, std::int32_t vertexOffset,
                      std::uint32_t firstInstance) override;
    /** @copydoc pintor::renderer::ICommandRecorder::DrawIndirect
     * @note The current stub performs no operation.
     */
    void DrawIndirect(const IndirectDrawArgs& args) override;
    /** @copydoc pintor::renderer::ICommandRecorder::DrawIndexedIndirect
     * @note The current stub performs no operation.
     */
    void DrawIndexedIndirect(const IndirectDrawArgs& args) override;
    /** @copydoc pintor::renderer::ICommandRecorder::Dispatch
     * @note The current stub performs no operation.
     */
    void Dispatch(std::uint32_t groupCountX, std::uint32_t groupCountY,
                  std::uint32_t groupCountZ) override;
    /** @copydoc pintor::renderer::ICommandRecorder::CopyBuffer
     * @note The current stub performs no operation.
     */
    void CopyBuffer(BufferHandle src, std::uint64_t srcOffset, BufferHandle dst,
                     std::uint64_t dstOffset, std::uint64_t size) override;
    /** @copydoc pintor::renderer::ICommandRecorder::CopyBufferToTexture
     * @note The current stub performs no operation.
     */
    void CopyBufferToTexture(BufferHandle src, std::uint64_t srcOffset, TextureHandle dst,
                              Offset3D dstOffset, Extent3D extent, std::uint32_t dstMipLevel,
                              std::uint32_t dstArrayLayer) override;
    /** @copydoc pintor::renderer::ICommandRecorder::CopyTextureToBuffer
     * @note The current stub performs no operation.
     */
    void CopyTextureToBuffer(TextureHandle src, Offset3D srcOffset, Extent3D extent,
                              BufferHandle dst, std::uint64_t dstOffset, std::uint32_t srcMipLevel,
                              std::uint32_t srcArrayLayer) override;
    /** @copydoc pintor::renderer::ICommandRecorder::CopyTexture
     * @note The current stub performs no operation.
     */
    void CopyTexture(TextureHandle src, Offset3D srcOffset, TextureHandle dst,
                      Offset3D dstOffset, Extent3D extent) override;

    /**
     * @brief Accepts explicit resource barriers without performing them.
     * @param bufferBarriers Buffer transition requests.
     * @param textureBarriers Texture transition requests.
     * @warning This stub does not track resource state or insert barriers.
     * A functional NVRHI backend may track resource state automatically.
     */
    void InsertBarrier(Span<const BufferBarrier> bufferBarriers,
                        Span<const TextureBarrier> textureBarriers) override;

    /** @copydoc pintor::renderer::ICommandRecorder::PushDebugGroup
     * @note The current stub performs no operation.
     */
    void PushDebugGroup(std::string_view label) override;
    /** @copydoc pintor::renderer::ICommandRecorder::PopDebugGroup
     * @note The current stub performs no operation.
     */
    void PopDebugGroup() override;
    /** @copydoc pintor::renderer::ICommandRecorder::GetNativeHandle
     * @note The current stub always returns null.
     */
    void* GetNativeHandle() const noexcept override; // nvrhi::ICommandList*
};

} // namespace pintor::renderer::rhi::nvrhi_backend
