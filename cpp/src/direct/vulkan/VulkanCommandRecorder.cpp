/**
 * @file VulkanCommandRecorder.cpp
 * @brief Implements the stub Vulkan command recorder.
 */

#include "pintor/renderer/direct/vulkan/VulkanCommandRecorder.hpp"

namespace pintor::renderer::direct::vulkan {

// --- VulkanCommandRecorder --------------------------------------------------

void VulkanCommandRecorder::Begin() {}
void VulkanCommandRecorder::End() {}
void VulkanCommandRecorder::BeginRenderPass(const RenderingBeginInfo&) {}
void VulkanCommandRecorder::EndRenderPass() {}
void VulkanCommandRecorder::SetViewport(const Viewport&) {}
void VulkanCommandRecorder::SetScissor(const ScissorRect&) {}
void VulkanCommandRecorder::BindGraphicsPipeline(PipelineHandle) {}
void VulkanCommandRecorder::BindComputePipeline(PipelineHandle) {}
void VulkanCommandRecorder::BindResource(const ResourceBinding&) {}
void VulkanCommandRecorder::BindResources(Span<const ResourceBinding>) {}
void VulkanCommandRecorder::BindVertexBuffer(std::uint32_t, BufferHandle, std::uint64_t) {}
void VulkanCommandRecorder::BindIndexBuffer(BufferHandle, IndexType, std::uint64_t) {}
void VulkanCommandRecorder::SetPushConstants(ShaderStage, std::uint32_t, Span<const std::byte>) {}
void VulkanCommandRecorder::Draw(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {}
void VulkanCommandRecorder::DrawIndexed(std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t,
                                         std::uint32_t) {}
void VulkanCommandRecorder::DrawIndirect(const IndirectDrawArgs&) {}
void VulkanCommandRecorder::DrawIndexedIndirect(const IndirectDrawArgs&) {}
void VulkanCommandRecorder::Dispatch(std::uint32_t, std::uint32_t, std::uint32_t) {}
void VulkanCommandRecorder::CopyBuffer(BufferHandle, std::uint64_t, BufferHandle, std::uint64_t,
                                        std::uint64_t) {}
void VulkanCommandRecorder::CopyBufferToTexture(BufferHandle, std::uint64_t, TextureHandle, Offset3D,
                                                 Extent3D, std::uint32_t, std::uint32_t) {}
void VulkanCommandRecorder::CopyTextureToBuffer(TextureHandle, Offset3D, Extent3D, BufferHandle,
                                                 std::uint64_t, std::uint32_t, std::uint32_t) {}
void VulkanCommandRecorder::CopyTexture(TextureHandle, Offset3D, TextureHandle, Offset3D, Extent3D) {}
void VulkanCommandRecorder::InsertBarrier(Span<const BufferBarrier>,
                                           Span<const TextureBarrier>) {}
void VulkanCommandRecorder::PushDebugGroup(std::string_view) {}
void VulkanCommandRecorder::PopDebugGroup() {}
void* VulkanCommandRecorder::GetNativeHandle() const noexcept { return nullptr; }

} // namespace pintor::renderer::direct::vulkan
