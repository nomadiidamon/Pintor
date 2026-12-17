/**
 * @file OpenGLCommandRecorder.cpp
 * @brief Implements the stub OpenGL command recorder.
 */

#include "pintor/renderer/direct/gl/OpenGLCommandRecorder.hpp"

namespace pintor::renderer::direct::gl {

// --- OpenGLCommandRecorder --------------------------------------------------

void OpenGLCommandRecorder::Begin() {}
void OpenGLCommandRecorder::End() {}
void OpenGLCommandRecorder::BeginRenderPass(const RenderingBeginInfo&) {}
void OpenGLCommandRecorder::EndRenderPass() {}
void OpenGLCommandRecorder::SetViewport(const Viewport&) {}
void OpenGLCommandRecorder::SetScissor(const ScissorRect&) {}
void OpenGLCommandRecorder::BindGraphicsPipeline(PipelineHandle) {}
void OpenGLCommandRecorder::BindComputePipeline(PipelineHandle) {}
void OpenGLCommandRecorder::BindResource(const ResourceBinding&) {}
void OpenGLCommandRecorder::BindResources(Span<const ResourceBinding>) {}
void OpenGLCommandRecorder::BindVertexBuffer(std::uint32_t, BufferHandle, std::uint64_t) {}
void OpenGLCommandRecorder::BindIndexBuffer(BufferHandle, IndexType, std::uint64_t) {}
void OpenGLCommandRecorder::SetPushConstants(ShaderStage, std::uint32_t, Span<const std::byte>) {}
void OpenGLCommandRecorder::Draw(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {}
void OpenGLCommandRecorder::DrawIndexed(std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t,
                                         std::uint32_t) {}
void OpenGLCommandRecorder::DrawIndirect(const IndirectDrawArgs&) {}
void OpenGLCommandRecorder::DrawIndexedIndirect(const IndirectDrawArgs&) {}
void OpenGLCommandRecorder::Dispatch(std::uint32_t, std::uint32_t, std::uint32_t) {}
void OpenGLCommandRecorder::CopyBuffer(BufferHandle, std::uint64_t, BufferHandle, std::uint64_t,
                                        std::uint64_t) {}
void OpenGLCommandRecorder::CopyBufferToTexture(BufferHandle, std::uint64_t, TextureHandle, Offset3D,
                                                 Extent3D, std::uint32_t, std::uint32_t) {}
void OpenGLCommandRecorder::CopyTextureToBuffer(TextureHandle, Offset3D, Extent3D, BufferHandle,
                                                 std::uint64_t, std::uint32_t, std::uint32_t) {}
void OpenGLCommandRecorder::CopyTexture(TextureHandle, Offset3D, TextureHandle, Offset3D, Extent3D) {}
void OpenGLCommandRecorder::InsertBarrier(Span<const BufferBarrier>,
                                           Span<const TextureBarrier>) {}
void OpenGLCommandRecorder::PushDebugGroup(std::string_view) {}
void OpenGLCommandRecorder::PopDebugGroup() {}
void* OpenGLCommandRecorder::GetNativeHandle() const noexcept { return nullptr; }

} // namespace pintor::renderer::direct::gl
