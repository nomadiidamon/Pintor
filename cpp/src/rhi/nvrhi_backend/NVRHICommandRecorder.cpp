/**
 * @file NVRHICommandRecorder.cpp
 * @brief Implements the stub NVRHI command recorder.
 */

#include "pintor/renderer/rhi/nvrhi_backend/NVRHICommandRecorder.hpp"

namespace pintor::renderer::rhi::nvrhi_backend {

// ============================================================================
// NVRHICommandRecorder
// ============================================================================

void NVRHICommandRecorder::Begin() {}
void NVRHICommandRecorder::End() {}
void NVRHICommandRecorder::BeginRenderPass(const RenderingBeginInfo&) {}
void NVRHICommandRecorder::EndRenderPass() {}
void NVRHICommandRecorder::SetViewport(const Viewport&) {}
void NVRHICommandRecorder::SetScissor(const ScissorRect&) {}
void NVRHICommandRecorder::BindGraphicsPipeline(PipelineHandle) {}
void NVRHICommandRecorder::BindComputePipeline(PipelineHandle) {}
void NVRHICommandRecorder::BindResource(const ResourceBinding&) {}
void NVRHICommandRecorder::BindResources(Span<const ResourceBinding>) {}
void NVRHICommandRecorder::BindVertexBuffer(std::uint32_t, BufferHandle, std::uint64_t) {}
void NVRHICommandRecorder::BindIndexBuffer(BufferHandle, IndexType, std::uint64_t) {}
void NVRHICommandRecorder::SetPushConstants(ShaderStage, std::uint32_t, Span<const std::byte>) {}

void NVRHICommandRecorder::Draw(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {}
void NVRHICommandRecorder::DrawIndexed(std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::uint32_t) {}
void NVRHICommandRecorder::DrawIndirect(const IndirectDrawArgs&) {}
void NVRHICommandRecorder::DrawIndexedIndirect(const IndirectDrawArgs&) {}
void NVRHICommandRecorder::Dispatch(std::uint32_t, std::uint32_t, std::uint32_t) {}

void NVRHICommandRecorder::CopyBuffer(BufferHandle, std::uint64_t, BufferHandle, std::uint64_t, std::uint64_t) {}
void NVRHICommandRecorder::CopyBufferToTexture(BufferHandle, std::uint64_t, TextureHandle, Offset3D, Extent3D,
                                                std::uint32_t, std::uint32_t) {}
void NVRHICommandRecorder::CopyTextureToBuffer(TextureHandle, Offset3D, Extent3D, BufferHandle, std::uint64_t,
                                                std::uint32_t, std::uint32_t) {}
void NVRHICommandRecorder::CopyTexture(TextureHandle, Offset3D, TextureHandle, Offset3D, Extent3D) {}

void NVRHICommandRecorder::InsertBarrier(Span<const BufferBarrier>, Span<const TextureBarrier>) {
    // NVRHI auto-tracks resource state internally, so explicit barriers are
    // legal but unnecessary here. Documented no-op per IRHICommandRecorder.
}

void NVRHICommandRecorder::PushDebugGroup(std::string_view) {}
void NVRHICommandRecorder::PopDebugGroup() {}
void* NVRHICommandRecorder::GetNativeHandle() const noexcept { return nullptr; }

} // namespace pintor::renderer::rhi::nvrhi_backend
